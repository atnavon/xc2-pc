#include "RenderManager.h"

#include "Emitter.h"
#include "EmitterManager.h"
#include "MaterialManager.h"
#include "ParticleManager.h"
#include "RenderStreamEmitter.h"
#include "RenderStreamKizuna.h"
#include "SwtPackData.h"

#include "grlib/BufferWriter.h"
#include "grlib/ColorTarget.h"
#include "grlib/Debug.h"
#include "grlib/DepthStencilTarget.h"
#include "grlib/ImmediateUniformBlock.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

#include "ml/DeviceFile.h"
#include "ml/DrDrawWorkInfo.h"
#include "ml/DrSHUtil.h"

static uint32 ParticleBufferStride = 0x20;
static uint32 EmitterBufferStride = 0x200;
static uint32 ShadowUniformBlockSize = 0x1F0;
static uint32 CommonUniformBlockSize = 0x230;

static float ScreenVertexData[] =
{
	-1.0f, -1.0f, 0.5f, 0.0f, 1.0f,
	 1.0f, -1.0f, 0.5f, 1.0f, 1.0f,
	 1.0f,  1.0f, 0.5f, 1.0f, 0.0f,
	-1.0f,  1.0f, 0.5f, 0.0f, 0.0f,
};

static uint8 ScreenIndexData[] =
{
	1, 2, 0, 3,
};

static uint8 SpriteVertexData[] =
{
	0,         0,
	UINT8_MAX, 0,
	UINT8_MAX, UINT8_MAX,
	0,         UINT8_MAX,
};

static uint8 QuadIndexData[] =
{
	1, 2, 0, 3,
};

static constexpr uint32 GetSpriteTessVertexCount()
{
	uint32 Count = 0;

	for (uint32 i = 0; i < ptlib::SPRITE_TESS_MAX; ++i)
	{
		uint32 Width = 2 * i + 1;

		for (uint32 j = 0; j < ptlib::SPRITE_TESS_MAX; ++j)
		{
			uint32 Height = 2 * j + 1;

			Count += (Width + 1) * (Height + 1);
		}
	}

	return Count;
}

static constexpr uint32 GetSpriteTessIndexCount()
{
	uint32 Count = 0;

	for (uint32 i = 0; i < ptlib::SPRITE_TESS_MAX; ++i)
	{
		uint32 Width = 2 * i + 1;

		for (uint32 j = 0; j < ptlib::SPRITE_TESS_MAX; ++j)
		{
			uint32 Height = 2 * j + 1;

			Count += Width * Height * 6;
		}
	}

	return Count;
}

ptlib::RenderManager* ptlib::RenderManager::Create()
{
	ptlib::RenderManager* RenderManager = mm::New<ptlib::RenderManager>(MM_TAG_ALLOC(ptlib::Mem_System));

	return RenderManager;
}

void ptlib::RenderManager::Destroy()
{
	MM_ASSERT(This);

	mm::Delete(ptlib::Mem_System, This);
}

