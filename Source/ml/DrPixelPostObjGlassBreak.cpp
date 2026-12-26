#include "DrPixelPostObjGlassBreak.h"

#include "DrAPCache.h"
#include "DrIniManager.h"
#include "DrManager.h"
#include "DrPixelPostObjGlassBreakBinary.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"
#include "File.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjGlassBreak::DrPixelPostObjGlassBreak(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	ml::File* GlassBreakFile = InDrawManager->GetIniManager().GetGlassBreakFile();

	BinData = mm::Cast<ml::bin::DrGlassBreakData>(GlassBreakFile->GetData());
	ShardCount = BinData->ShardCount;

	const void* BinRawData = mm::Mem::Offset(BinData, BinData->RawDataOffset);

	DataBuffer.Initialize(BinRawData, BinData->RawDataSize, grlib::BufferUsageFlag_Vertex | grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);
	DataBuffer.SetDebugName("Glass break data");

	VertexBuffer.Initialize(&DataBuffer, BinData->VertexDataOffset, BinData->VertexDataCount, BinData->VertexDataSize / BinData->VertexDataCount);
	VertexBuffer.SetDebugName("Glass break vtx");

	IndexBuffer.Initialize(&DataBuffer, BinData->IndexDataOffset, BinData->IndexDataCount, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int16);
	IndexBuffer.SetDebugName("Glass break idx");

	UniformBlock.Initialize(112 + ShardCount * sizeof(DirectX::XMFLOAT3X4), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	UniformBlock.SetDebugName("Glass break");

	Shards = mm::NewN<ml::DrPixelPostObjGlassBreakShard>(MM_TAG_ALLOC(InDrawManager->GetWorkMem()), BinData->ShardCount);
}

ml::DrPixelPostObjGlassBreak::~DrPixelPostObjGlassBreak()
{
	mm::DeleteN(ml::DrManager::Get().GetWorkMem(), Shards, ShardCount);
}

void ml::DrPixelPostObjGlassBreak::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrRenderView& RenderView = DrawManager->GetView();

	if (InState != ml::DrViewResizeState_Odd)
	{
		CaptureTarget.InitializeColorTarget(RenderView.OutputWidth / 2, RenderView.OutputHeight / 2, RenderView.bHDR ? grlib::Format_RGBA16F : grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		CaptureTarget.SetDebugName("Glass break capture");
	}
}

void ml::DrPixelPostObjGlassBreak::Update()
{
	if (not Flags.Test(ml::DrPixelPostObjGlassBreakFlag_Enable))
	{
		return;
	}

	if (Flags.Test(ml::DrPixelPostObjGlassBreakFlag_Reset))
	{
		Reset();

		Flags.Clear(ml::DrPixelPostObjGlassBreakFlag_Reset);
	}

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	TimeElapsed += DrawManager->GetSpeed();

	if (TimeElapsed >= PostParams.GlassBreakRepeatDuration)
	{
		Reset();
	}

	float MovementSpeed;
	float RotationSpeed;

	if (TimeElapsed <= PostParams.GlassBreakCrackDuration)
	{
		MovementSpeed = PostParams.GlassBreakMovementSpeed * PostParams.GlassBreakCrackSpeed;
		RotationSpeed = PostParams.GlassBreakRotationSpeed * PostParams.GlassBreakCrackSpeed;
	}
	else if (TimeElapsed <= (PostParams.GlassBreakCrackDuration + PostParams.GlassBreakWaitDuration))
	{
		MovementSpeed = 0.0f;
		RotationSpeed = 0.0f;
	}
	else
	{
		MovementSpeed = PostParams.GlassBreakMovementSpeed;
		RotationSpeed = PostParams.GlassBreakRotationSpeed;
	}

	for (uint32 i = 0; i < ShardCount; ++i)
	{
		ml::DrPixelPostObjGlassBreakShard& Shard = Shards[i];

		Shard.Position += Shard.LinearVelocity * MovementSpeed * DrawManager->GetSpeed();
		Shard.RotationAngle += Shard.AngularVelocity * RotationSpeed * DrawManager->GetSpeed();
	}

	grlib::BufferWriter Writer(UniformBlock.GetBuffer());

	mm::Vec3 LightDir = mm::Vec3::Normalize(PostParams.GlassBreakLightDir);

	Writer.Vec4(0.0f, 0.0f, -10.839f, 0.0f);
	Writer.Vec4(PostParams.GlassBreakLightFalloff, PostParams.GlassBreakLightRange, PostParams.GlassBreakLightIntensity * 0.2f, 0.0f);
	Writer.Vec4(LightDir.X, LightDir.Y, LightDir.Z, 0.0f);
	Writer.Mat44Transpose(ProjMatrix);

	for (uint32 i = 0; i < ShardCount; ++i)
	{
		const ml::bin::DrGlassBreakShard* BinShard = mm::Mem::Offset<ml::bin::DrGlassBreakShard>(BinData, BinData->ShardOffset, i);
		ml::DrPixelPostObjGlassBreakShard& Shard = Shards[i];

		mm::Mat44 RotationMatrix = mm::Mat44::RotationAxis(Shard.RotationAxis, Shard.RotationAngle);
		mm::Mat44 TranslationMatrix = mm::Mat44::Translation(Shard.Position);
		mm::Mat44 CenterMatrix = mm::Mat44::Translation(-mm::Vec3(BinShard->Position.x, BinShard->Position.y, 0.0f));

		Writer.Mat34Transpose(mm::Mat44::Mul(mm::Mat44::Mul(CenterMatrix, RotationMatrix), TranslationMatrix));
	}

	UniformBlock.Flush();
}

