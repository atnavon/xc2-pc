#include "DrPixelPostObjDepthOfField.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjTMAA.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

static mm::Vec4 AutoFocusPoints[] =
{
	mm::Vec4(0.5f, 0.5f, 0.25f, 0.25f),
	mm::Vec4(0.5f, 0.73f, 0.75f, 0.25f),
	mm::Vec4(0.5f, 0.27f, 0.25f, 0.75f),
	mm::Vec4(0.77f, 0.5f, 0.75f, 0.75f),
	mm::Vec4(0.23f, 0.5f, 1.25f, 0.25f),
	mm::Vec4(0.65f, 0.5f, 1.75f, 0.25f),
	mm::Vec4(0.65f, 0.625f, 1.25f, 0.75f),
	mm::Vec4(0.65f, 0.375f, 1.75f, 0.75f),
	mm::Vec4(0.35f, 0.5f, 0.25f, 1.25f),
	mm::Vec4(0.35f, 0.625f, 0.75f, 1.25f),
	mm::Vec4(0.35f, 0.375f, 0.25f, 1.75f),
	mm::Vec4(0.5f, 0.5f, 0.75f, 1.75f),
};

ml::DrPixelPostObjDepthOfField::DrPixelPostObjDepthOfField(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	DownTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	Pass1Targets = mm::NewN<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()), 2);
	Pass2Target = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DepthSampleTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DepthSelectTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DepthSelectCopyTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	AutoFocusTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	DepthSampleTarget->InitializeColorTarget(4, 4, grlib::Format_R32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	DepthSampleTarget->SetDebugName("Depth of field depth sample");

	DepthSelectTarget->InitializeColorTarget(1, 1, grlib::Format_RG32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
	DepthSelectTarget->SetDebugName("Depth of field depth select");

	DepthSelectCopyTarget->InitializeColorTarget(1, 1, grlib::Format_RG32F, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	DepthSelectCopyTarget->SetDebugName("Depth of field depth select copy");

	AutoFocusTarget->InitializeColorTarget(1, 1, grlib::Format_RG32F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	AutoFocusTarget->SetDebugName("Depth of field auto focus");
}

ml::DrPixelPostObjDepthOfField::~DrPixelPostObjDepthOfField()
{
	mm::Delete(DrawManager->GetSysMem(), DownTarget);
	mm::DeleteN(DrawManager->GetSysMem(), Pass1Targets, 2);
	mm::Delete(DrawManager->GetSysMem(), Pass2Target);
	mm::Delete(DrawManager->GetSysMem(), DepthSampleTarget);
	mm::Delete(DrawManager->GetSysMem(), DepthSelectTarget);
	mm::Delete(DrawManager->GetSysMem(), DepthSelectCopyTarget);
	mm::Delete(DrawManager->GetSysMem(), AutoFocusTarget);
}

void ml::DrPixelPostObjDepthOfField::InitializeTargets(ml::DrViewResizeState InState)
{
	uint16 RenderWidth = DrawManager->GetView().RenderWidth;
	uint16 RenderHeight = DrawManager->GetView().RenderHeight;
	uint16 TargetWidth = RenderWidth;
	uint16 TargetHeight = RenderHeight;

	switch (ScaleLevel)
	{
		case 0:
			TargetWidth /= 4;
			TargetHeight /= 4;
			break;
		case 1:
			TargetWidth /= 2;
			TargetHeight /= 2;
			break;
	}

	TargetWidth = mm::Math::AlignUp(TargetWidth, 2);
	TargetHeight = mm::Math::AlignUp(TargetHeight, 2);

	if (InState != ml::DrViewResizeState_Odd)
	{
		DownTarget->InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		DownTarget->SetDebugName("Depth of field down");

		Pass1Targets[0].InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		Pass1Targets[0].SetDebugName("Depth of field first pass 1");

		Pass1Targets[1].InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		Pass1Targets[1].SetDebugName("Depth of field first pass 2");

		Pass2Target->InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		Pass2Target->SetDebugName("Depth of field second pass");
	}
}

void ml::DrPixelPostObjDepthOfField::Update()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.DepthOfFieldScaleLevel != ScaleLevel)
	{
		ScaleLevel = PostParams.DepthOfFieldScaleLevel;

		InitializeTargets(ml::DrViewResizeState_Both);
	}
}

void ml::DrPixelPostObjDepthOfField::Render()
{
	GRL_DRAW_SCOPE("Depth of field");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();

	if (PostParams.bDepthOfFieldAutoFocus)
	{
		RenderDepthSample();
		RenderDepthSelect();
		RenderAutoFocus();
	}

	RenderDownscale();
	RenderPass1();
	RenderPass2();
	RenderApply();
}

void ml::DrPixelPostObjDepthOfField::RenderDepthSample()
{
	GRL_DRAW_SCOPE("Depth sample");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::State::SetColorTargetOnly(DepthSampleTarget, true);

	grlib::Texture* DepthTexture = PostManager->GetDownLinearDepthTarget();

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_DofDepthSample);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	uint32 PointValueOffset = UniformUtil.GetValueOffset("pisu");
	uint32 OffsetsValueOffset = UniformUtil.GetValueOffset("ofs[0]");
	uint32 SampleValueOffset = UniformUtil.GetValueOffset("sapl");

	mm::Vec4 Samples[12] =
	{
		mm::Vec4(0.5f, 0.5f, 0.25f, 0.25f),
		mm::Vec4(0.5f, 0.73f, 0.75f, 0.25f),
		mm::Vec4(0.5f, 0.27f, 0.25f, 0.75f),
		mm::Vec4(0.77f, 0.5f, 0.75f, 0.75f),
		mm::Vec4(0.23f, 0.5f, 1.25f, 0.25f),
		mm::Vec4(0.65f, 0.5f, 1.75f, 0.25f),
		mm::Vec4(0.65f, 0.625f, 1.25f, 0.75f),
		mm::Vec4(0.65f, 0.375f, 1.75f, 0.75f),
		mm::Vec4(0.35f, 0.5f, 0.25f, 1.25f),
		mm::Vec4(0.35f, 0.625f, 0.75f, 1.25f),
		mm::Vec4(0.35f, 0.375f, 0.25f, 1.75f),
		mm::Vec4(0.5f, 0.5f, 0.75f, 1.75f),
	};

	float InputPixelWidth = 1.0f / DepthTexture->GetWidth();
	float InputPixelHeight = 1.0f / DepthTexture->GetHeight();
	float Offsets[128];

	for (uint32 i = 0; i < 64; ++i)
	{
		Offsets[(i * 2) + 0] = ((i % 8) * InputPixelWidth * 2.0f) - (InputPixelWidth * 7.0f);
		Offsets[(i * 2) + 1] = ((i / 8) * InputPixelHeight * 2.0f) - (InputPixelHeight * 7.0f);
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("dep");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DepthTexture, DepthTexLocation);

	ShaderDataManager.BindScreenQuad();

	for (uint32 i = 0; i < mm::CountOf(Samples); ++i)
	{
		if (grlib::BufferWriter PassWriter = UniformUtil.BeginUniformBlock())
		{
			PassWriter.SetCursor(PointValueOffset);
			PassWriter.Vec4(mm::Vec4(InputPixelWidth, InputPixelHeight, -InputPixelWidth, -InputPixelHeight));

			PassWriter.SetCursor(OffsetsValueOffset);
			PassWriter.FloatArray(Offsets);

			PassWriter.SetCursor(SampleValueOffset);
			PassWriter.Vec4(Samples[i]);

			UniformUtil.EndUniformBlock();
		}

		ShaderDataManager.DrawPoints(1);
	}

	grlib::State::BarrierColorRead(DepthSampleTarget);
}