ptlib::RenderManager::RenderManager()
{
	ScreenVertexBuffer.Initialize(ScreenVertexData, 4, 5 * sizeof(float));
	ScreenVertexBuffer.SetDebugName("Screen");

	SpriteVertexBuffer.Initialize(SpriteVertexData, 4, 2 * sizeof(int8));
	SpriteVertexBuffer.SetDebugName("Sprite");

	constexpr uint32 SpriteTessVertexCount = GetSpriteTessVertexCount();
	uint8 SpriteTessVertexData[SpriteTessVertexCount * 2];
	uint32 SpriteTessVertexDataCursor = 0;

	for (uint32 i = 0; i < ptlib::SPRITE_TESS_MAX; ++i)
	{
		uint32 Width = 2 * i + 1;
		float WidthRcp = 1.0f / Width;

		for (uint32 j = 0; j < ptlib::SPRITE_TESS_MAX; ++j)
		{
			uint32 Height = 2 * j + 1;
			float HeightRcp = 1.0f / Height;

			SpriteTessVertexOffsets[i][j] = SpriteTessVertexDataCursor / 2;

			for (uint32 y = 0; y <= Height; ++y)
			{
				for (uint32 x = 0; x <= Width; ++x)
				{
					SpriteTessVertexData[SpriteTessVertexDataCursor++] = (x * WidthRcp) * 255.0f;
					SpriteTessVertexData[SpriteTessVertexDataCursor++] = (y * HeightRcp) * 255.0f;
				}
			}
		}
	}

	SpriteTessVertexBuffer.Initialize(SpriteTessVertexData, SpriteTessVertexCount, 2 * sizeof(uint8));
	SpriteTessVertexBuffer.SetDebugName("Sprite tess");

	ScreenIndexBuffer.Initialize(ScreenIndexData, 4, grlib::PrimitiveType_TriangleStrip, grlib::IndexType_Int8);
	ScreenIndexBuffer.SetDebugName("Screen");

	SpriteIndexBuffer.Initialize(QuadIndexData, 4, grlib::PrimitiveType_TriangleStrip, grlib::IndexType_Int8);
	SpriteIndexBuffer.SetDebugName("Sprite");

	constexpr uint32 SpriteTessIndexCount = GetSpriteTessIndexCount();
	uint8 SpriteTessIndexData[SpriteTessIndexCount];
	uint16 SpriteTessIndexDataCursor = 0;

	for (uint32 i = 0; i < ptlib::SPRITE_TESS_MAX; ++i)
	{
		uint32 Width = 2 * i + 1;

		for (uint32 j = 0; j < ptlib::SPRITE_TESS_MAX; ++j)
		{
			uint32 Height = 2 * j + 1;

			SpriteTessIndexOffsets[i][j] = SpriteTessIndexDataCursor;
			SpriteTessIndexCounts[i][j] = Width * Height * 6;

			for (uint32 y = 0; y < Height; ++y)
			{
				for (uint32 x = 0; x < Width; ++x)
				{
					SpriteTessIndexData[SpriteTessIndexDataCursor++] = (y * (Width + 1)) + x + 1;
					SpriteTessIndexData[SpriteTessIndexDataCursor++] = ((y + 1) * (Width + 1)) + x + 1;
					SpriteTessIndexData[SpriteTessIndexDataCursor++] = (y * (Width + 1)) + x;
					SpriteTessIndexData[SpriteTessIndexDataCursor++] = ((y + 1) * (Width + 1)) + x;
					SpriteTessIndexData[SpriteTessIndexDataCursor++] = (y * (Width + 1)) + x;
					SpriteTessIndexData[SpriteTessIndexDataCursor++] = ((y + 1) * (Width + 1)) + x + 1;
				}
			}
		}
	}

	SpriteTessIndexBuffer.Initialize(SpriteTessIndexData, SpriteTessIndexCount, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int8);
	SpriteTessIndexBuffer.SetDebugName("Sprite tess");

	uint8 StripIndexData[ptlib::STRIP_VERTEX_MAX];

	for (uint32 i = 0; i < ptlib::STRIP_VERTEX_MAX; ++i)
	{
		StripIndexData[i] = i;
	}

	StripIndexBuffer.Initialize(StripIndexData, ptlib::STRIP_VERTEX_MAX, grlib::PrimitiveType_TriangleStrip, grlib::IndexType_Int8);
	StripIndexBuffer.SetDebugName("Strip");

	uint16 KizunaIndexData[ptlib::KIZUNA_INDEX_MAX];
	uint16 KizunaIndexDataCursor = 0;

	for (uint32 i = 0; i < ptlib::KIZUNA_POINT_MAX - 1; ++i)
	{
		for (uint32 j = 0; j < ptlib::KIZUNA_SECTION_MAX - 1; ++j)
		{
			KizunaIndexData[KizunaIndexDataCursor++] = (i * ptlib::KIZUNA_SECTION_MAX) + j;
			KizunaIndexData[KizunaIndexDataCursor++] = ((i + 1) * ptlib::KIZUNA_SECTION_MAX) + j;
			KizunaIndexData[KizunaIndexDataCursor++] = (i * ptlib::KIZUNA_SECTION_MAX) + j + 1;
			KizunaIndexData[KizunaIndexDataCursor++] = (i * ptlib::KIZUNA_SECTION_MAX) + j + 1;
			KizunaIndexData[KizunaIndexDataCursor++] = ((i + 1) * ptlib::KIZUNA_SECTION_MAX) + j;
			KizunaIndexData[KizunaIndexDataCursor++] = ((i + 1) * ptlib::KIZUNA_SECTION_MAX) + j + 1;
		}
	}

	KizunaIndexBuffer.Initialize(KizunaIndexData, ptlib::KIZUNA_INDEX_MAX, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int16);
	KizunaIndexBuffer.SetDebugName("Kizuna");

	static constexpr grlib::VertexFetchInput ScreenQuadVertexFetchInputs[] =
	{
		{ 0, 0, 0, grlib::Format_RGB32F },
		{ 0, 1, 12, grlib::Format_RG32F },
	};

	ScreenVertexFetch.Initialize(ScreenQuadVertexFetchInputs, mm::CountOf(ScreenQuadVertexFetchInputs));

	static constexpr grlib::VertexFetchInput ParticleVertexFetchInputs[] =
	{
		{ 0, 0, 0, grlib::Format_RGBA32F },
		{ 0, 1, 16, grlib::Format_RGBA32F },
		{ 0, 2, 32, grlib::Format_RGBA32F },
		{ 0, 3, 48, grlib::Format_RGBA32F },
		{ 0, 4, 64, grlib::Format_RGBA32F },
		{ 0, 5, 80, grlib::Format_RGBA32F },
		{ 0, 6, 96, grlib::Format_RGBA32F },
		{ 0, 7, 112, grlib::Format_RGBA32F },
		{ 0, 8, 128, grlib::Format_RGBA32F },
		{ 0, 9, 144, grlib::Format_RGBA32F },
		{ 0, 10, 160, grlib::Format_RGBA32F },
	};

	for (uint32 i = 0; i < 7; ++i)
	{
		ParticleVertexFetch[i].Initialize(ParticleVertexFetchInputs, 5 + i);
	}

	static constexpr grlib::VertexFetchInput InstancedParticleVertexFetchInputs[] =
	{
		{ 0, 0, 0, grlib::Format_RG8 },
		{ 1, 1, 0, grlib::Format_RGBA32F },
		{ 1, 2, 16, grlib::Format_RGBA32F },
		{ 1, 3, 32, grlib::Format_RGBA32F },
		{ 1, 4, 48, grlib::Format_RGBA32F },
		{ 1, 5, 64, grlib::Format_RGBA32F },
		{ 1, 6, 80, grlib::Format_RGBA32F },
		{ 1, 7, 96, grlib::Format_RGBA32F },
		{ 1, 8, 112, grlib::Format_RGBA32F },
		{ 1, 9, 128, grlib::Format_RGBA32F },
		{ 1, 10, 144, grlib::Format_RGBA32F },
		{ 1, 11, 160, grlib::Format_RGBA32F },
	};

	for (uint32 i = 0; i < 7; ++i)
	{
		InstancedParticleVertexFetch[i].Initialize(InstancedParticleVertexFetchInputs, 6 + i);
	}

	static constexpr grlib::VertexFetchInput CalcParticleVertexFetchInputs[] =
	{
		{ 0, 0, 0, grlib::Format_RGBA32F },
		{ 0, 1, 16, grlib::Format_RGB32UI },
	};

	CalcParticleVertexFetch.Initialize(CalcParticleVertexFetchInputs, mm::CountOf(CalcParticleVertexFetchInputs));

	static constexpr grlib::VertexFetchInput KizunaVertexFetchInputs[] =
	{
		{ 0, 0, 0, grlib::Format_RGBA32F },
		{ 0, 1, 16, grlib::Format_RG32F },
		{ 0, 2, 24, grlib::Format_RGBA8 },
	};

	KizunaVertexFetch.Initialize(KizunaVertexFetchInputs, mm::CountOf(KizunaVertexFetchInputs));

	ParticlesInstanceBuffer.Initialize(0x300000, grlib::BufferAccessFlag_Write);
	ParticlesInstanceBuffer.SetDebugName("Particles");

	ParticlesBuffer.Initialize(ParticleBufferStride * ptlib::PARTICLE_MAX, grlib::BufferUsageFlag_Storage | grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_Write);
	ParticlesBuffer.SetDebugName("Particles");

	EmittersBuffer.Initialize(EmitterBufferStride * ptlib::EMITTER_MAX, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	EmittersBuffer.SetDebugName("Emitters");

	ShadowUniformBlock[0].Initialize(ShadowUniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ShadowUniformBlock[0].SetDebugName("Shadow");

	ShadowUniformBlock[1].Initialize(ShadowUniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ShadowUniformBlock[1].SetDebugName("Shadow");

	CommonUniformBlock[0].Initialize(CommonUniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	CommonUniformBlock[0].SetDebugName("Common");

	CommonUniformBlock[1].Initialize(CommonUniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	CommonUniformBlock[1].SetDebugName("Common");

	CommonScreenUniformBlock[0].Initialize(CommonUniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	CommonScreenUniformBlock[0].SetDebugName("Common screen");

	CommonScreenUniformBlock[1].Initialize(CommonUniformBlockSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	CommonScreenUniformBlock[1].SetDebugName("Common screen");

	mm::Vec4 KizunaEmitterData[17];

	mm::Mem::Zero(KizunaEmitterData);

	KizunaUniformBlock.Initialize(&KizunaEmitterData, sizeof(KizunaEmitterData), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_None);
	KizunaUniformBlock.SetDebugName("Kizuna");

	static constexpr grlib::TextureAddress TextureAddressMap[] =
	{
		grlib::TextureAddress_Repeat,
		grlib::TextureAddress_ClampToEdge,
		grlib::TextureAddress_MirrorRepeat,
	};

	for (uint32 i = 0; i < ptlib::TextureAddressType_COUNT; ++i)
	{
		for (uint32 j = 0; j < ptlib::TextureAddressType_COUNT; ++j)
		{
			for (uint32 k = 0; k < ptlib::TextureAddressType_COUNT; ++k)
			{
				LinearSamplers[i][j][k].Initialize(TextureAddressMap[i], TextureAddressMap[j], TextureAddressMap[k], grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear, 1, 0.0f);
			}
		}
	}

	PointSampler.Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);

	ComparisonSampler.InitializeComparison(grlib::BorderColor_White, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear, grlib::ComparisonFunc_LessEqual);
	ShadowSampler.InitializeBorder(grlib::BorderColor_White, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);

	uint32 WhiteColor = 0xFFFFFFFF;

	WhiteTexture.Initialize2D(1, 1, 1, grlib::Format_RGBA8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	WhiteTexture.SetData(&WhiteColor, sizeof(uint32), 0, 1, false);
	WhiteTexture.SetDebugName("White");

	uint32 BlackColor = 0xFF000000;

	BlackTexture.Initialize2D(1, 1, 1, grlib::Format_RGBA8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	BlackTexture.SetData(&BlackColor, sizeof(uint32), 0, 1, false);
	BlackTexture.SetDebugName("Black");

	ml::DeviceFileReadParams ReadParams;

	ReadParams.MemHandle = ptlib::Mem_Resource;

	ml::DeviceFile::ReadSync("/effect/shader/shd_effect.wishp", ReadParams, &BinShaderData);

	ShaderList.Initialize(BinShaderData, 1011, true);

	for (uint32 i = 0; i < ptlib::ShaderType_COUNT; ++i)
	{
		ptlib::ShaderInfo& ShaderInfo = ShaderInfos[i];
		grlib::Shader* Shader = ShaderList.GetShader(i);

		ShaderInfo.VariationModeDeclIndex = Shader->GetDeclarationIndex("VERIATION_MODE");
		ShaderInfo.SoftModeDeclIndex = Shader->GetDeclarationIndex("SOFT_MODE");
		ShaderInfo.ShadowModeDeclIndex = Shader->GetDeclarationIndex("SHADOW_MODE");
		ShaderInfo.ClipModeDeclIndex = Shader->GetDeclarationIndex("CLIP_MODE");
		ShaderInfo.TemporalAADeclIndex = Shader->GetDeclarationIndex("USING_TEMPORAL_AA");
	}
}

ptlib::RenderManager::~RenderManager()
{
	mm::Free(ptlib::Mem_Resource, BinShaderData);
}

void ptlib::RenderManager::Begin()
{
	ParticlesInstanceBuffer.Begin();
}

void ptlib::RenderManager::End()
{
}

void ptlib::RenderManager::Draw(const ml::DrDrawWorkInfo* InDrawWorkInfo, bool bInBlurPass)
{
	GRL_DRAW_SCOPE("Effect");

	DrawWorkInfo = InDrawWorkInfo;
	ViewIndex = InDrawWorkInfo->ViewIndex ? 1 : 0;

	if (not bInBlurPass)
	{
		UpdateCommonUniformBlock(false);
		UpdateCommonUniformBlock(true);
		UpdateShadowUniformBlock();

		if (not bEmittersDirty)
		{
			UpdateEmittersUniformBlock();

			bEmittersDirty = true;
		}

		UpdateParticlesUniformBlock();
		CalculateParticles();
	}

	if (BlurTarget.GetWidth() != InDrawWorkInfo->OutputWidth / 2 or BlurTarget.GetHeight() != InDrawWorkInfo->OutputHeight / 2)
	{
		BlurTarget.InitializeColorTarget(InDrawWorkInfo->OutputWidth / 2, InDrawWorkInfo->OutputHeight / 2, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	}

	grlib::State::BarrierDepthStencilRead(DrawWorkInfo->ShadowMapDepthTarget[0]);
	grlib::State::BarrierDepthStencilRead(DrawWorkInfo->ShadowMapDepthTarget[1]);
	grlib::State::BarrierDepthStencilRead(DrawWorkInfo->ShadowMapDepthTarget[2]);
	grlib::State::BarrierDepthStencilRead(DrawWorkInfo->CoverMapDepthTarget);
	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	RenderTargetMode = ptlib::RenderTargetMode_None;

	if (ViewIndex == 0 and not bInBlurPass)
	{
		DrawKizuna();
	}

	DrawEmitters(bInBlurPass);
}

void ptlib::RenderManager::CalculateParticles()
{
	GRL_DRAW_SCOPE("Calc");

	grlib::State::SetBlendStateOff();
	grlib::State::SetColorWrite(true);
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetRasterizerDiscard(true);

	grlib::Shader* Shader = ShaderList.GetShader(ptlib::ShaderType_cm_particle);

	CalcParticleVertexFetch.BindVertexFetch();

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 ShadowUniBlkLocation = Program->GetUniformBlockLocation("CommonBuff");
	uint32 EmitterUniBlkLocation = Program->GetUniformBlockLocation("ReadBlock");

	ShadowUniformBlock[ViewIndex].BindUniformBlock(ShadowUniBlkLocation);

	for (ptlib::Emitter* Emitter : ptlib::EmitterManager::Get().GetActiveEmitters())
	{
		if (Emitter->IsRenderCheck() and Emitter->ParticleBufferCount)
		{
			GRL_DRAW_SCOPE_V("%s/%s", Emitter->BinHeader->Name, Emitter->GetName());

			EmittersBuffer.BindUniformBlock(EmitterUniBlkLocation, Emitter->EmitterBufferIndex * EmitterBufferStride, EmitterBufferStride);
			ParticlesBuffer.BindVertexBuffer(0, Emitter->ParticleBufferIndex * ParticleBufferStride, ParticleBufferStride);
			ParticlesBuffer.BindStorageBuffer(0);

			grlib::State::Draw(grlib::PrimitiveType_PointList, Emitter->ParticleBufferCount);
		}
	}

	grlib::State::SetRasterizerDiscard(false);
	grlib::State::BarrierOrderPrimitives();
}

void ptlib::RenderManager::SetEmittersDirty()
{
	bEmittersDirty = false;
}

void ptlib::RenderManager::DrawEmitters(bool bInBlurPass)
{
	GRL_DRAW_SCOPE("Draw");

	mm::InlineVector<ptlib::EmitterDrawInfo, ptlib::EMITTER_MAX> EmitterDrawInfos;

	SortEmitters(EmitterDrawInfos);

	grlib::State::SetBlendStateOff();

	if (not EmitterDrawInfos.IsEmpty())
	{
		int32 PrevPriority = -1;

		for (ptlib::EmitterDrawInfo& EmitterDrawInfo : EmitterDrawInfos)
		{
			if (PrevPriority <= 90 and EmitterDrawInfo.Priority > 90)
			{
				EmitterDrawInfo.bCapture = true;
			}

			PrevPriority = EmitterDrawInfo.Priority;
		}

		RenderEmitters(EmitterDrawInfos, bInBlurPass);
	}

	if (not bInBlurPass)
	{
		grlib::State::SetColorTargetOnly(DrawWorkInfo->ColorTarget, true);
		grlib::State::SetBlendStateOff();

		DrawSeparate();

		grlib::State::SetColorTargetOnly(DrawWorkInfo->ColorTarget, true);
		grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);

		float BlurX = 0.0f;
		float BlurY = 0.0f;
		float BlurStrength = 0.0f;

		for (ptlib::Emitter* Emitter : ptlib::EmitterManager::Get().GetActiveEmitters())
		{
			if (Emitter->BinArg->Type == ptlib::bin::EmitterType_ScreenBlur)
			{
				if (not Emitter->Particles.IsEmpty())
				{
					ptlib::Particle* Particle = Emitter->Particles.GetHead();

					BlurX = Particle->Params.Position.X / ptlib::SCREEN_WIDTH;
					BlurY = Particle->Params.Position.Y / ptlib::SCREEN_HEIGHT;
					BlurStrength = Particle->Params.Size.X;
				}
			}
		}

		if (BlurStrength > MM_SMALL_FLOAT and ViewIndex == 0)
		{
			grlib::State::SetColorTargetOnly(&BlurTarget, true);

			DrawScreen(DrawWorkInfo->ColorTarget, mm::Vec2::Zero, mm::Vec2::One, mm::Col4::White, mm::Vec2::Zero, mm::Vec2::One);

			grlib::State::BarrierColorRead(&BlurTarget);
			grlib::State::SetColorTargetOnly(DrawWorkInfo->ColorTarget, true);

			DrawScreen(&BlackTexture, mm::Vec2::Zero, mm::Vec2::One, mm::Col4::Black, mm::Vec2::Zero, mm::Vec2::One);

			grlib::State::BarrierColorRead(DrawWorkInfo->ColorTarget);
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add);

			for (uint32 i = 0; i < 5; ++i)
			{
				float BlurScale = (BlurStrength * 0.25f) * i;
				float BlurWidth = BlurScale * 0.1f;
				float BlurHeight = BlurScale * 0.1f;

				mm::Vec2 Position;
				mm::Vec2 Size;
				mm::Col4 Color;
				mm::Vec2 UvOffset;
				mm::Vec2 UvScale;

				Color = mm::Col4(1.0f, 1.0f, 1.0f, 0.2f);

				Position.X = 0.0f - BlurWidth;
				Position.Y = 0.0f - BlurHeight;
				Size.X = BlurX + BlurWidth;
				Size.Y = BlurY + BlurHeight;
				UvOffset.X = 0.0f;
				UvOffset.Y = 0.0f;
				UvScale.X = BlurX;
				UvScale.Y = BlurY;

				DrawScreen(&BlurTarget, Position, Size, Color, UvOffset, UvScale);

				Position.X = BlurX;
				Position.Y = 0.0f - BlurHeight;
				Size.X = 1.0f + BlurWidth;
				Size.Y = BlurY + BlurHeight;
				UvOffset.X = BlurX;
				UvOffset.Y = 0.0f;
				UvScale.X = 1.0f;
				UvScale.Y = BlurY;

				DrawScreen(&BlurTarget, Position, Size, Color, UvOffset, UvScale);

				Position.X = 0.0f - BlurWidth;
				Position.Y = BlurY;
				Size.X = BlurX + BlurWidth;
				Size.Y = 1.0f + BlurHeight;
				UvOffset.X = 0.0f;
				UvOffset.Y = BlurY;
				UvScale.X = BlurX;
				UvScale.Y = 1.0f;

				DrawScreen(&BlurTarget, Position, Size, Color, UvOffset, UvScale);

				Position.X = BlurX;
				Position.Y = BlurY;
				Size.X = 1.0f + BlurWidth;
				Size.Y = 1.0f + BlurHeight;
				UvOffset.X = BlurX;
				UvOffset.Y = BlurY;
				UvScale.X = 1.0f;
				UvScale.Y = 1.0f;

				DrawScreen(&BlurTarget, Position, Size, Color, UvOffset, UvScale);
			}

			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
		}
	}
}

void ptlib::RenderManager::SortEmitters(mm::InlineVector<ptlib::EmitterDrawInfo, ptlib::EMITTER_MAX>& OutEmitterDrawInfos)
{
	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();
	ptlib::Emitter* IterEmitter = ptlib::EmitterManager::Get().GetRenderListHead();

	while (IterEmitter)
	{
		if (IterEmitter->IsRenderCheck()
			and IterEmitter->IsDisp()
			and IterEmitter->ViewIndex == DrawWorkInfo->ViewIndex
			and IterEmitter->BinArg->ShaderType != 5)
		{
			ptlib::EmitterDrawInfo& Sort = OutEmitterDrawInfos.Add();

			Sort.Priority = mm::Math::Clamp(IterEmitter->Priority + IterEmitter->Params.Priority, 0, UINT8_MAX);
			Sort.bSeparate = IterEmitter->BinArg->RenderType == ptlib::bin::RenderType_Separate;
			Sort.Depth = mm::Mat44::TransformPos(CameraParams.ViewMatrix, mm::Mat44::GetTranslation(IterEmitter->Params.Matrix)).Z;
			Sort.Emitter = IterEmitter;
		}

		IterEmitter = IterEmitter->RenderListNext;
	}

	OutEmitterDrawInfos.StableSort([](const ptlib::EmitterDrawInfo& DrawInfo1, const ptlib::EmitterDrawInfo& DrawInfo2)
	{
		if (DrawInfo1.Priority < DrawInfo2.Priority)
		{
			return true;
		}
		else if (DrawInfo1.Priority > DrawInfo2.Priority)
		{
			return false;
		}

		if (DrawInfo1.bSeparate and not DrawInfo2.bSeparate)
		{
			return true;
		}
		else if (not DrawInfo1.bSeparate and DrawInfo2.bSeparate)
		{
			return false;
		}

		return DrawInfo1.Depth < DrawInfo2.Depth;
	});
}

void ptlib::RenderManager::RenderEmitters(const mm::InlineVector<ptlib::EmitterDrawInfo, ptlib::EMITTER_MAX>& InEmitterDrawInfos, bool bInBlurPass)
{
	for (const ptlib::EmitterDrawInfo& DrawInfo : InEmitterDrawInfos)
	{
		ptlib::Emitter* Emitter = DrawInfo.Emitter;

		bool bIsBlur = Emitter->BinArg->Type == ptlib::bin::EmitterType_Blur;

		if (bInBlurPass != bIsBlur)
		{
			continue;
		}

		if (DrawInfo.bCapture and not bIsBlur)
		{
			DrawCapture();
		}

		bool bSeparate = Emitter->BinArg->RenderType == ptlib::bin::RenderType_Separate or DrawInfo.Priority == 91;
		bool bDepthTest = false;

		switch (Emitter->BinArg->Flags & ptlib::bin::EmitterArgFlag_SoftTypeMask)
		{
			case 0:
				bDepthTest = true;
				break;
			case 1:
				bDepthTest = Emitter->BinArg->Params[EM_PARAM_P_SOFT_DEPTH_CLAMP] == 0.0f;
				break;
			case 2:
				bDepthTest = false;
				break;
			default:
				MM_UNREACHABLE();
		}

		if (bDepthTest and DrawInfo.Priority < 251)
		{
			grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		}
		else
		{
			grlib::State::SetDepthStateOff();
		}

		grlib::State::SetStencilStateOff();

		SetAlphaType(Emitter->BinArg->AlphaType);

		if (bSeparate)
		{
			if (mm::OneOf(Emitter->BinArg->AlphaType, ptlib::bin::AlphaType_AddBloom, ptlib::bin::AlphaType_BlendBloom))
			{
				SetRenderTargetMode(ptlib::RenderTargetMode_SeparateColorBloom);
			}
			else
			{
				SetRenderTargetMode(ptlib::RenderTargetMode_SeparateColor);
			}
		}
		else
		{
			if (bIsBlur and DrawWorkInfo->MotionBlurTarget)
			{
				SetRenderTargetMode(ptlib::RenderTargetMode_Blur);
			}
			else
			{
				if (mm::OneOf(Emitter->BinArg->AlphaType, ptlib::bin::AlphaType_AddBloom, ptlib::bin::AlphaType_BlendBloom))
				{
					if (DrawWorkInfo->ResponsiveAAMaskTarget)
					{
						SetRenderTargetMode(ptlib::RenderTargetMode_ColorAABloom);
					}
					else
					{
						SetRenderTargetMode(ptlib::RenderTargetMode_ColorBloom);
					}
				}
				else
				{
					if (DrawWorkInfo->ResponsiveAAMaskTarget)
					{
						SetRenderTargetMode(ptlib::RenderTargetMode_ColorAA);
					}
					else
					{
						SetRenderTargetMode(ptlib::RenderTargetMode_Color);
					}
				}
			}
		}

		RenderEmitter(Emitter, bSeparate);
	}
}

void ptlib::RenderManager::RenderEmitter(ptlib::Emitter* InEmitter, bool bInSeparate)
{
	if (InEmitter->Particles.IsEmpty())
	{
		return;
	}

	ptlib::Particle* PropertyParticle = nullptr;

	if (mm::OneOf(InEmitter->DrawType, ptlib::EmitterDrawType_Strip, ptlib::EmitterDrawType_String, ptlib::EmitterDrawType_WeaponTrail))
	{
		PropertyParticle = InEmitter->GetTrailPropertyParticle();
	}

	uint8 VariationMode = InEmitter->VariationType;
	bool bFlowMap = false;

	for (ptlib::Particle* Particle : InEmitter->Particles)
	{
		if (Particle->Ext->FlowMapValue > MM_SMALL_FLOAT)
		{
			bFlowMap = true;

			break;
		}
	}

	if (bFlowMap)
	{
		switch (VariationMode)
		{
			case 8:
				VariationMode = 7;
				break;
			case 6:
				VariationMode = 5;
				break;
			case 3:
				VariationMode = 4;
				break;
		}
	}

	uint32 VertexStride = InEmitter->RenderStream->GetVertexStride();

	if (InEmitter->DrawType != ptlib::EmitterDrawType_WeaponTrail)
	{
		if (void* StreamPtr = InEmitter->LockStream())
		{
			uint32 ParticleCount = 0;
			uint32 StripSegmentCount = 0;

			for (ptlib::Particle* Particle : InEmitter->Particles)
			{
				switch (InEmitter->DrawType)
				{
					case ptlib::EmitterDrawType_Sprite:
					{
						if (InEmitter->BinArg->RotationType == ptlib::bin::RotationType_FitDir)
						{
							if (mm::Vec3::IsNearlyZero(Particle->Params.Velocity))
							{
								Particle->Params.Rotation = Particle->Params.Direction;
							}
							else
							{
								Particle->Params.Rotation = Particle->Params.Velocity;
							}
						}

						UpdateParticleDataNormal(StreamPtr, Particle, VariationMode);
						StreamPtr = mm::Mem::Offset(StreamPtr, VertexStride);

						break;
					}
					case ptlib::EmitterDrawType_Strip:
					{
						if (Particle != PropertyParticle)
						{
							ptlib::Particle* StartParticle = InEmitter->Particles.GetPrev(Particle);
							ptlib::Particle* EndParticle = Particle;

							if (StartParticle == PropertyParticle)
							{
								StartParticle = Particle;
								EndParticle = InEmitter->Particles.GetNext(Particle, true);
							}

							mm::Vec3 StartPosition = StartParticle->Params.Position;
							mm::Vec3 EndPosition = EndParticle->Params.Position;

							UpdateParticleDataStrip(StreamPtr, Particle, PropertyParticle, VariationMode, 0, StripSegmentCount, StartPosition, EndPosition);
							StreamPtr = mm::Mem::Offset(StreamPtr, VertexStride);

							UpdateParticleDataStrip(StreamPtr, Particle, PropertyParticle, VariationMode, 1, StripSegmentCount, StartPosition, EndPosition);
							StreamPtr = mm::Mem::Offset(StreamPtr, VertexStride);

							StripSegmentCount++;
						}

						break;
					}
					case ptlib::EmitterDrawType_String:
					{
						UpdateParticleDataString(StreamPtr, Particle, PropertyParticle, VariationMode, 0, StripSegmentCount);
						StreamPtr = mm::Mem::Offset(StreamPtr, VertexStride);

						UpdateParticleDataString(StreamPtr, Particle, PropertyParticle, VariationMode, 1, StripSegmentCount);
						StreamPtr = mm::Mem::Offset(StreamPtr, VertexStride);

						StripSegmentCount++;

						break;
					}
					default:
					{
						MM_UNREACHABLE();
					}
				}

				ParticleCount++;

				if (StripSegmentCount >= ptlib::STRIP_VERTEX_MAX / 2)
				{
					break;
				}
			}

			if (InEmitter->DrawType == ptlib::EmitterDrawType_Sprite)
			{
				InEmitter->UnlockStream(ParticleCount);
			}
			else
			{
				InEmitter->UnlockStream(StripSegmentCount);
			}

			RenderEmitter(InEmitter, ParticleCount, VariationMode, bInSeparate);
		}
	}
	else
	{
		ptlib::Particle* Particle = InEmitter->Particles.GetNext(InEmitter->Particles.GetHead());

		if (Particle->Params.Life and InEmitter->Caster->Callback)
		{
			mm::Mat44 ModelMatrix;

			InEmitter->Caster->Callback->ICasterCallback_GetMatrix(ModelMatrix);

			float AnimStartTime = Particle->Params.Pivot.X + InEmitter->Params.WeaponTrailTime;
			float OuterScale = Particle->Params.Pivot.Y + InEmitter->Params.WeaponTrailScale;
			float InnerScale = Particle->Params.Size.Y;
			int32 FrameMax = mm::Math::Trunc(Particle->Params.Life * (Particle->Params.Size.X / InEmitter->Params.Scale));
			int32 FrameEnd = mm::Math::Trunc((InEmitter->Caster->Callback->ICasterCallback_GetMotionTime() * 300.0f) - AnimStartTime);

			if (InEmitter->AnimationTime <= 1.0f)
			{
				InEmitter->WeaponTrailFrameStart = FrameEnd;

				return;
			}

			int32 FrameCount = FrameEnd - InEmitter->WeaponTrailFrameStart;

			if (FrameCount <= 0 or FrameCount >= FrameMax)
			{
				FrameCount = FrameMax;
			}

			if (void* StreamPtr = InEmitter->LockStream())
			{
				void* StreamCursor = StreamPtr;
				uint32 ParticleCount = 0;

				for (int32 i = 0; i < FrameCount; ++i)
				{
					mm::Vec3 Pos0;
					mm::Vec3 Pos1;

					if (GetWeaponTrailFramePos(InEmitter, Pos0, Pos1, FrameEnd - i))
					{
						mm::Vec3 Center = mm::Mat44::TransformPos(ModelMatrix, Pos1);
						mm::Vec3 Vector = Center - mm::Mat44::TransformPos(ModelMatrix, Pos0);
						mm::Vec3 Outer = Center + (Vector * OuterScale);
						mm::Vec3 Inner = Outer - (Vector * InnerScale);

						UpdateParticleDataWeaponTrail(StreamCursor, Particle, PropertyParticle, VariationMode, 0, Outer);
						StreamCursor = mm::Mem::Offset(StreamCursor, VertexStride);

						UpdateParticleDataWeaponTrail(StreamCursor, Particle, PropertyParticle, VariationMode, 1, Inner);
						StreamCursor = mm::Mem::Offset(StreamCursor, VertexStride);

						ParticleCount++;

						if (ParticleCount >= ptlib::STRIP_VERTEX_MAX / 2)
						{
							break;
						}
					}
				}

				StreamCursor = StreamPtr;

				for (uint32 i = 0; i < ParticleCount; ++i)
				{
					grlib::BufferWriter Writer;

					Writer.SetBuffer(StreamCursor, 76);
					Writer.Float(mm::Math::FDiv(i, ParticleCount - 1));
					StreamCursor = mm::Mem::Offset(StreamCursor, VertexStride);

					Writer.SetBuffer(StreamCursor, 76);
					Writer.Float(mm::Math::FDiv(i, ParticleCount - 1));
					StreamCursor = mm::Mem::Offset(StreamCursor, VertexStride);
				}

				InEmitter->UnlockStream(ParticleCount);

				RenderEmitter(InEmitter, ParticleCount, VariationMode, bInSeparate);
			}
		}
	}
}

void ptlib::RenderManager::RenderEmitter(ptlib::Emitter* InEmitter, uint32 InParticleCount, uint8 InVariationMode, bool bInSeparate)
{
	GRL_DRAW_SCOPE_V("%s/%s", InEmitter->BinHeader->Name, InEmitter->GetName());

	ptlib::RenderEmitterParams RenderParams;

	RenderParams.Texture0 = mm::Cast<ptlib::MaterialTexture>(InEmitter->Resources[InEmitter->BinArg->ResourceIndices[InEmitter->BinArg->Texture2Index]]);
	RenderParams.Texture0AddressU = InEmitter->BinArg->Texture2AddressU >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture2AddressU);
	RenderParams.Texture0AddressV = InEmitter->BinArg->Texture2AddressV >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture2AddressV);
	RenderParams.Texture1 = mm::Cast<ptlib::MaterialTexture>(InEmitter->Resources[InEmitter->BinArg->ResourceIndices[InEmitter->BinArg->Texture3Index]]);
	RenderParams.Texture1AddressU = InEmitter->BinArg->Texture3AddressU >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture3AddressU);
	RenderParams.Texture1AddressV = InEmitter->BinArg->Texture3AddressV >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture3AddressV);
	RenderParams.Texture2 = mm::Cast<ptlib::MaterialTexture>(InEmitter->Resources[InEmitter->BinArg->ResourceIndices[InEmitter->BinArg->Texture1Index]]);
	RenderParams.Texture2AddressU = InEmitter->BinArg->Texture1AddressU >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture1AddressU);
	RenderParams.Texture2AddressV = InEmitter->BinArg->Texture1AddressV >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture1AddressV);
	RenderParams.Texture2AddressW = InEmitter->BinArg->Texture1AddressW >= ptlib::TextureAddressType_COUNT ? ptlib::TextureAddressType_Repeat : ptlib::TextureAddressType(InEmitter->BinArg->Texture1AddressW);
	RenderParams.MaskTexture = mm::Cast<ptlib::MaterialTexture>(InEmitter->Resources[3]);

	bool b3D = true;

	switch (InEmitter->DrawType)
	{
		case ptlib::EmitterDrawType_Strip:
		case ptlib::EmitterDrawType_String:
		case ptlib::EmitterDrawType_WeaponTrail:
			b3D = false;
			break;
	}

	if (b3D)
	{
		if (mm::OneOf(InVariationMode, 10, 15))
		{
			RenderParams.Texture3D = RenderParams.Texture2;
		}
	}

	SetAlphaType(InEmitter->BinArg->AlphaType);

	RenderParams.DrawType = InEmitter->DrawType;

	if (InEmitter->BinArg->Type == ptlib::bin::EmitterType_Blur)
	{
		RenderParams.VariationMode = NO_INDEX;
	}
	else
	{
		RenderParams.VariationMode = InVariationMode;
	}

	if (InEmitter->Params.SoftMode != NO_INDEX)
	{
		RenderParams.SoftMode = InEmitter->Params.SoftMode;
	}
	else
	{
		switch (InEmitter->BinArg->Flags & ptlib::bin::EmitterArgFlag_SoftTypeMask)
		{
			case 0:
			case 2:
				RenderParams.SoftMode = 2;
				break;
			case 1:
				RenderParams.SoftMode = 1;
				break;
			default:
				MM_UNREACHABLE();
		}
	}

	if (InEmitter->BinArg->Params[EM_PARAM_P_DIR_LIGHT] > 0.00001f)
	{
		RenderParams.ShadowMode = 2;
	}

	if (InEmitter->BinArg->ClipType == 1)
	{
		RenderParams.ClipMode = 2;
	}
	else
	{
		RenderParams.ClipMode = 1;
	}

	if (not bInSeparate and DrawWorkInfo->ResponsiveAAMaskTarget)
	{
		RenderParams.TemporalAAMode = 2;
	}
	else
	{
		RenderParams.TemporalAAMode = 1;
	}

	RenderParams.ParticleCount = InParticleCount;
	RenderParams.EmitterBufferOffset = InEmitter->EmitterBufferIndex * EmitterBufferStride;
	RenderParams.bScreenSpace = InEmitter->BinArg->StartAxisType == ptlib::bin::AxisType_ScreenSpace;
	RenderParams.TessLevel = InEmitter->Params.TessLevel;
	RenderParams.bCoverMap = InEmitter->Params.bCoverMap;

	RenderEmitter(InEmitter->RenderStream, RenderParams);
}

void ptlib::RenderManager::RenderEmitter(ptlib::RenderStreamEmitter* InStream, ptlib::RenderEmitterParams& InParams)
{
	if (InParams.ParticleCount == 0)
	{
		return;
	}

	ptlib::ShaderType ShaderType = ptlib::ShaderType_normal_particle;

	if (InParams.VariationMode == NO_INDEX)
	{
		ShaderType = ptlib::ShaderType_blur_particle;
	}
	else
	{
		switch (InParams.DrawType)
		{
			case ptlib::EmitterDrawType_Sprite:
				ShaderType = ptlib::ShaderType_normal_particle;
				break;
			case ptlib::EmitterDrawType_Strip:
				ShaderType = ptlib::ShaderType_strip_particle;
				break;
			case ptlib::EmitterDrawType_String:
				ShaderType = ptlib::ShaderType_string_particle;
				break;
			case ptlib::EmitterDrawType_WeaponTrail:
				ShaderType = ptlib::ShaderType_strip2_particle;
				break;
			default:
				MM_UNREACHABLE();
		}
	}

	grlib::Shader* Shader = ShaderList.GetShader(ShaderType);

	Shader->SetDeclaration(ShaderInfos[ShaderType].VariationModeDeclIndex, InParams.VariationMode);
	Shader->SetDeclaration(ShaderInfos[ShaderType].SoftModeDeclIndex, InParams.SoftMode);
	Shader->SetDeclaration(ShaderInfos[ShaderType].ShadowModeDeclIndex, InParams.ShadowMode);
	Shader->SetDeclaration(ShaderInfos[ShaderType].ClipModeDeclIndex, InParams.ClipMode);
	Shader->SetDeclaration(ShaderInfos[ShaderType].TemporalAADeclIndex, InParams.TemporalAAMode);

	if (InParams.TessLevel > 0 and ShaderType == ptlib::ShaderType_normal_particle)
	{
		SpriteTessVertexBuffer.BindVertexBuffer(0, SpriteTessVertexOffsets[InParams.TessLevel][InParams.TessLevel]);
	}
	else
	{
		if (InParams.DrawType == ptlib::EmitterDrawType_Sprite)
		{
			SpriteVertexBuffer.BindVertexBuffer(0, 0);
		}
		else
		{
			InStream->GetVertexBuffer()->BindVertexBuffer(0, ptlib::STRIP_VERTEX_MAX * ptlib::DblNow);
		}
	}

	Shader->BindProgram();

	InStream->GetVertexFetch()->BindVertexFetch();

	grlib::Texture* Texture0 = InParams.Texture0 ? &InParams.Texture0->Texture : &WhiteTexture;

	Texture0->BindTexture(0);

	LinearSamplers[InParams.Texture0AddressU][InParams.Texture0AddressV][ptlib::TextureAddressType_Repeat].BindSampler(0);

	grlib::Texture* Texture1 = InParams.Texture1 ? &InParams.Texture1->Texture : &WhiteTexture;

	Texture1->BindTexture(1);

	LinearSamplers[InParams.Texture1AddressU][InParams.Texture1AddressV][ptlib::TextureAddressType_Repeat].BindSampler(1);

	grlib::Texture* Texture2 = InParams.Texture2 ? &InParams.Texture2->Texture : &WhiteTexture;

	Texture2->BindTexture(2);

	LinearSamplers[InParams.Texture2AddressU][InParams.Texture2AddressV][ptlib::TextureAddressType_Repeat].BindSampler(2);

	grlib::Texture* MaskTexture = InParams.MaskTexture ? &InParams.MaskTexture->Texture : &WhiteTexture;

	MaskTexture->BindTexture(6);

	LinearSamplers[InParams.MaskTextureAddress][InParams.MaskTextureAddress][InParams.MaskTextureAddress].BindSampler(6);

	DrawWorkInfo->EffectCaptureTarget->BindTexture(3);

	LinearSamplers[InParams.MaskTextureAddress][InParams.MaskTextureAddress][InParams.MaskTextureAddress].BindSampler(3);

	if (InParams.Texture3D)
	{
		InParams.Texture3D->Texture.BindTexture(4);

		LinearSamplers[InParams.Texture2AddressU][InParams.Texture2AddressV][InParams.Texture2AddressW].BindSampler(4);
	}

	if (DrawWorkInfo->DownLinearDepthTarget)
	{
		DrawWorkInfo->DownLinearDepthTarget->BindTexture(5);

		PointSampler.BindSampler(5);
	}

	DrawWorkInfo->ShadowMapDepthTarget[1]->BindTexture(7);
	DrawWorkInfo->ShadowMapDepthTarget[2]->BindTexture(8);
	DrawWorkInfo->CoverMapDepthTarget->BindTexture(9);

#ifdef SWITCH2_EDITION
	ShadowSampler.BindSampler(7);
	ShadowSampler.BindSampler(8);
#else
	ComparisonSampler.BindSampler(7);
	ComparisonSampler.BindSampler(8);
#endif

	ComparisonSampler.BindSampler(9);

	ShadowUniformBlock[ViewIndex].BindUniformBlock(4);
	ParticlesBuffer.BindStorageBuffer(0);
	EmittersBuffer.BindUniformBlock(2, InParams.EmitterBufferOffset, EmitterBufferStride);

	if (InParams.bScreenSpace)
	{
		CommonScreenUniformBlock[ViewIndex].BindUniformBlock(1);
	}
	else
	{
		CommonUniformBlock[ViewIndex].BindUniformBlock(1);
	}

	if (InParams.DrawType == ptlib::EmitterDrawType_Sprite)
	{
		ParticlesInstanceBuffer.BindVertexBuffer(1, InStream->GetVertexOffset(), InStream->GetVertexStride());

		if (InParams.TessLevel > 0 and ShaderType == ptlib::ShaderType_normal_particle)
		{
			SpriteTessIndexBuffer.DrawInstanced(InParams.ParticleCount, SpriteTessIndexOffsets[InParams.TessLevel][InParams.TessLevel], SpriteTessIndexCounts[InParams.TessLevel][InParams.TessLevel]);
		}
		else
		{
			SpriteIndexBuffer.DrawInstanced(InParams.ParticleCount);
		}
	}
	else if (InParams.DrawType == ptlib::EmitterDrawType_Strip)
	{
		StripIndexBuffer.Draw(0, 2 * InParams.ParticleCount - 2);
	}
	else
	{
		StripIndexBuffer.Draw(0, 2 * InParams.ParticleCount);
	}
}

void ptlib::RenderManager::DrawKizuna()
{
	GRL_DRAW_SCOPE("Kizuna");

	ptlib::RenderKizunaParams RenderParams;

	RenderParams.VariationMode = 0;
	RenderParams.SoftMode = 1;
	RenderParams.ShadowMode = 1;
	RenderParams.ClipMode = 1;

	if (DrawWorkInfo->ResponsiveAAMaskTarget)
	{
		RenderParams.TemporalAAMode = 2;
	}
	else
	{
		RenderParams.TemporalAAMode = 1;
	}

	grlib::State::SetCullMode(grlib::CullMode_Front);

	if (DrawWorkInfo->ResponsiveAAMaskTarget)
	{
		SetRenderTargetMode(ptlib::RenderTargetMode_ColorAABloom);
	}
	else
	{
		SetRenderTargetMode(ptlib::RenderTargetMode_ColorBloom);
	}

	ptlib::KizunaLink* KizunaLinks = ptlib::EmitterManager::Get().GetKizunaLinks();

	for (uint32 i = 0; i < ptlib::KIZUNA_MAX; ++i)
	{
		ptlib::KizunaLink* KizunaLink = &KizunaLinks[i];

		if (KizunaLink->Params.bDisp)
		{
			if (void* StreamPtr = KizunaLink->RenderStream->Lock())
			{
				grlib::BufferWriter Writer(StreamPtr);

				for (uint32 j = 0; j < ptlib::KIZUNA_POINT_MAX; ++j)
				{
					static constexpr uint8 DistanceMax = (ptlib::KIZUNA_POINT_MAX / 2) - 1;
					uint8 Distance = j;

					if (Distance > DistanceMax)
					{
						Distance = ptlib::KIZUNA_POINT_MAX - Distance - 1;
					}

					RenderParams.Bloom = KizunaLink->Params.Bloom;
					RenderParams.Texture = KizunaLink->Params.Texture;

					mm::Col4b Color;

					Color.R = (KizunaLink->Params.Color2.R - KizunaLink->Params.Color1.R) * Distance / DistanceMax + KizunaLink->Params.Color1.R;
					Color.G = (KizunaLink->Params.Color2.G - KizunaLink->Params.Color1.G) * Distance / DistanceMax + KizunaLink->Params.Color1.G;
					Color.B = (KizunaLink->Params.Color2.B - KizunaLink->Params.Color1.B) * Distance / DistanceMax + KizunaLink->Params.Color1.B;
					Color.A = (KizunaLink->Params.Color2.A - KizunaLink->Params.Color1.A) * Distance / DistanceMax + KizunaLink->Params.Color1.A;

					if (j < KizunaLink->Params.FadeIndex)
					{
						Color.A = 0;
					}
					else if (j == KizunaLink->Params.FadeIndex)
					{
						Color.A = UINT8_MAX;
					}

					if (Distance < DistanceMax / 2)
					{
						Color.A = Color.A * Distance * 32 / 128;
					}

					mm::Vec3 Dir;

					if (j == ptlib::KIZUNA_POINT_MAX - 1)
					{
						Dir = mm::Vec3::Normalize(KizunaLink->Params.Points[j] - KizunaLink->Params.Points[j - 1]);
					}
					else
					{
						Dir = mm::Vec3::Normalize(KizunaLink->Params.Points[j + 1] - KizunaLink->Params.Points[j]);
					}

					for (uint32 k = 0; k < ptlib::KIZUNA_SECTION_MAX; ++k)
					{
						float Sin;
						float Cos;

						mm::Math::SinCos((k * MM_PI2) / (ptlib::KIZUNA_SECTION_MAX - 1), Sin, Cos);

						mm::Quat Rotation = mm::Quat::NormalNormal(mm::Vec3::UnitZ, Dir);
						mm::Vec3 Offset = mm::Quat::Rotate(Rotation, mm::Vec3(Sin, -Cos, 0) * 0.025f);

						Writer.Vec3(KizunaLink->Params.Points[j] + Offset);
						Writer.Float(0.0f);
						Writer.Float(KizunaLink->Params.ScrollU + (KizunaLink->Params.TilingU * mm::Math::FDiv(k, ptlib::KIZUNA_SECTION_MAX - 1)));
						Writer.Float(KizunaLink->Params.ScrollV + (KizunaLink->Params.TilingV * mm::Math::FDiv(j, ptlib::KIZUNA_POINT_MAX - 1)));
						Writer.UInt32(Color.RGBA);
					}
				}

				KizunaLink->RenderStream->Unlock();

				RenderKizuna(KizunaLink->RenderStream, RenderParams);
			}
		}
	}

	grlib::State::SetCullModeOff();
}

void ptlib::RenderManager::RenderKizuna(ptlib::RenderStreamKizuna* InStream, ptlib::RenderKizunaParams& InParams)
{
	grlib::Shader* Shader = ShaderList.GetShader(ptlib::ShaderType_cylinder_particle);

	Shader->SetDeclaration(ShaderInfos[ptlib::ShaderType_cylinder_particle].VariationModeDeclIndex, InParams.VariationMode);
	Shader->SetDeclaration(ShaderInfos[ptlib::ShaderType_cylinder_particle].SoftModeDeclIndex, InParams.SoftMode);
	Shader->SetDeclaration(ShaderInfos[ptlib::ShaderType_cylinder_particle].ShadowModeDeclIndex, InParams.ShadowMode);
	Shader->SetDeclaration(ShaderInfos[ptlib::ShaderType_cylinder_particle].ClipModeDeclIndex, InParams.ClipMode);
	Shader->SetDeclaration(ShaderInfos[ptlib::ShaderType_cylinder_particle].TemporalAADeclIndex, InParams.TemporalAAMode);

	Shader->BindProgram();

	KizunaVertexFetch.BindVertexFetch();

	if (InParams.Texture)
	{
		InParams.Texture->BindTexture(0);

		LinearSamplers[ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat].BindSampler(0);
	}

	grlib::UniformUtility UniformUtility(Shader->GetActiveProgram(), "Special");

	if (grlib::BufferWriter Writer = UniformUtility.BeginUniformBlock())
	{
		Writer.Vec4(InParams.Bloom, mm::Math::Rcp(DrawWorkInfo->TonemapExposure), 0.0f, 0.0f);
		Writer.Vec4(InParams.Bloom, InParams.Bloom, InParams.Bloom, InParams.Bloom);

		UniformUtility.EndUniformBlock();
	}

	CommonUniformBlock[ViewIndex].BindUniformBlock(1);
	KizunaUniformBlock.BindUniformBlock(2);

	InStream->GetVertexBuffer()->BindVertexBuffer(0, ptlib::KIZUNA_VERTEX_MAX * ptlib::DblNow);

	KizunaIndexBuffer.Draw();
}

void ptlib::RenderManager::DrawCapture()
{
	GRL_DRAW_SCOPE("Capture");

	grlib::State::BarrierColorRead(DrawWorkInfo->ColorTarget);
	grlib::State::BarrierColorRead(DrawWorkInfo->EffectColorTarget);

	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendStateOff();

	grlib::State::SetColorTargetOnly(DrawWorkInfo->EffectCaptureTarget, true);

	grlib::Shader* Shader = ShaderList.GetShader(ptlib::ShaderType_sample2d);

	Shader->SetDeclarationByName("BLEND_TYPE", 1);
	Shader->SetDeclarationByName("TEX_TYPE", 2);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 CommonUniBlkLocation = Program->GetUniformBlockLocation("CommonBuff");
	uint32 Tex0Location = Program->GetTextureLocation("s0");
	uint32 Tex1Location = Program->GetTextureLocation("s1");

	grlib::ImmediateUniformBlock CommonUniformBlock;
	grlib::BufferWriter Writer(CommonUniformBlock.Begin(3 * sizeof(mm::Vec4)));

	Writer.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	Writer.Vec4(1.0f, 1.0f, 1.0f, 1.0f);
	Writer.Vec4(0.0f, 0.0f, 1.0f, 1.0f);

	CommonUniformBlock.End(CommonUniBlkLocation);

	DrawWorkInfo->ColorTarget->BindTexture(Tex0Location);
	LinearSamplers[ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat].BindSampler(Tex0Location);

	DrawWorkInfo->EffectColorTarget->BindTexture(Tex1Location);
	LinearSamplers[ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat].BindSampler(Tex1Location);

	ScreenVertexFetch.BindVertexFetch();
	ScreenVertexBuffer.BindVertexBuffer(0, 0);
	ScreenIndexBuffer.BindIndexBuffer(0);
	ScreenIndexBuffer.Draw();

	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::BarrierColorRead(DrawWorkInfo->EffectCaptureTarget);

	RenderTargetMode = ptlib::RenderTargetMode_None;
}

void ptlib::RenderManager::DrawSeparate()
{
	GRL_DRAW_SCOPE("Separate");

	grlib::State::BarrierColorRead(DrawWorkInfo->EffectColorTarget);
	grlib::State::BarrierColorRead(DrawWorkInfo->EffectBloomTarget);

	grlib::State::SetBlendState(0, grlib::BlendFactor_One, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetBlendState(1, grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add);
	grlib::State::SetBlendState(2, grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add);

	uint8 OutType;
	mm::InlineVector<grlib::ColorTarget*, 3> ColorTargets;

	ColorTargets.Add(DrawWorkInfo->ColorTarget);

	if (DrawWorkInfo->EffectBloomTarget)
	{
		ColorTargets.Add(DrawWorkInfo->BloomTarget);

		if (DrawWorkInfo->ResponsiveAAMaskTarget)
		{
			ColorTargets.Add(DrawWorkInfo->ResponsiveAAMaskTarget);
			OutType = 1;
		}
		else
		{
			OutType = 2;
		}
	}
	else
	{
		if (DrawWorkInfo->ResponsiveAAMaskTarget)
		{
			ColorTargets.Add(DrawWorkInfo->ResponsiveAAMaskTarget);
			OutType = 3;
		}
		else
		{
			OutType = 4;
		}
	}

	grlib::State::SetTargets(ColorTargets.GetData(), ColorTargets.GetSize(), nullptr, true);

	grlib::Shader* Shader = ShaderList.GetShader(ptlib::ShaderType_upscale);

	Shader->SetDeclarationByName("OUTTYPE", OutType);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 PostUniBlkLocation = Program->GetUniformBlockLocation("U_POST");
	uint32 DownColorTexLocation = Program->GetTextureLocation("depCol");
	uint32 DownBloomTexLocation = Program->GetTextureLocation("depBlm");
	uint32 DownDepthTexLocation = Program->GetTextureLocation("dwnDep");
	uint32 DepthTexLocation = Program->GetTextureLocation("orgDep");

	grlib::ImmediateUniformBlock CommonUniformBlock;
	grlib::BufferWriter Writer(CommonUniformBlock.Begin(2 * sizeof(mm::Vec4)));

	float DownWidth = DrawWorkInfo->EffectColorTarget->GetWidth();
	float DownHeight = DrawWorkInfo->EffectColorTarget->GetHeight();

	Writer.Vec4(DownWidth, DownHeight, 1.0f / DownWidth, 1.0f / DownHeight);
	Writer.Vec4(0.0f, 0.0f, 0.0f, 0.0f);

	CommonUniformBlock.End(PostUniBlkLocation);

	DrawWorkInfo->EffectColorTarget->BindTexture(DownColorTexLocation);
	LinearSamplers[ptlib::TextureAddressType_Clamp][ptlib::TextureAddressType_Clamp][ptlib::TextureAddressType_Clamp].BindSampler(DownColorTexLocation);

	DrawWorkInfo->DownLinearDepthTarget->BindTexture(DownDepthTexLocation);
	PointSampler.BindSampler(DownDepthTexLocation);

	DrawWorkInfo->PackedDepthTarget->BindTexture(DepthTexLocation);
	PointSampler.BindSampler(DepthTexLocation);

	if (DrawWorkInfo->EffectBloomTarget)
	{
		DrawWorkInfo->EffectBloomTarget->BindTexture(DownBloomTexLocation);
		LinearSamplers[ptlib::TextureAddressType_Clamp][ptlib::TextureAddressType_Clamp][ptlib::TextureAddressType_Clamp].BindSampler(DownBloomTexLocation);
	}

	ScreenVertexFetch.BindVertexFetch();
	ScreenVertexBuffer.BindVertexBuffer(0, 0);
	ScreenIndexBuffer.Draw();

	grlib::State::BarrierColorRead(ColorTargets.GetData(), ColorTargets.GetSize());
	grlib::State::SetBlendStateOff();
}

void ptlib::RenderManager::DrawScreen(grlib::Texture* InTexture, const mm::Vec2& InPosition, const mm::Vec2& InSize, const mm::Col4& InColor, const mm::Vec2& InUvOffset, const mm::Vec2& InUvScale)
{
	GRL_DRAW_SCOPE("Screen");

	grlib::Shader* Shader = ShaderList.GetShader(ptlib::ShaderType_sample2d);

	Shader->SetDeclarationByName("BLEND_TYPE", 1);
	Shader->SetDeclarationByName("TEX_TYPE", 1);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 TexLocation = Program->GetTextureLocation("s0");

	grlib::ImmediateUniformBlock CommonUniformBlock;
	grlib::BufferWriter Writer(CommonUniformBlock.Begin(3 * sizeof(mm::Vec4)));

	Writer.Float(InSize.X);
	Writer.Float(InSize.Y);
	Writer.Float((InPosition.X * 2.0f) - (1.0f - InSize.X));
	Writer.Float((1.0f - InSize.Y) - (InPosition.Y * 2.0f));
	Writer.Vec4(InColor);
	Writer.Vec2(InUvOffset);
	Writer.Vec2(InUvScale);

	CommonUniformBlock.End(0);

	InTexture->BindTexture(TexLocation);

	LinearSamplers[ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat][ptlib::TextureAddressType_Repeat].BindSampler(TexLocation);

	ScreenVertexFetch.BindVertexFetch();
	ScreenVertexBuffer.BindVertexBuffer(0, 0);
	ScreenIndexBuffer.Draw();
}

void ptlib::RenderManager::UpdateParticlesUniformBlock()
{
	grlib::BufferWriter Writer(ParticlesBuffer.GetBuffer());
	uint32 ParticleIndex = 0;

	for (ptlib::Emitter* Emitter : ptlib::EmitterManager::Get().GetActiveEmitters())
	{
		if (Emitter->IsRenderCheck())
		{
			Emitter->ParticleBufferIndex = ParticleIndex;

			for (ptlib::Particle* Particle : Emitter->Particles)
			{
				Particle->BufferIndex = ParticleIndex;

				Writer.Vec3(Particle->Params.Position);
				Writer.Float(1.0f);

				uint32 Flags = 0;

				if (Particle->NewFrameCount > 0)
				{
					Flags |= 0x1;
				}

				if (Particle->Params.Flags.Test(ptlib::ParticleFlag_FlipX))
				{
					Flags |= 0x8;
				}

				if (Particle->Params.Flags.Test(ptlib::ParticleFlag_FlipY))
				{
					Flags |= 0x4;
				}

				if (Particle->Params.Flags.Test(ptlib::ParticleFlag_FlipZ))
				{
					Flags |= 0x2;
				}

				Writer.UInt32(Flags);
				Writer.UInt32(Particle->AllocIndex);
				Writer.UInt32(ParticleIndex);
				Writer.UInt32(0);

				if (Particle->NewFrameCount > 0)
				{
					Particle->NewFrameCount--;
				}

				ParticleIndex++;
			}

			Emitter->ParticleBufferCount = ParticleIndex - Emitter->ParticleBufferIndex;
		}
	}

	ParticlesBuffer.Flush(0, ParticleIndex * ParticleBufferStride);
}

void ptlib::RenderManager::UpdateEmittersUniformBlock()
{
	grlib::BufferWriter Writer(EmittersBuffer.GetBuffer());
	uint32 EmitterIndex = 0;

	for (ptlib::Emitter* Emitter : ptlib::EmitterManager::Get().GetActiveEmitters())
	{
		if (Emitter->IsRenderCheck())
		{
			Emitter->EmitterBufferIndex = EmitterIndex;

			Writer.SetCursor(EmitterIndex * EmitterBufferStride);

			Writer.Mat44(Emitter->CalcFollowMatrix());

			Writer.Float(Emitter->GetFadeInStart());
			Writer.Float(Emitter->GetFadeInEnd());
			Writer.Float(Emitter->GetFadeOutStart());
			Writer.Float(Emitter->GetFadeOutEnd());

			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_DIR_LIGHT] == 0.0f ? 0.0f : 1.0f);
			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_DIR_LIGHT]);
			Writer.Float(Emitter->BinArg->FogType == ptlib::bin::FogType_Enable ? 1.0f : 0.0f);
			Writer.Float(Emitter->BinArg->DirLightMin / 255.0f);

			float EmitterFade = Emitter->GetEmitterFade();
			float SoftDepthScale = Emitter->Priority == UINT8_MAX ? -3.0f : Emitter->BinArg->Params[EM_PARAM_P_SOFT_DEPTH_SCALE];

			Writer.Float(1.0f / DrawWorkInfo->OutputWidth);
			Writer.Float(1.0f / DrawWorkInfo->OutputHeight);
			Writer.Float(1.0f);
			Writer.Float(1.0f);
			Writer.Vec4(mm::Vec4::Zero);
			Writer.Vec4(mm::Vec4::Zero);
			Writer.Float(Emitter->BinArg->PivotType == ptlib::bin::PivotType_Scale ? 1.0f : 0.0f);
			Writer.Float(SoftDepthScale);
			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_DEPTH_BIAS]);
			Writer.Float(EmitterFade);

			ptlib::Particle* PropertyParticle = nullptr;

			if (mm::OneOf(Emitter->DrawType, ptlib::EmitterDrawType_Strip, ptlib::EmitterDrawType_String, ptlib::EmitterDrawType_WeaponTrail))
			{
				PropertyParticle = Emitter->GetTrailPropertyParticle();
			}

			if (PropertyParticle)
			{
				Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_DEPTH_BIAS]);
				Writer.Float(0.0f);
				Writer.Float(PropertyParticle->Ext->Texture2.UvRotation);
				Writer.Float(PropertyParticle->Ext->Texture3.UvRotation);
				Writer.Float(PropertyParticle->Ext->Texture2.UvOffset.X);
				Writer.Float(PropertyParticle->Ext->Texture2.UvOffset.Y);
				Writer.Float(PropertyParticle->Ext->Texture2.UvScale.X);
				Writer.Float(PropertyParticle->Ext->Texture2.UvScale.Y);
				Writer.Float(PropertyParticle->Ext->Texture3.UvOffset.X);
				Writer.Float(PropertyParticle->Ext->Texture3.UvOffset.Y);
				Writer.Float(PropertyParticle->Ext->Texture3.UvScale.X);
				Writer.Float(PropertyParticle->Ext->Texture3.UvScale.Y);
			}
			else
			{
				Writer.Vec4(mm::Vec4::Zero);
				Writer.Vec4(mm::Vec4::Zero);
				Writer.Vec4(mm::Vec4::Zero);
			}

			float TonemapExposureRcp = 1.0f / DrawWorkInfo->TonemapExposure;

			Writer.Float((Emitter->BinArg->AlphaType != ptlib::bin::AlphaType_None and Emitter->BinArg->Params[EM_PARAM_P_BLOOM_ALPHA_THRESHOLD] >= 0.0f) ? Emitter->BinArg->Params[EM_PARAM_P_BLOOM_ALPHA_THRESHOLD] : 1000.0f);
			Writer.Float(SoftDepthScale);
			Writer.Float(Emitter->BinArg->AlphaType == ptlib::bin::AlphaType_Screen ? 1.0f : 0.0f);
			Writer.Float(EmitterFade);

			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_OPACITY]);
			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_OPACITY]);
			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_OPACITY]);
			Writer.Float(TonemapExposureRcp + (Emitter->BinArg->Params[EM_PARAM_P_BRIGHTNESS] * (1.0f - TonemapExposureRcp)));

			if (mm::OneOf(Emitter->BinArg->AlphaType, ptlib::bin::AlphaType_AddBloom, ptlib::bin::AlphaType_BlendBloom))
			{
				Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_BLOOM]);
			}
			else
			{
				Writer.Float(0.0f);
			}

			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_DIR_LIGHT]);
			Writer.Float(Emitter->BinArg->Params[EM_PARAM_P_SOFT_DEPTH_CLAMP]);
			Writer.Float((Emitter->BinArg->Flags & ptlib::bin::EmitterArgFlag_IgnoreSun) ? 1.0f : 0.0f);

			uint32 Flags = 0;

			if (Emitter->Params.bCoverMap)
			{
				Flags |= 0x1;
			}

			if (Emitter->BinArg->Flags & ptlib::bin::EmitterArgFlag_CloudColor)
			{
				Flags |= 0x2;
			}

			if (Emitter->BinArg->Flags & ptlib::bin::EmitterArgFlag_NoFresnel)
			{
				Flags |= 0x4;
			}

			Writer.UInt32(Flags);

			EmitterIndex++;
		}
	}

	EmittersBuffer.Flush(0, EmitterIndex * EmitterBufferStride);
}

