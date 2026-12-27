#include "DrPixelPostObjMotionBlur.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrDrawWorkInfo.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjMotionBlur::DrPixelPostObjMotionBlur(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	VelocityTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	VelocityTempTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	MaxVelocityTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	MaxVelocityTempTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	MaskTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	BlurTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	VertexBuffer_Dbl[0] = mm::New<grlib::VertexBuffer>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	VertexBuffer_Dbl[1] = mm::New<grlib::VertexBuffer>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
}

ml::DrPixelPostObjMotionBlur::~DrPixelPostObjMotionBlur()
{
	mm::Delete(DrawManager->GetSysMem(), VelocityTarget);
	mm::Delete(DrawManager->GetSysMem(), VelocityTempTarget);
	mm::Delete(DrawManager->GetSysMem(), MaxVelocityTarget);
	mm::Delete(DrawManager->GetSysMem(), MaxVelocityTempTarget);
	mm::Delete(DrawManager->GetSysMem(), MaskTarget);
	mm::Delete(DrawManager->GetSysMem(), BlurTarget);
	mm::Delete(DrawManager->GetSysMem(), VertexBuffer_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), VertexBuffer_Dbl[1]);
}

void ml::DrPixelPostObjMotionBlur::InitializeTargets(ml::DrViewResizeState InState)
{
	if (InState != ml::DrViewResizeState_Odd)
	{
		uint16 RenderWidth = DrawManager->GetView().RenderWidth;
		uint16 RenderHeight = DrawManager->GetView().RenderHeight;
		mm::Vec2ui16 ReferenceSize = GetReferenceSize();
		uint16 VelocityWidth = mm::Math::AlignUp<uint16>(ReferenceSize.X / 4, 2);
		uint16 VelocityHeight = mm::Math::AlignUp<uint16>(ReferenceSize.Y / 4, 2);
		uint16 MaxVelocityWidth = mm::Math::AlignUp<uint16>(ReferenceSize.X / 20, 2);
		uint16 MaxVelocityHeight = mm::Math::AlignUp<uint16>(ReferenceSize.Y / 20, 2);
		uint16 CalcBlurWidth = mm::Math::AlignUp<uint16>(RenderWidth / 2.5f, 2);
		uint16 CalcBlurHeight = mm::Math::AlignUp<uint16>(RenderHeight / 2.5f, 2);

		VelocityTarget->InitializeColorTarget(VelocityWidth, VelocityHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		VelocityTarget->SetDebugName("Motion blur velocity");

		VelocityTempTarget->InitializeColorTarget(VelocityWidth, VelocityHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		VelocityTempTarget->SetDebugName("Motion blur velocity temp");

		MaxVelocityTarget->InitializeColorTarget(MaxVelocityWidth, MaxVelocityHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		MaxVelocityTarget->SetDebugName("Motion blur max velocity");

		MaxVelocityTempTarget->InitializeColorTarget(MaxVelocityWidth, VelocityHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		MaxVelocityTempTarget->SetDebugName("Motion blur max velocity temp");

		MaskTarget->InitializeColorTarget(MaxVelocityWidth, MaxVelocityHeight, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		MaskTarget->SetDebugName("Motion blur mask");

		BlurTarget->InitializeColorTarget(CalcBlurWidth, CalcBlurHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		BlurTarget->SetDebugName("Motion blur calc");

		VertexBufferDblNow ^= 1;

		VertexBuffer_Dbl[VertexBufferDblNow]->Initialize(MaxVelocityWidth * MaxVelocityHeight, sizeof(DirectX::XMFLOAT4));

		grlib::BufferWriter Writer(VertexBuffer_Dbl[VertexBufferDblNow]->GetBuffer());

		for (uint32 i = 0; i < MaxVelocityHeight; ++i)
		{
			float PosY = (((i + 0.5f) / MaxVelocityHeight) * 2.0f) - 1.0f;

			for (uint32 j = 0; j < MaxVelocityWidth; ++j)
			{
				float PosX = (((j + 0.5f) / MaxVelocityWidth) * 2.0f) - 1.0f;

				Writer.Vec4(PosX, PosY, 1.0f, 1.0f);
			}
		}

		VertexBuffer_Dbl[VertexBufferDblNow]->Flush();
	}
}

void ml::DrPixelPostObjMotionBlur::Render()
{
	GRL_DRAW_SCOPE("Motion blur");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();

	if (DrawManager->GetCalcManager().GetViewManager().IsSceneReset())
	{
		VelocityTarget->ClearColor(mm::Col4::Black.V);
	}
	else
	{
		RenderVelocity();

		if (PostParams.bMotionBlurGaussianBlur and PostParams.MotionBlurRange > 0.0f)
		{
			RenderGaussianBlur();
		}
	}

	DrawManager->GetWorkInfo().MotionBlurTarget = VelocityTarget;

	DrawManager->RenderBlurCallback();

	DrawManager->GetWorkInfo().MotionBlurTarget = nullptr;

	RenderMaxVelocity();
	RenderMask();
	RenderBlur();
	RenderApply();
}

void ml::DrPixelPostObjMotionBlur::RenderVelocity()
{
	GRL_DRAW_SCOPE("Velocity");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	grlib::State::SetColorTargetOnly(VelocityTarget, true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_motBlur2);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec2ui16 ReferenceSize = GetReferenceSize();
		uint16 TargetWidth = VelocityTarget->GetWidth();
		uint16 TargetHeight = VelocityTarget->GetHeight();
		float TargetHalfPixelWidth = 0.5f / TargetWidth;
		float TargetHalfPixelHeight = 0.5f / TargetHeight;
		float SampleOffsets[] =
		{
			-TargetHalfPixelWidth,
			-TargetHalfPixelHeight,
			-TargetHalfPixelWidth,
			TargetHalfPixelHeight,
			TargetHalfPixelWidth,
			-TargetHalfPixelHeight,
			TargetHalfPixelWidth,
			TargetHalfPixelHeight,
		};

		float VelocityScale = mm::Math::RcpSafe(DrawManager->GetSpeed());
		mm::Vec3 CameraVector = ViewManager.GetCameraPos() + (ViewManager.GetCameraDir() * ViewManager.GetNear() * 10.0f);
		mm::Vec3 PixelVelocity = mm::Mat44::TransformCoord(ViewManager.GetViewProjMatrix(true), CameraVector);
		mm::Vec3 PrevPixelVelocity = mm::Mat44::TransformCoord(mm::Mat44::Mul(ViewManager.GetPrevViewMatrix(), ViewManager.GetProjMatrix(true)), CameraVector);

		UniformUtil.SetValueVec4("dpch", PostParams.MotionBlurStrength, PostParams.MotionBlurObjectScale * VelocityScale, PostParams.MotionBlurCameraScale * ViewManager.GetMotionBlurStrength() * VelocityScale, PostParams.MotionBlurThreshold);
		UniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		UniformUtil.SetValueMat44("gToPrevScreen", ViewManager.GetViewToPrevProjMatrix(true));
		UniformUtil.SetValueFloatArray("gSampleOffset[0]", SampleOffsets);
		UniformUtil.SetValueVec4("gSizeOfColor", ReferenceSize.X, ReferenceSize.Y, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gTargetVelocity", PixelVelocity.X - PrevPixelVelocity.X, -PixelVelocity.Y + PrevPixelVelocity.Y, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
	uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(VelocityTarget);
}

void ml::DrPixelPostObjMotionBlur::RenderGaussianBlur()
{
	GRL_DRAW_SCOPE("Velocity gaussian blur");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_motGauBlur);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	ShaderDataManager.BindScreenQuadTex();

	grlib::State::SetColorTargetOnly(VelocityTempTarget, true);

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec4 Offsets[5];

		MakeGaussKernelHor(Offsets, 2, VelocityTarget->GetWidth() * PostParams.MotionBlurRange, 1.0f, 1.0f);

		UniformUtil.SetValueVec4Array("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	APCache.SetTexture(VelocityTarget, InputTexLocation);

	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(VelocityTempTarget);
	grlib::State::SetColorTargetOnly(VelocityTarget, true);

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec4 Offsets[5];

		MakeGaussKernelVert(Offsets, 2, VelocityTarget->GetHeight() * PostParams.MotionBlurRange, 1.0f, 1.0f);

		UniformUtil.SetValueVec4Array("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	APCache.SetTexture(VelocityTempTarget, InputTexLocation);

	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(VelocityTarget);
}

void ml::DrPixelPostObjMotionBlur::RenderMaxVelocity()
{
	GRL_DRAW_SCOPE("Max velocity");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_max_velocity);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	ShaderDataManager.BindScreenQuadTex();

	grlib::State::SetColorTargetOnly(MaxVelocityTempTarget, true);

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 InputWidth = VelocityTarget->GetWidth();
		mm::Vec4 Offsets[] =
		{
			mm::Vec4::Zero,
			mm::Vec4(1.0f / InputWidth, 0.0f, 0.0f, 0.0f),
			mm::Vec4(2.0f / InputWidth, 0.0f, 0.0f, 0.0f),
			mm::Vec4(3.0f / InputWidth, 0.0f, 0.0f, 0.0f),
			mm::Vec4(4.0f / InputWidth, 0.0f, 0.0f, 0.0f),
		};

		UniformUtil.SetValueVec4("size", 1.0f / MaxVelocityTempTarget->GetWidth(), 1.0f / MaxVelocityTempTarget->GetHeight(), 0.0f, 0.0f);
		UniformUtil.SetValueVec4Array("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	APCache.SetTexture(VelocityTarget, InputTexLocation);

	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(MaxVelocityTempTarget);
	grlib::State::SetColorTargetOnly(MaxVelocityTarget, true);

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 InputHeight = MaxVelocityTempTarget->GetHeight();
		mm::Vec4 Offsets[] =
		{
			mm::Vec4::Zero,
			mm::Vec4(0.0f, 1.0f / InputHeight, 0.0f, 0.0f),
			mm::Vec4(0.0f, 2.0f / InputHeight, 0.0f, 0.0f),
			mm::Vec4(0.0f, 3.0f / InputHeight, 0.0f, 0.0f),
			mm::Vec4(0.0f, 4.0f / InputHeight, 0.0f, 0.0f),
		};

		UniformUtil.SetValueVec4("size", 1.0f / MaxVelocityTarget->GetWidth(), 1.0f / MaxVelocityTarget->GetHeight(), 0.0f, 0.0f);
		UniformUtil.SetValueVec4Array("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	APCache.SetTexture(MaxVelocityTempTarget, InputTexLocation);

	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(MaxVelocityTarget);
}

void ml::DrPixelPostObjMotionBlur::RenderMask()
{
	GRL_DRAW_SCOPE("Mask");

	grlib::State::SetColorTargetOnly(MaskTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_motMask2);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("vOfs", 0.5f / MaskTarget->GetWidth(), 0.5f / MaskTarget->GetHeight(), 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(MaxVelocityTarget, InputTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(MaskTarget);
}

void ml::DrPixelPostObjMotionBlur::RenderBlur()
{
	GRL_DRAW_SCOPE("Blur");

	grlib::State::BarrierOrderPrimitives();

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	BlurTarget->ClearColor(mm::Col4::Transparent.V);

	grlib::State::SetColorTargetOnly(BlurTarget, true);

	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_motClac2);

	Shader.SetDeclarationByName("DECL_HLV", PostParams.bMotionBlurHighQuality ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	grlib::Texture* ColorTexture = PixelManager->GetActiveColorBufferTarget();

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 ColorWidth = ColorTexture->GetWidth();
		uint16 ColorHeight = ColorTexture->GetHeight();
		uint16 ReferenceWidth = VelocityTarget->GetWidth();
		uint16 ReferenceHeight = VelocityTarget->GetHeight();
		uint16 MaxVelocityWidth = MaxVelocityTarget->GetWidth();
		uint16 MaxVelocityHeight = MaxVelocityTarget->GetHeight();
		uint16 OutputWidth = BlurTarget->GetWidth();
		uint16 OutputHeight = BlurTarget->GetHeight();
		uint16 MaskWidth = MaskTarget->GetWidth();
		uint16 MaskHeight = MaskTarget->GetHeight();
		mm::Vec4 Offsets[] =
		{
			mm::Vec4(1.0f - (1.0f / ColorWidth), 1.0f - (1.0f / ColorHeight), 0.5f / ColorWidth, 0.5f / ColorHeight),
			mm::Vec4(1.0f - (1.0f / ReferenceWidth), 1.0f - (1.0f / ReferenceHeight), 0.5f / ReferenceWidth, 0.5f / ReferenceHeight),
			mm::Vec4(1.0f - (1.0f / MaxVelocityWidth), 1.0f - (1.0f / MaxVelocityHeight), 0.5f / MaxVelocityWidth, 0.5f / MaxVelocityHeight),
		};
		float PixelRangeScale = mm::Math::Pow(mm::Vec2::LengthSqr(mm::Vec2::One), 0.7f) * mm::Math::FDiv(ColorHeight, GetReferenceSize().Y);

		UniformUtil.SetValueVec4Array("ofs[0]", Offsets);
		UniformUtil.SetValueVec4("gSizeOfS0", ColorWidth, ColorHeight, 1.0f / ColorWidth, 1.0f / ColorHeight);
		UniformUtil.SetValueVec4("gSizeOfMaxVelocity", MaxVelocityWidth, MaxVelocityHeight, 1.0f / MaxVelocityWidth, 1.0f / MaxVelocityHeight);
		UniformUtil.SetValueVec4("gSizeOfOutput", OutputWidth, OutputHeight, 1.0f / OutputWidth, 1.0f / OutputHeight);
		UniformUtil.SetValueVec4("gParam", PostParams.MotionBlurPixelRange * PixelRangeScale, 0.0f, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gPosOffset", 1.0f / MaskWidth, 1.0f / MaskHeight, 0.5f / MaskWidth, -0.5f / MaskHeight);

		UniformUtil.EndUniformBlock();
	}

	uint32 ColorTexLocation = Program->GetTextureLocation("s0");
	uint32 ReferenceTexLocation = Program->GetTextureLocation("s1");
	uint32 MaskTexLocation = Program->GetTextureLocation("gTBlurMask");
	uint32 MaxVelocityTexLocation = Program->GetTextureLocation("sMaxVelocity");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(ColorTexture, ColorTexLocation);
	APCache.SetTexture(VelocityTarget, ReferenceTexLocation);
	APCache.SetTexture(MaxVelocityTarget, MaxVelocityTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(MaskTarget, MaskTexLocation);

	VertexBuffer_Dbl[VertexBufferDblNow]->BindVertexBuffer(0, 0);

	grlib::State::Draw(grlib::PrimitiveType_PointList, VertexBuffer_Dbl[VertexBufferDblNow]->GetCount());
	grlib::State::BarrierColorRead(BlurTarget);
}

void ml::DrPixelPostObjMotionBlur::RenderApply()
{
	GRL_DRAW_SCOPE("Apply");

	grlib::ColorTarget* OutputColorTarget = PixelManager->GetActiveColorBufferTarget();

	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetColorTargetOnly(OutputColorTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_motBlurUpscale);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gPosOffset", 1.0f / MaskTarget->GetWidth(), 1.0f / MaskTarget->GetHeight(), 0.0f, 0.0f);
		UniformUtil.SetValueVec4("gFragToUV", 1.0f / OutputColorTarget->GetWidth(), 1.0f / OutputColorTarget->GetHeight(), 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 BlurTexLocation = Program->GetTextureLocation("s0");
	uint32 MaskTexLocation = Program->GetTextureLocation("s1");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(BlurTarget, BlurTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(MaskTarget, MaskTexLocation);

	VertexBuffer_Dbl[VertexBufferDblNow]->BindVertexBuffer(0, 0);

	grlib::State::Draw(grlib::PrimitiveType_PointList, VertexBuffer_Dbl[VertexBufferDblNow]->GetCount());
	grlib::State::BarrierColorRead(OutputColorTarget);
	grlib::State::SetBlendStateOff();
}