void ml::DrPixelPostObjDepthOfField::RenderDepthSelect()
{
	GRL_DRAW_SCOPE("Depth select");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	float FocusPrevWeight;

	if (bAutoFocusReset)
	{
		DepthSelectTarget->ClearColor(mm::Col4::Transparent.V);

		FocusPrevWeight = 0.0f;

		bAutoFocusReset = false;
	}
	else if (ViewManager.IsSceneAutoReset())
	{
		FocusPrevWeight = 0.0f;
	}
	else
	{
		FocusPrevWeight = mm::Math::Pow(0.95f, DrawManager->GetSpeed());
	}

	grlib::State::CopyColorTarget(DepthSelectTarget, DepthSelectCopyTarget);
	grlib::State::SetColorTargetOnly(DepthSelectTarget, true);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(PostParams.DepthOfFieldFocusIndex ? ml::DrShdDataPostType_DofDepthSampOne : ml::DrShdDataPostType_DofDepthSampAll);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		if (PostParams.DepthOfFieldFocusIndex != 0)
		{
			mm::Vec4 Point = AutoFocusPoints[PostParams.DepthOfFieldFocusIndex];

			UniformUtil.SetValueVec4("pisu", Point.Z * 0.5f, 1.0f - (Point.W * 0.5f), FocusPrevWeight, 0.0f);
		}
		else
		{
			float InputWidth = DepthSampleTarget->GetWidth();
			float InputHeight = DepthSampleTarget->GetHeight();
			float Sample[8];

			Sample[0] = 1.0f / InputWidth;
			Sample[1] = -1.0f / InputHeight;
			Sample[2] = -1.0f / InputWidth;
			Sample[3] = 1.0f / InputHeight;
			Sample[4] = FocusPrevWeight;
			Sample[5] = 0.0f;
			Sample[6] = 0.0f;
			Sample[7] = 0.0f;

			UniformUtil.SetValueFloatArray("pisu[0]", Sample);
		}

		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("dep");
	uint32 PrevTexLocation = Program->GetTextureLocation("old");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DepthSampleTarget, DepthTexLocation);
	APCache.SetTexture(DepthSelectCopyTarget, PrevTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(DepthSelectTarget);
}