void ptlib::RenderManager::UpdateCommonUniformBlock(bool bInScreen)
{
	grlib::Buffer2* Buffer = bInScreen ? &CommonScreenUniformBlock[ViewIndex] : &CommonUniformBlock[ViewIndex];
	grlib::BufferWriter Writer(Buffer->GetBuffer());

	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();

	mm::Mat44 ScreenProjMatrix = mm::Mat44::Identity;

	ScreenProjMatrix.S.X = 2.0f / ptlib::SCREEN_WIDTH;
	ScreenProjMatrix.U.Y = 2.0f / ptlib::SCREEN_HEIGHT;

	Writer.Mat44(bInScreen ? ScreenProjMatrix : CameraParams.ViewProjMatrix);
	Writer.Mat44(bInScreen ? mm::Mat44::Identity : CameraParams.ViewMatrix);
	Writer.Mat34Transpose(bInScreen ? mm::Mat44::Identity : mm::Mat44(mm::Mat44::GetSide(CameraParams.InvViewMatrix), mm::Mat44::GetUp(CameraParams.InvViewMatrix), mm::Vec3::UnitZ));
	Writer.Mat44(bInScreen ? mm::Mat44::Identity : mm::Mat44::Invert(CameraParams.ProjMatrix));
	Writer.Mat44(bInScreen ? ScreenProjMatrix : CameraParams.ProjMatrix);

	Writer.Vec3(DrawWorkInfo->AmbientColor);
	Writer.Float(0.0f);
	Writer.Vec3(DrawWorkInfo->SunColor);
	Writer.Float(0.0f);
	Writer.Vec4(mm::Vec4::Normalize(mm::Vec4(DrawWorkInfo->SunViewDirection + mm::Vec3(0.0f, -0.35f, 0.0f), 1.0f)));

	Writer.Vec3(DrawWorkInfo->FogUpViewDir);
	Writer.Float(DrawWorkInfo->FogSkyIntensity);
	Writer.Vec3(DrawWorkInfo->FogSunViewDir);
	Writer.Float(0.0f);
	Writer.Vec3(DrawWorkInfo->FogColor);
	Writer.Float(0.0f);
	Writer.Vec3(DrawWorkInfo->FogHorizonColor);
	Writer.Float(DrawWorkInfo->FogHorizonFalloff);
	Writer.Vec3(DrawWorkInfo->FogSunColor);
	Writer.Float(DrawWorkInfo->FogSunFalloff);
	Writer.Float(DrawWorkInfo->FogNear);
	Writer.Float(1.0f / (DrawWorkInfo->FogFar - DrawWorkInfo->FogNear));
	Writer.Float(DrawWorkInfo->FogFalloff);
	Writer.Float(DrawWorkInfo->FogDensity);
	Writer.Vec3(DrawWorkInfo->GodRayColor);
	Writer.Float(DrawWorkInfo->GodRayFalloff);

	mm::Vec3 Irradiance;
	mm::Vec3 AmbientIrradiance;

	for (uint32 i = 0; i < 3; ++i)
	{
		Irradiance[i] = ml::DrSHUtil::CalcIrradiance(DrawWorkInfo->SHMatrices[i], mm::Vec4(0.0f, 1.0f, 0.0f, 1.0f));
		AmbientIrradiance[i] = ml::DrSHUtil::CalcIrradiance(DrawWorkInfo->AmbientSHMatrices[i], mm::Vec4(0.0f, 1.0f, 0.0f, 1.0f));
	}

	Writer.Vec3(Irradiance);
	Writer.Float(1.0f);
	Writer.Vec3(mm::Vec3::Lerp(Irradiance, AmbientIrradiance, DrawWorkInfo->SunShadowStrength));
	Writer.Float(1.0f);

	Writer.Float(1.0f);
	Writer.Float(1.0f);
	Writer.Float(1.0f);
	Writer.Float(bInScreen ? 0.0f : 0.25f);

	Writer.Vec3(DrawWorkInfo->CameraDir);
	Writer.Float(1.0f);

	Writer.Vec3((DrawWorkInfo->CloudPlaneColor1 * DrawWorkInfo->SunColor) / mm::Col3(MM_PI));
	Writer.Float(1.0f);

	Writer.Vec3((DrawWorkInfo->CloudPlaneColor2 * DrawWorkInfo->SunColor) / mm::Col3(MM_PI));
	Writer.Float(1.0f);

	Buffer->Flush();
}