void ml::DrPixelPostObjGlassBreak::Reset()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	for (uint32 i = 0; i < ShardCount; ++i)
	{
		const ml::bin::DrGlassBreakShard* BinShard = mm::Mem::Offset<ml::bin::DrGlassBreakShard>(BinData, BinData->ShardOffset, i);
		ml::DrPixelPostObjGlassBreakShard& Shard = Shards[i];

		mm::Vec2 BreakVelocity = mm::Vec2(BinShard->Position.x / 8.0f, BinShard->Position.y / 4.5f) - PostParams.GlassBreakOffset;
		float BreakSpeed = mm::Math::Sat(1.0f - (mm::Vec2::Length(BreakVelocity) / mm::Math::Sqrt(12.5f))) * 0.01f;

		Shard.Position = mm::Vec3(BinShard->Position, 0.0f);
		Shard.LinearVelocity = mm::Vec3(mm::Vec2::Normalize(BreakVelocity), 1.0f) * mm::Vec3(PostParams.GlassBreakHorSpeed, PostParams.GlassBreakHorSpeed, PostParams.GlassBreakVertSpeed) * BreakSpeed;
		Shard.RotationAxis = mm::Vec3(mm::ThreadRand::Float(-2.0f, 2.0f), mm::ThreadRand::Float(-2.0f, 2.0f), 0.0f);

		if (mm::Math::Abs(Shard.RotationAxis.X) <= 0.001f and mm::Math::Abs(Shard.RotationAxis.Y) <= 0.001f)
		{
			Shard.RotationAxis = mm::Vec3::UnitX;
		}
		else
		{
			Shard.RotationAxis = mm::Vec3::Normalize(Shard.RotationAxis);
		}

		Shard.RotationAngle = 0.0f;
		Shard.AngularVelocity = mm::ThreadRand::Float(-0.1f, 0.1f);

		if (mm::Math::Abs(Shard.AngularVelocity) <= 0.001f)
		{
			Shard.AngularVelocity = 0.01f;
		}
	}

	const ml::DrRenderView& RenderView = DrawManager->GetView();

	ProjMatrix = mm::Mat44::Perspective(mm::Math::DegToRad(45.0f), mm::Math::FDiv(RenderView.OutputWidth, RenderView.OutputHeight), 0.1f, 100.1f);
	TimeElapsed = 0.0f;
}

void ml::DrPixelPostObjGlassBreak::Render()
{
	if (not Flags.Test(ml::DrPixelPostObjGlassBreakFlag_Enable))
	{
		return;
	}

	GRL_DRAW_SCOPE("Glass break");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	if (Flags.Test(ml::DrPixelPostObjGlassBreakFlag_Capture))
	{
		RenderCapture();

		Flags.Clear(ml::DrPixelPostObjGlassBreakFlag_Capture);
	}

	RenderPresent();
}

void ml::DrPixelPostObjGlassBreak::RenderCapture()
{
	GRL_DRAW_SCOPE("Capture");

	grlib::State::BarrierColorRead(grlib::State::GetMainColorTarget());
	grlib::State::SetColorTargetOnly(&CaptureTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelScl);

	Shader.SetDeclarationByName("PIXL_TYPE", 1);
	Shader.SetDeclarationByName("MRT_NUM", 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(grlib::State::GetMainColorTarget(), InputTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();
}

void ml::DrPixelPostObjGlassBreak::RenderPresent()
{
	GRL_DRAW_SCOPE("Present");

	grlib::State::GetMainColorTarget()->ClearColor(mm::Col4::Transparent.V);

	grlib::State::BarrierColorRead(&CaptureTarget);
	grlib::State::SetColorTargetOnly(grlib::State::GetMainColorTarget(), true);
	grlib::State::SetCullMode(grlib::CullMode_Front);
	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_glassbr);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	uint32 PostUniLocation = Program->GetUniformBlockLocation("U_POST");

	UniformBlock.BindUniformBlock(PostUniLocation);

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(&CaptureTarget, InputTexLocation);

	VertexBuffer.BindVertexBuffer(0, 0);
	IndexBuffer.Draw();

	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
}

void ml::DrPixelPostObjGlassBreak::Enable()
{
	if (Flags.Test(ml::DrPixelPostObjGlassBreakFlag_Enable))
	{
		return;
	}

	Flags.Set(ml::DrPixelPostObjGlassBreakFlag_Reset);
	Flags.Set(ml::DrPixelPostObjGlassBreakFlag_Capture);
	Flags.Set(ml::DrPixelPostObjGlassBreakFlag_Enable);
}

void ml::DrPixelPostObjGlassBreak::Disable()
{
	Flags.Clear(ml::DrPixelPostObjGlassBreakFlag_Reset);
	Flags.Clear(ml::DrPixelPostObjGlassBreakFlag_Capture);
	Flags.Clear(ml::DrPixelPostObjGlassBreakFlag_Enable);
}