void ml::DrPixelPostObjDepthOfField::RenderAutoFocus()
{
	GRL_DRAW_SCOPE("Auto focus");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::State::SetColorTargetOnly(AutoFocusTarget, true);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_DofDepthSampCalc);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec3 DepthChange = ViewManager.GetDepthChange();

		UniformUtil.SetValueVec4("ratio", DepthChange.X, DepthChange.Y, PostParams.DepthOfFieldFocusMin, PostParams.DepthOfFieldFocusRatio);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("calc");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DepthSelectTarget, InputTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(AutoFocusTarget);
}

void ml::DrPixelPostObjDepthOfField::RenderDownscale()
{
	GRL_DRAW_SCOPE("Downscale");

	grlib::State::BarrierColorRead(PixelManager->GetActiveColorBufferTarget());

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::State::SetColorTargetOnly(DownTarget, true);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_DofDownScaleTex2);

	Shader.SetDeclarationByName("DOWN_SEC", 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float RenderWidth = DrawManager->GetView().RenderWidth;
		float RenderHeight = DrawManager->GetView().RenderHeight;
#ifdef SWITCH2_EDITION
		float OffsetX = (RenderWidth - 1.0f) / mm::Math::Sqr(RenderWidth);
		float OffsetY = (RenderHeight - 1.0f) / mm::Math::Sqr(RenderHeight);
#else
		float OffsetX = 1.0f / RenderWidth;
		float OffsetY = 1.0f / RenderHeight;
#endif
		mm::Vec3 DepthChange = ViewManager.GetDepthChange();
		float Distance = -((PostParams.DepthOfFieldDistance / DepthChange.X) + DepthChange.Y);
		float Range = -1.0f / (PostParams.DepthOfFieldRange / DepthChange.X);
		float Offsets[8];

#ifdef SWITCH2_EDITION
		Offsets[0] = OffsetX;
		Offsets[1] = -OffsetY;
		Offsets[2] = OffsetX * 3.0f;
		Offsets[3] = -OffsetY;
		Offsets[4] = OffsetX * 3.0f;
		Offsets[5] = -OffsetY * 3.0f;
		Offsets[6] = OffsetX;
		Offsets[7] = -OffsetY * 3.0f;
#else
		Offsets[0] = -OffsetX;
		Offsets[1] = -OffsetY;
		Offsets[2] = OffsetX;
		Offsets[3] = -OffsetY;
		Offsets[4] = OffsetX;
		Offsets[5] = OffsetY;
		Offsets[6] = -OffsetX;
		Offsets[7] = OffsetY;
#endif

		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("ratio", Distance, Range, PostParams.DepthOfFieldBlend, PostParams.DepthOfFieldStrength);
		UniformUtil.SetValueVec4("dofpam", Distance, Range, PostParams.bDepthOfFieldAutoFocus ? 1.0f : 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("ofs[0]", Offsets);

		UniformUtil.EndUniformBlock();
	}

	uint32 ColorTexLocation = Program->GetTextureLocation("s0");
	uint32 DepthTexLocation = Program->GetTextureLocation("s1");
	uint32 FocusTexLocation = Program->GetTextureLocation("ratTex");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(PixelManager->GetActiveColorBufferTarget(), ColorTexLocation);
	APCache.SetTexture(PixelManager->GetColorTarget(PostParams.bTMAA ? ml::DrPixelColorTargetType_PackedDepth_Temporal : ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(AutoFocusTarget, FocusTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(DownTarget);
}

void ml::DrPixelPostObjDepthOfField::RenderPass1()
{
	GRL_DRAW_SCOPE("Pass 1");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::ColorTarget* ColorTargets[] =
	{
		&Pass1Targets[0],
		&Pass1Targets[1],
	};

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), nullptr, true);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(PostParams.bDepthOfFieldHighQuality ? ml::DrShdDataPostType_DoFTexHLv1 : ml::DrShdDataPostType_DoFTex1);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Offsets[48];
		uint32 KernelRadius = PostParams.bDepthOfFieldHighQuality ? 12 : 6;
		mm::Vec2ui16 ReferenceSize = GetReferenceSize();
		float SampleWidth = ReferenceSize.X / 4.0f;
		float SampleHeight = ReferenceSize.Y / 4.0f;
		float KernelScale = 1.0f;

		if (PostParams.bDepthOfFieldHighQuality)
		{
			KernelScale *= 0.5f;
		}

		float KernelWidth = KernelScale * (1.0f / SampleWidth) * PostParams.DepthOfFieldPixelRatio * 0.125f;
		float KernelHeight = KernelScale * (1.0f / SampleHeight) * PostParams.DepthOfFieldPixelRatio * 0.125f;

		for (uint32 i = 0; i < KernelRadius; ++i)
		{
			Offsets[(i * 2) + 0] = 0.0f;
			Offsets[(i * 2) + 1] = ((KernelHeight * 0.5f) + (KernelHeight * i)) * -1.0f;
		}

		float Sin;
		float Cos;

		mm::Math::SinCos(mm::Math::DegToRad(60.0f), Sin, Cos);

		for (uint32 i = 0; i < KernelRadius; ++i)
		{
			Offsets[(KernelRadius * 2) + (i * 2) + 0] = ((KernelWidth * 0.5f) + (KernelWidth * i)) * Sin;
			Offsets[(KernelRadius * 2) + (i * 2) + 1] = ((KernelHeight * 0.5f) + (KernelHeight * i)) * Cos;
		}

		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("ofs[0]", Offsets);
		UniformUtil.SetValueVec4("ratio", PostParams.DepthOfFieldAperture, 0.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(DownTarget, InputTexLocation);

#ifdef SWITCH2_EDITION
	uint32 BaseTexLocation = Program->GetTextureLocation("base");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(DownTarget, BaseTexLocation);
#endif

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(ColorTargets, mm::CountOf(ColorTargets));
}

void ml::DrPixelPostObjDepthOfField::RenderPass2()
{
	GRL_DRAW_SCOPE("Pass 2");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::State::SetColorTargetOnly(Pass2Target, true);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(PostParams.bDepthOfFieldHighQuality ? ml::DrShdDataPostType_DoFTexHLv2 : ml::DrShdDataPostType_DoFTex2);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float Offsets[48];
		uint32 KernelRadius = PostParams.bDepthOfFieldHighQuality ? 12 : 6;
		mm::Vec2ui16 ReferenceSize = GetReferenceSize();
		float SampleWidth = ReferenceSize.X / 4.0f;
		float SampleHeight = ReferenceSize.Y / 4.0f;
		float KernelScale = 1.0f;

		if (PostParams.bDepthOfFieldHighQuality)
		{
			KernelScale *= 0.5f;
		}

		float KernelWidth = KernelScale * (1.0f / SampleWidth) * PostParams.DepthOfFieldPixelRatio * 0.125f;
		float KernelHeight = KernelScale * (1.0f / SampleHeight) * PostParams.DepthOfFieldPixelRatio * 0.125f;

		float Sin;
		float Cos;

		mm::Math::SinCos(mm::Math::DegToRad(60.0f), Sin, Cos);

		for (uint32 i = 0; i < KernelRadius; ++i)
		{
			Offsets[(i * 2) + 0] = ((KernelWidth * 0.5f) + (KernelWidth * i)) * -Sin;
			Offsets[(i * 2) + 1] = ((KernelHeight * 0.5f) + (KernelHeight * i)) * Cos;
		}

		for (uint32 i = 0; i < KernelRadius; ++i)
		{
			Offsets[(KernelRadius * 2) + (i * 2) + 0] = ((KernelWidth * 0.5f) + (KernelWidth * i)) * Sin;
			Offsets[(KernelRadius * 2) + (i * 2) + 1] = ((KernelHeight * 0.5f) + (KernelHeight * i)) * Cos;
		}

		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueFloatArray("ofs[0]", Offsets);
		UniformUtil.SetValueVec4("ratio", PostParams.DepthOfFieldAperture, 0.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 Input0TexLocation = Program->GetTextureLocation("s0");
	uint32 Input1TexLocation = Program->GetTextureLocation("s1");
	uint32 DownTexLocation = Program->GetTextureLocation("s2");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(&Pass1Targets[0], Input0TexLocation);
	APCache.SetTexture(&Pass1Targets[1], Input1TexLocation);
	APCache.SetTexture(DownTarget, DownTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(Pass2Target);
}

void ml::DrPixelPostObjDepthOfField::RenderApply()
{
	GRL_DRAW_SCOPE("Apply");

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetColorTargetOnly(PixelManager->GetActiveColorBufferTarget(), true);

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_DepthofFieldTex);

	Shader.SetDeclarationByName("AUTO_FOCUS", PostParams.bDepthOfFieldAutoFocus ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		mm::Vec3 DepthChange = ViewManager.GetDepthChange();
		float Distance = -((PostParams.DepthOfFieldDistance / DepthChange.X) + DepthChange.Y);
		float Range = -1.0f / (PostParams.DepthOfFieldRange / DepthChange.X);

		UniformUtil.SetValueVec4("scl", 1.0f, 1.0f, 0.0f, 0.0f);
		UniformUtil.SetValueVec4("ratio", Distance, Range, PostParams.DepthOfFieldBlend, PostParams.DepthOfFieldStrength);

		UniformUtil.EndUniformBlock();
	}

	uint32 DepthTexLocation = Program->GetTextureLocation("s0");
	uint32 InputTexLocation = Program->GetTextureLocation("s1");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(PostParams.bTMAA ? ml::DrPixelColorTargetType_PackedDepth_Temporal : ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(Pass2Target, InputTexLocation);

	if (PostParams.bDepthOfFieldAutoFocus)
	{
		uint32 FocusTexLocation = Program->GetTextureLocation("ratTex");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(AutoFocusTarget, FocusTexLocation);
	}

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(PixelManager->GetActiveColorBufferTarget());
	grlib::State::SetBlendStateOff();
}