void ptlib::RenderManager::UpdateShadowUniformBlock()
{
	grlib::BufferWriter Writer(ShadowUniformBlock[ViewIndex].GetBuffer());

	const ptlib::CameraParams& CameraParams = ptlib::ParticleManager::Get().GetCameraParams();
	float ShadowMap0HalfPixel = 0.5f / DrawWorkInfo->ShadowMapDepthTarget[0]->GetWidth();
	float ShadowMap1HalfPixel = 0.5f / DrawWorkInfo->ShadowMapDepthTarget[1]->GetWidth();

	Writer.Mat44(CameraParams.ViewMatrix);
	Writer.Mat44(DrawWorkInfo->ShadowMapMatrix[0]);
	Writer.Mat44(DrawWorkInfo->ShadowMapMatrix[1]);
	Writer.Mat44(DrawWorkInfo->ShadowMapMatrix[2]);
	Writer.Mat44(DrawWorkInfo->CoverMapMatrix);

#ifdef SWITCH2_EDITION
	Writer.Vec4(DrawWorkInfo->ShadowMapDepthTarget[2]->GetWidth(), DrawWorkInfo->ShadowMapDepthTarget[2]->GetHeight(), -DrawWorkInfo->ShadowMapDepthBias[2], 0.0f);
#else
	Writer.Vec4(0.0f, 0.0f, -DrawWorkInfo->ShadowMapDepthBias[2], 0.0f);
#endif

	Writer.Vec4(ShadowMap0HalfPixel, ShadowMap0HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[0], 0.0f);
	Writer.Vec4(ShadowMap0HalfPixel, -ShadowMap0HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[0], 0.0f);
	Writer.Vec4(-ShadowMap0HalfPixel, -ShadowMap0HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[0], 0.0f);
	Writer.Vec4(-ShadowMap0HalfPixel, ShadowMap0HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[0], 0.0f);

#ifdef SWITCH2_EDITION
	Writer.Vec4(DrawWorkInfo->ShadowMapDepthTarget[1]->GetWidth(), DrawWorkInfo->ShadowMapDepthTarget[1]->GetHeight(), -DrawWorkInfo->ShadowMapDepthBias[1], 0.0f);
#else
	Writer.Vec4(ShadowMap1HalfPixel, ShadowMap1HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[1], 0.0f);
#endif

	Writer.Vec4(ShadowMap1HalfPixel, -ShadowMap1HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[1], 0.0f);
	Writer.Vec4(-ShadowMap1HalfPixel, -ShadowMap1HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[1], 0.0f);
	Writer.Vec4(-ShadowMap1HalfPixel, ShadowMap1HalfPixel, -DrawWorkInfo->ShadowMapDepthBias[1], 0.0f);
	Writer.Vec4(0.0f, 0.0f, DrawWorkInfo->CoverMapDepthBias, 0.0f);
	Writer.UInt32(ptlib::PARTICLE_MAX);

	ShadowUniformBlock[ViewIndex].Flush();
}

void ptlib::RenderManager::UpdateParticleDataNormal(void* InBufferPtr, ptlib::Particle* InParticle, uint8 InVariationMode)
{
	grlib::BufferWriter Writer(InBufferPtr);

	Writer.Vec3(InParticle->Params.Position);
	Writer.UInt32(InParticle->BufferIndex);
	Writer.Vec3(InParticle->Params.Rotation + mm::Vec3(0.0f, 0.0f, InParticle->RollOffset));
	Writer.Float(InParticle->Params.RotationType);
	Writer.Vec4(InParticle->Params.Quat);
	Writer.Vec3(InParticle->Params.Pivot);
	Writer.Float(InParticle->Ext->Texture2.UvRotation);
	Writer.Vec3(InParticle->Params.Size);
	Writer.Float(InParticle->Ext->Texture3.UvRotation);
	Writer.Float(InParticle->Ext->Texture2.UvOffset.X);
	Writer.Float(InParticle->Ext->Texture2.UvOffset.Y);
	Writer.Float(InParticle->Ext->Texture2.UvScale.X);
	Writer.Float(InParticle->Ext->Texture2.UvScale.Y);
	Writer.Float(InParticle->Ext->Texture3.UvOffset.X);
	Writer.Float(InParticle->Ext->Texture3.UvOffset.Y);
	Writer.Float(InParticle->Ext->Texture3.UvScale.X);
	Writer.Float(InParticle->Ext->Texture3.UvScale.Y);
	Writer.UInt32(InParticle->Ext->Color1RGBA);
	Writer.UInt32(InParticle->Ext->Color2RGBA);

	switch (InVariationMode)
	{
		case 1:
		case 9:
		case 11:
		case 12:
			Writer.Float(0.0f);
			Writer.Float(0.0f);
			break;
		case 4:
		case 5:
		case 7:
			Writer.Float(InParticle->Ext->Texture3.UserParams.X);
			Writer.Float(InParticle->Ext->FlowMapValue);
			break;
		case 6:
		case 8:
			Writer.Float(InParticle->Ext->Texture3.UserParams.X);
			Writer.Float(1.0f);
			break;
		case 10:
		case 15:
			Writer.Float(0.0f);
			Writer.Float(0.0f);
			Writer.Float(InParticle->Ext->Texture1.UvOffset.X);
			Writer.Float(InParticle->Ext->Texture1.UvOffset.Y);
			Writer.Float(InParticle->Ext->Texture1.UvOffset.Z);
			Writer.Float(InParticle->Ext->Texture1.UvRotation);
			Writer.Float(InParticle->Ext->Texture1.UvScale.X);
			Writer.Float(InParticle->Ext->Texture1.UvScale.Y);
			Writer.Float(InParticle->Ext->Texture3.UserParams.X);
			Writer.Float(1.0f);
			break;
		case 14:
			Writer.Float(InParticle->Ext->Texture3.UserParams.X);
			Writer.Float(0.0f);
			Writer.Float(InParticle->Ext->Texture2.UserParams.X);
			Writer.Float(InParticle->Ext->Texture2.UserParams.Y);
			Writer.Float(0.0f);
			Writer.Float(0.0f);
			break;
		default:
			Writer.Float(InParticle->Ext->Texture3.UserParams.X);
			Writer.Float(0.0f);
			break;
	}
}

void ptlib::RenderManager::UpdateParticleDataStrip(void* InBufferPtr, ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle, uint8 InVariationMode, uint8 InAxis, uint32 InTrailIndex, const mm::Vec3& InStartPos, const mm::Vec3& InEndPos)
{
	grlib::BufferWriter Writer(InBufferPtr);

	Writer.Vec3(InParticle->Params.Position);
	Writer.UInt32(InParticle->BufferIndex);

	if (InParticle->Params.RotationType < -2.5f)
	{
		Writer.Vec3(InStartPos);
		Writer.Float(InParticle->Params.RotationType);
		Writer.Vec3(InEndPos);
		Writer.Float(0.0f);
	}
	else
	{
		Writer.Vec3(InParticle->Params.Rotation);
		Writer.Float(InParticle->Params.RotationType);
		Writer.Vec4(InParticle->Params.Quat);
	}

	Writer.Vec3(InParticle->Params.Pivot);

	if (InAxis)
	{
		Writer.Float(InPropertyParticle->Params.Size.Z);
	}
	else
	{
		Writer.Float(InPropertyParticle->Params.Size.Y);
	}

	Writer.Vec3(InParticle->Params.Size);
	Writer.Float(InTrailIndex * InPropertyParticle->Params.BaseSize);
	Writer.UInt32(InParticle->Ext->Color1RGBA);
	Writer.UInt32(InParticle->Ext->Color2RGBA);
	Writer.Float(InParticle->Ext->Texture3.UserParams.X / ptlib::SCREEN_WIDTH);
	Writer.Float(-InParticle->Ext->Texture3.UserParams.X / ptlib::SCREEN_HEIGHT);
}

void ptlib::RenderManager::UpdateParticleDataString(void* InBufferPtr, ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle, uint8 InVariationMode, uint8 InAxis, uint32 InTrailIndex)
{
	grlib::BufferWriter Writer(InBufferPtr);

	Writer.Vec3(InParticle->Params.Position);
	Writer.UInt32(InParticle->BufferIndex);
	Writer.Vec3(InParticle->Params.Rotation);
	Writer.Float(InParticle->Params.RotationType);
	Writer.Vec4(InParticle->Params.Quat);
	Writer.Vec3(InParticle->Params.Pivot);

	if (InAxis)
	{
		Writer.Float(InPropertyParticle->Params.Size.Z);
	}
	else
	{
		Writer.Float(InPropertyParticle->Params.Size.Y);
	}

	Writer.Vec3(InParticle->Params.Size);
	Writer.Float(InTrailIndex * InPropertyParticle->Params.BaseSize);
	Writer.UInt32(InParticle->Ext->Color1RGBA);
	Writer.UInt32(InParticle->Ext->Color2RGBA);
	Writer.Float(InParticle->Ext->Texture3.UserParams.X / ptlib::SCREEN_WIDTH);
	Writer.Float(-InParticle->Ext->Texture3.UserParams.X / ptlib::SCREEN_HEIGHT);
}

void ptlib::RenderManager::UpdateParticleDataWeaponTrail(void* InBufferPtr, ptlib::Particle* InParticle, ptlib::Particle* InPropertyParticle, uint8 InVariationMode, uint8 InAxis, const mm::Vec3& InPos)
{
	grlib::BufferWriter Writer(InBufferPtr);

	Writer.Vec3(InPos);
	Writer.UInt32(InParticle->BufferIndex);
	Writer.Vec3(InParticle->Params.Rotation);
	Writer.Float(InParticle->Params.RotationType);
	Writer.Vec4(InParticle->Params.Quat);
	Writer.Vec3(InParticle->Params.Pivot);

	if (InAxis)
	{
		Writer.Float(1.0f - InPropertyParticle->Params.Size.Z);
	}
	else
	{
		Writer.Float(1.0f - InPropertyParticle->Params.Size.Y);
	}

	Writer.Vec3(InParticle->Params.Size);
	Writer.Float(0.0f);
	Writer.UInt32(InParticle->Ext->Color1RGBA);
	Writer.UInt32(InParticle->Ext->Color2RGBA);

	switch (InVariationMode)
	{
		case 1:
		case 3:
		case 4:
		case 6:
			Writer.Float(InParticle->Ext->Texture3.UserParams.X / ptlib::SCREEN_WIDTH);
			Writer.Float(-InParticle->Ext->Texture3.UserParams.X / ptlib::SCREEN_HEIGHT);
			break;
		case 2:
		case 5:
			Writer.Float(InParticle->Ext->Texture3.UserParams.X);
			Writer.Float(InParticle->Ext->FlowMapValue);
			break;
	}
}

void ptlib::RenderManager::SetAlphaType(ptlib::bin::AlphaType InAlphaType)
{
	switch (InAlphaType)
	{
		case ptlib::bin::AlphaType_None:
			grlib::State::SetBlendStateOff();
			break;
		case ptlib::bin::AlphaType_Add:
		case ptlib::bin::AlphaType_AddBloom:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add, grlib::BlendFactor_Zero, grlib::BlendFactor_One, grlib::BlendOp_Add);
			break;
		case ptlib::bin::AlphaType_Blend:
		case ptlib::bin::AlphaType_BlendBloom:
		case ptlib::bin::AlphaType_Blend2:
		case ptlib::bin::AlphaType_Blend3:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add, grlib::BlendFactor_Zero, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
			break;
		case ptlib::bin::AlphaType_Subtract:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_ReverseSub, grlib::BlendFactor_Zero, grlib::BlendFactor_One, grlib::BlendOp_ReverseSub);
			break;
		case ptlib::bin::AlphaType_AddAlpha:
		case ptlib::bin::AlphaType_AddAlpha2:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add, grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);
			break;
		case ptlib::bin::AlphaType_ModulateAdd:
		case ptlib::bin::AlphaType_ModulateAdd2:
			grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_Add, grlib::BlendFactor_Zero, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_Add);
			break;
		case ptlib::bin::AlphaType_ModulateSubtract:
			grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_ReverseSub, grlib::BlendFactor_Zero, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_ReverseSub);
			break;
		case ptlib::bin::AlphaType_Screen:
			grlib::State::SetBlendState(grlib::BlendFactor_OneMinusDstColor, grlib::BlendFactor_One, grlib::BlendOp_Add, grlib::BlendFactor_OneMinusDstColor, grlib::BlendFactor_One, grlib::BlendOp_Add);
			break;
		default:
			MM_UNREACHABLE();
	}
}

void ptlib::RenderManager::SetRenderTargetMode(ptlib::RenderTargetMode InMode)
{
	if (RenderTargetMode == InMode)
	{
		return;
	}

	mm::InlineVector<grlib::ColorTarget*, 4> ColorTargets;
	grlib::DepthStencilTarget* DepthStencilTarget = nullptr;

	switch (InMode)
	{
		case ptlib::RenderTargetMode_SeparateColor:
			ColorTargets.Add(DrawWorkInfo->EffectColorTarget);
			DepthStencilTarget = DrawWorkInfo->DownDepthTarget;
			break;
		case ptlib::RenderTargetMode_SeparateColorBloom:
			ColorTargets.Add(DrawWorkInfo->EffectColorTarget);
			ColorTargets.Add(DrawWorkInfo->EffectBloomTarget);
			DepthStencilTarget = DrawWorkInfo->DownDepthTarget;
			break;
		case ptlib::RenderTargetMode_Color:
			ColorTargets.Add(DrawWorkInfo->ColorTarget);
			DepthStencilTarget = DrawWorkInfo->DepthStencilTarget;
			break;
		case ptlib::RenderTargetMode_ColorAA:
			ColorTargets.Add(DrawWorkInfo->ColorTarget);
			ColorTargets.Add(DrawWorkInfo->ResponsiveAAMaskTarget);
			DepthStencilTarget = DrawWorkInfo->DepthStencilTarget;
			break;
		case ptlib::RenderTargetMode_ColorAABloom:
			ColorTargets.Add(DrawWorkInfo->ColorTarget);
			ColorTargets.Add(DrawWorkInfo->ResponsiveAAMaskTarget);
			ColorTargets.Add(DrawWorkInfo->BloomTarget);
			DepthStencilTarget = DrawWorkInfo->DepthStencilTarget;
			break;
		case ptlib::RenderTargetMode_ColorBloom:
			ColorTargets.Add(DrawWorkInfo->ColorTarget);
			ColorTargets.Add(DrawWorkInfo->BloomTarget);
			DepthStencilTarget = DrawWorkInfo->DepthStencilTarget;
			break;
		case ptlib::RenderTargetMode_Blur:
			ColorTargets.Add(DrawWorkInfo->MotionBlurTarget);
			break;
	}

	grlib::State::SetTargets(ColorTargets.GetData(), ColorTargets.GetSize(), DepthStencilTarget, true);

	RenderTargetMode = InMode;
}

ptlib::MaterialTexture* ptlib::RenderManager::CreateTexture(uint32 InKey, const void* InData, uint32 InSize, ptlib::bin::TextureSwizzle InSwizzle, bool bInGlobal, ptlib::bin::FxHeader* InBinHeader, ptlib::bin::FxHeader* InBinPackHeader)
{
	return ptlib::MaterialManager::Get().GetOrCreateTexture(InKey, InData, InSize, bInGlobal, InBinHeader, InBinPackHeader, InSwizzle);
}

void ptlib::RenderManager::FreeTexture(uint32 InKey, ptlib::bin::FxHeader* InBinPackHeader)
{
	return ptlib::MaterialManager::Get().FreeTexture(InKey, InBinPackHeader);
}

grlib::InstanceBuffer2* ptlib::RenderManager::GetParticlesInstanceBuffer()
{
	return &ParticlesInstanceBuffer;
}

grlib::VertexFetch* ptlib::RenderManager::GetParticlesVertexFetch(uint32 InIndex, bool bInInstanced)
{
	return bInInstanced ? &InstancedParticleVertexFetch[InIndex] : &ParticleVertexFetch[InIndex];
}

bool ptlib::RenderManager::GetWeaponTrailFramePos(ptlib::Emitter* InEmitter, mm::Vec3& OutPos0, mm::Vec3& OutPos1, int32 InFrameIndex)
{
	const void* BinData = InEmitter->Caster->Callback->ICasterCallback_GetSwtData();

	if (not BinData)
	{
		return false;
	}

	ptlib::SwtPackData SwtPackData(BinData);
	uint32 StateIndex;

	if (not SwtPackData.FindState(StateIndex, InEmitter->Caster->Callback->ICasterCallback_GetMotionState()))
	{
		return false;
	}

	if (not SwtPackData.FindKeyFrame(StateIndex, InFrameIndex, InEmitter->Params.WeaponTrailIndex))
	{
		return false;
	}

	return SwtPackData.GetKeyFrameData(OutPos0, OutPos1, StateIndex, InFrameIndex, InEmitter->Params.WeaponTrailIndex);
}
