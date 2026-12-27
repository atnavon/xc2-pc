#include "RenderManager.h"

#include "GeometryData.h"
#include "GeometryManager.h"
#include "Manager.h"
#include "Obj.h"
#include "ObjTopMask.h"
#include "SecondTextureParams.h"
#include "TextureManager.h"

#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"
#include "grlib/Display.h"
#include "grlib/InstanceBuffer1.h"
#include "grlib/State.h"

#include "ml/DeviceFile.h"
#include "ml/DrDrawWorkInfo.h"

static constexpr grlib::VertexFetchInput Pos2ColorVertexFetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RG32F },
	{ 0, 1, 8, grlib::Format_RGBA8 },
};

static constexpr grlib::VertexFetchInput Pos2ColorTexCoordVertexFetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RG32F },
	{ 0, 1, 8, grlib::Format_RGBA8 },
	{ 0, 2, 12, grlib::Format_RG32F },
};

static constexpr grlib::VertexFetchInput FontVertexFetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RG32F },
	{ 0, 1, 8, grlib::Format_RG32F },
	{ 1, 2, 0, grlib::Format_RGBA32F },
	{ 1, 3, 16, grlib::Format_RGBA32F },
	{ 1, 4, 32, grlib::Format_RGBA8 },
};

static constexpr grlib::VertexFetchInput Pos3ColorTexCoordVertexFetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RGB32F },
	{ 0, 1, 12, grlib::Format_RGBA8 },
	{ 0, 2, 16, grlib::Format_RG32F },
};

static constexpr grlib::VertexFetchInput Pos2TexCoordVertexFetchInputs[] =
{
	{ 0, 0, 0, grlib::Format_RG32F },
	{ 0, 1, 8, grlib::Format_RG32F },
};

static constexpr float PosColorVertexData[] =
{
	0.0f, 1.0f, mm::BitCast<float>(0xFFFFFFFF),
	1.0f, 1.0f, mm::BitCast<float>(0xFFFFFFFF),
	1.0f, 0.0f, mm::BitCast<float>(0xFFFFFFFF),
	0.0f, 0.0f, mm::BitCast<float>(0xFFFFFFFF),
};

static constexpr float PosColorTexCoordVertexData[] =
{
	0.0f, 1.0f, mm::BitCast<float>(0xFFFFFFFF), 0.0f, 1.0f,
	1.0f, 1.0f, mm::BitCast<float>(0xFFFFFFFF), 1.0f, 1.0f,
	1.0f, 0.0f, mm::BitCast<float>(0xFFFFFFFF), 1.0f, 0.0f,
	0.0f, 0.0f, mm::BitCast<float>(0xFFFFFFFF), 0.0f, 0.0f,
};

static constexpr float PosTexCoordVertexData[] =
{
	0.0f, 1.0f, 0.0f, 1.0f,
	1.0f, 1.0f, 1.0f, 1.0f,
	1.0f, 0.0f, 1.0f, 0.0f,
	0.0f, 0.0f, 0.0f, 0.0f,
};

static constexpr float PosNDCTexCoordVertexData[] =
{
	-1.0f, -1.0f,  0.0f, 1.0f,
	 1.0f, -1.0f,  1.0f, 1.0f,
	 1.0f,  1.0f,  1.0f, 0.0f,
	-1.0f,  1.0f,  0.0f, 0.0f,
};

static constexpr uint8 QuadIndexData[] =
{
	1, 2, 0, 3,
};

static constexpr uint8 LineQuadIndexData[] =
{
	0, 1, 2, 3, 0,
};

static mm::MemberFunction<void (layer::RenderManager::*)(uint32)> SetupFunctionTable[] =
{
	&layer::RenderManager::SetupShader_Color,
	&layer::RenderManager::SetupShader_Tex,
	&layer::RenderManager::SetupShader_Font,
	&layer::RenderManager::SetupShader_Win,
	&layer::RenderManager::SetupShader_Icon,
	&layer::RenderManager::SetupShader_Number,
	&layer::RenderManager::SetupShader_Poly,
	&layer::RenderManager::SetupShader_GaussianBlur,
	&layer::RenderManager::SetupShader_FlowMap,
	&layer::RenderManager::SetupShader_MemWrite,
	&layer::RenderManager::SetupShader_Gamma,
	&layer::RenderManager::SetupShader_Debug,
	&layer::RenderManager::SetupShader_Test,
	&layer::RenderManager::SetupShader_Tex,
};

static mm::MemberFunction<void (layer::RenderManager::*)(uint32)> BindFunctionTable[] =
{
	&layer::RenderManager::BindShader_Color,
	&layer::RenderManager::BindShader_Tex,
	&layer::RenderManager::BindShader_Font,
	&layer::RenderManager::BindShader_Win,
	&layer::RenderManager::BindShader_Icon,
	&layer::RenderManager::BindShader_Number,
	&layer::RenderManager::BindShader_Poly,
	&layer::RenderManager::BindShader_GaussianBlur,
	&layer::RenderManager::BindShader_FlowMap,
	&layer::RenderManager::BindShader_MemWrite,
	&layer::RenderManager::BindShader_Gamma,
	&layer::RenderManager::BindShader_Debug,
	&layer::RenderManager::BindShader_Test,
	&layer::RenderManager::BindShader_Tex,
};

layer::RenderManager::RenderManager(layer::Manager* InManager)
{
	Manager = InManager;

	GeometryManager = mm::New<layer::GeometryManager>(MM_TAG_ALLOC(Mem_Work), InManager);
	TextureManager = mm::New<layer::TextureManager>(MM_TAG_ALLOC(Mem_Work), InManager);
}

layer::RenderManager::~RenderManager()
{
	mm::Delete(Mem_Work, GeometryManager);
	mm::Delete(Mem_Work, TextureManager);
	mm::Free(Mem_Data, BinShaderData);
	mm::Free(Mem_Data, BinLutTextureData);
	mm::DeleteN(Mem_Graphics, Declarations, ShaderList.GetShaderCount());

	if (ShaderFileHandle)
	{
		ml::DeviceFile::CancelAsync(ShaderFileHandle);

		ShaderFileHandle = nullptr;
	}

	if (LutTextureFileHandle)
	{
		ml::DeviceFile::CancelAsync(LutTextureFileHandle);

		LutTextureFileHandle = nullptr;
	}
}

void layer::RenderManager::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result != ml::DeviceFileResult_ReadSuccess)
	{
		return;
	}

	if (InInfo.FileHandle == ShaderFileHandle)
	{
		BinShaderData = InInfo.Buffer;
		ShaderFileHandle->ReadBuffer = nullptr;
		ShaderFileHandle = nullptr;
	}
	else if (InInfo.FileHandle == LutTextureFileHandle)
	{
		BinLutTextureData = InInfo.Buffer;
		LutTextureSize = InInfo.Size;
		LutTextureFileHandle->ReadBuffer = nullptr;
		LutTextureFileHandle = nullptr;
	}
}

void layer::RenderManager::InitializeBegin()
{
	ml::DeviceFileReadParams ReadParams;

	ReadParams.MemHandle = Mem_Data;

	ShaderFileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/shd_layout.wishp", ReadParams, this);
	LutTextureFileHandle = ml::DeviceFile::ReadAsync("/monolib/shader/layer_lut.witx", ReadParams, this);
}

bool layer::RenderManager::InitializeEnd()
{
	if (not BinShaderData or not BinLutTextureData)
	{
		return false;
	}

	ShaderList.Initialize(BinShaderData, 1002, true);

	uint32 ShaderCount = ShaderList.GetShaderCount();

	Declarations = mm::NewN<layer::ShaderDeclarations>(MM_TAG_ALLOC(Mem_Graphics), ShaderCount);

	mm::Mem::Set(Declarations, -1, ShaderCount * sizeof(layer::ShaderDeclarations));

	for (uint32 i = 0; i < ShaderCount; ++i)
	{
		SetupFunctionTable[i](this, i);
	}

	VertexFetches[layer::VertexFetchType_Pos2_Color].Initialize(Pos2ColorVertexFetchInputs, mm::CountOf(Pos2ColorVertexFetchInputs));
	VertexFetches[layer::VertexFetchType_Pos2_Color_TexCoord].Initialize(Pos2ColorTexCoordVertexFetchInputs, mm::CountOf(Pos2ColorTexCoordVertexFetchInputs));
	VertexFetches[layer::VertexFetchType_Font].Initialize(FontVertexFetchInputs, mm::CountOf(FontVertexFetchInputs));
	VertexFetches[layer::VertexFetchType_Pos3_Color_TexCoord].Initialize(Pos3ColorTexCoordVertexFetchInputs, mm::CountOf(Pos3ColorTexCoordVertexFetchInputs));
	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].Initialize(Pos2TexCoordVertexFetchInputs, mm::CountOf(Pos2TexCoordVertexFetchInputs));

	Samplers[layer::SamplerType_PointRepeat].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[layer::SamplerType_LinearRepeat].Initialize(grlib::TextureAddress_Repeat, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[layer::SamplerType_PointClamp].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point, grlib::TextureMagFilter_Point);
	Samplers[layer::SamplerType_LinearClamp].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[layer::SamplerType_PointClampMipmap].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Point_MipPoint, grlib::TextureMagFilter_Point);
	Samplers[layer::SamplerType_LinearClampMipmap].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear_MipLinear, grlib::TextureMagFilter_Linear);
	Samplers[layer::SamplerType_LinearBorder].InitializeBorder(grlib::BorderColor_Transparent, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear);
	Samplers[layer::SamplerType_LinearRepeatUClampV].Initialize(grlib::TextureAddress_Repeat, grlib::TextureAddress_ClampToEdge, grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear, 1, 0.0f);
	Samplers[layer::SamplerType_LinearClampURepeatV].Initialize(grlib::TextureAddress_ClampToEdge, grlib::TextureAddress_Repeat, grlib::TextureAddress_ClampToEdge, grlib::TextureMinFilter_Linear, grlib::TextureMagFilter_Linear, 1, 0.0f);

	VertexBuffers[layer::VertexType_Pos_Color].Initialize(PosColorVertexData, 4, 3 * sizeof(float));
	VertexBuffers[layer::VertexType_Pos_Color].SetDebugName("Layer quad pos col");
	VertexBuffers[layer::VertexType_Pos_Color_TexCoord].Initialize(PosColorTexCoordVertexData, 4, 5 * sizeof(float));
	VertexBuffers[layer::VertexType_Pos_Color_TexCoord].SetDebugName("Layer quad pos col uv");
	VertexBuffers[layer::VertexType_Pos_TexCoord].Initialize(PosTexCoordVertexData, 4, 4 * sizeof(float));
	VertexBuffers[layer::VertexType_Pos_TexCoord].SetDebugName("Layer quad pos uv");
	VertexBuffers[layer::VertexType_PosNDC_TexCoord].Initialize(PosNDCTexCoordVertexData, 4, 4 * sizeof(float));
	VertexBuffers[layer::VertexType_PosNDC_TexCoord].SetDebugName("Layer quad pos ndc");

	IndexBuffers[layer::IndexType_Quad].Initialize(QuadIndexData, 4, grlib::PrimitiveType_TriangleStrip, grlib::IndexType_Int8);
	IndexBuffers[layer::IndexType_Quad].SetDebugName("Layer quad");
	IndexBuffers[layer::IndexType_LineQuad].Initialize(LineQuadIndexData, 5, grlib::PrimitiveType_LineStrip, grlib::IndexType_Int8);
	IndexBuffers[layer::IndexType_LineQuad].SetDebugName("Layer line quad");

	LutTexture.Initialize(BinLutTextureData, LutTextureSize, grlib::TextureUsageFlag_Texture);

	return true;
}

void layer::RenderManager::RenderBegin(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	ShaderType = layer::ShaderType_COUNT;
	PendingShaderType = layer::ShaderType_Color;
	PendingGaugeType = 1;
	PendingWorldType = 1;
	PendingIconType = 1;
	PendingParamType = 1;
	PendingMaskType = 1;
	PendingSecondTextureType = 1;
	GaugeType = 0;
	WorldType = 0;
	IconType = 0;
	ParamType = 0;
	MaskType = 0;
	SecondTextureType = 0;

	bDepthTest = false;
	bCustomViewport = true;
	bRenderToTexture = false;
	ViewRenderTarget = nullptr;
	MaskObj = nullptr;
	SecondTexture = nullptr;

	RenderScreenSize = mm::Vec2(InDrawWorkInfo->OutputWidth, InDrawWorkInfo->OutputHeight);

	PixelSize = 1.0f / RenderScreenSize.X;

	float InvAspect = RenderScreenSize.X / RenderScreenSize.Y;

	RenderScale = mm::Math::Min(RenderScreenSize.X / InternalScreenSize.X, RenderScreenSize.Y / InternalScreenSize.Y);
	ScreenSpaceScale.X = 2.0f * (RenderScreenSize.X / InternalScreenSize.X);
	ScreenSpaceScale.Y = -2.0f * (RenderScreenSize.Y / InternalScreenSize.Y) * InvAspect;

	ViewMatrix = InDrawWorkInfo->ViewMatrix;
	ProjMatrix = InDrawWorkInfo->ProjMatrixNoJitter;
	ViewProjMatrix = mm::Mat44::Mul(ViewMatrix, ProjMatrix);

	BlendType = layer::BlendType_Def;

	MaskUniformBlock = nullptr;
	WorldSpaceUniformBlock = nullptr;
	SecondTextureUniformBlock = nullptr;

	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add, grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetColorWrite(true);

	ClearViewport();
}

void layer::RenderManager::RenderEnd(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	grlib::State::SetMainColorTarget();

	ClearViewport();
}

void layer::RenderManager::SetRenderGroups(const layer::RenderGroups& InGroups)
{
	RenderGroups = InGroups;
}

void layer::RenderManager::SetShaderType(layer::ShaderType InType)
{
	PendingShaderType = InType;
}

void layer::RenderManager::SetBlendType(layer::BlendType InType)
{
	if (BlendType == InType)
	{
		return;
	}

	switch (InType)
	{
		case layer::BlendType_Def:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add, grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
			break;
		case layer::BlendType_DefSwf:
			grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
			break;
		case layer::BlendType_None:
			grlib::State::SetBlendStateOff();
			break;
		case layer::BlendType_Add:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Add, grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);
			break;
		case layer::BlendType_AddSwf:
			grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);
			break;
		case layer::BlendType_Sub:
			grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_One, grlib::BlendOp_Sub, grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Sub);
			break;
		case layer::BlendType_SubSwf:
			grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Sub);
			break;
		case layer::BlendType_Mul:
			grlib::State::SetBlendState(grlib::BlendFactor_Zero, grlib::BlendFactor_SrcColor, grlib::BlendOp_Add, grlib::BlendFactor_Zero, grlib::BlendFactor_SrcAlpha, grlib::BlendOp_Add);
			break;
	}

	BlendType = InType;
}

void layer::RenderManager::SetGaugeEnabled(bool bInEnable)
{
	PendingGaugeType = bInEnable ? 2 : 1;
}

void layer::RenderManager::SetSpaceScreen2D()
{
	if (bDepthTest)
	{
		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilStateOff();

		bDepthTest = false;
	}

	WorldSpaceUniformBlock = nullptr;
	PendingWorldType = 1;
}

void layer::RenderManager::SetSpaceScreen3D()
{
	if (not bDepthTest)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetStencilStateOff();

		bDepthTest = true;
	}

	WorldSpaceUniformBlock = nullptr;
	PendingWorldType = 1;
}

void layer::RenderManager::SetSpaceWorld3D(grlib::Buffer2* InUniformBlock)
{
	if (not bDepthTest)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
		grlib::State::SetStencilStateOff();

		bDepthTest = true;
	}

	WorldSpaceUniformBlock = InUniformBlock;
	PendingWorldType = 2;
}

void layer::RenderManager::SetIconType(uint8 InType)
{
	PendingIconType = InType;
}

void layer::RenderManager::SetParamType(uint8 InType)
{
	PendingParamType = InType;
}

void layer::RenderManager::SetMaskObj(layer::ObjTopMask* InObj)
{
	MaskObj = InObj;
	MaskUniformBlock = nullptr;
	PendingMaskType = 2;

	SetViewport(InObj->GetViewportRect());
}

void layer::RenderManager::SetMaskView(layer::View* InView)
{
	MaskObj = nullptr;
	MaskUniformBlock = InView->UniformBlock;
	PendingMaskType = 3;

	if (InView->RenderTarget)
	{
		if (ViewRenderTarget != InView->RenderTarget)
		{
			if (not InView->Flags.Test(layer::ViewportFlag_Clear))
			{
				InView->RenderTarget->ClearColor(InView->ClearColor.V);
				InView->Flags.Set(layer::ViewportFlag_Clear);
			}

			grlib::State::SetColorTargetOnly(InView->RenderTarget, true);

			bRenderToTexture = true;
			bCustomViewport = true;
			ViewRenderTarget = InView->RenderTarget;
			ViewportRect.Pos = mm::Vec2i16::Zero;
			ViewportRect.Width = InView->RenderTarget->GetWidth() / RenderScale;
			ViewportRect.Height = InView->RenderTarget->GetHeight() / RenderScale;
		}
	}
	else
	{
		if (ViewRenderTarget)
		{
			grlib::State::SetMainColorTarget();

			ViewRenderTarget = nullptr;
		}

		SetViewport(InView->ViewportRect);
	}
}

void layer::RenderManager::SetMaskOff()
{
	MaskObj = nullptr;
	MaskUniformBlock = nullptr;
	PendingMaskType = 1;

	ClearViewport();
}

void layer::RenderManager::SetSecondTexture(layer::SecondTextureParams* InParams)
{
	if (InParams and InParams->BlendFactor > 0.0f)
	{
		SecondTexture = InParams->GetTexture();
		SecondTextureUniformBlock = &InParams->UniformBlock;
		PendingSecondTextureType = 2;
	}
	else
	{
		SecondTexture = nullptr;
		SecondTextureUniformBlock = nullptr;
		PendingSecondTextureType = 1;
	}
}

void layer::RenderManager::SetViewport(const mm::Recti16& InRect)
{
	if (bRenderToTexture or ViewportRect != InRect)
	{
		ViewportRect = InRect;
		bCustomViewport = true;
		bRenderToTexture = false;

		grlib::Viewport Viewport;

		Viewport.X = ViewportRect.X * RenderScale;
		Viewport.Y = ViewportRect.Y * RenderScale;
		Viewport.Width = ViewportRect.Width * RenderScale;
		Viewport.Height = ViewportRect.Height * RenderScale;

		grlib::State::SetViewport(Viewport);
	}
}

void layer::RenderManager::SetGamma(float InGamma)
{
	Gamma = InGamma;
}

void layer::RenderManager::ClearViewport()
{
	if (ViewRenderTarget)
	{
		grlib::State::SetMainColorTarget();

		ViewRenderTarget = nullptr;
	}

	if (bCustomViewport)
	{
		ViewportRect.X = 0.0f;
		ViewportRect.Y = 0.0f;
		ViewportRect.Width = InternalScreenSize.X;
		ViewportRect.Height = InternalScreenSize.Y;
		bCustomViewport = false;
		bRenderToTexture = false;

		grlib::Viewport Viewpoer;

		Viewpoer.X = 0;
		Viewpoer.Y = 0;
		Viewpoer.Width = RenderScreenSize.X;
		Viewpoer.Height = RenderScreenSize.Y;

		grlib::State::SetViewport(Viewpoer);
	}
}

grlib::Shader* layer::RenderManager::BindShader()
{
	BindFunctionTable[PendingShaderType](this, PendingShaderType);

	return ShaderList.GetShader(ShaderType);
}

void layer::RenderManager::BindShader(grlib::Buffer2* InParamsUniformBlock)
{
	BindFunctionTable[PendingShaderType](this, PendingShaderType);

	InParamsUniformBlock->BindUniformBlock(0);

	if (MaskObj)
	{
		MaskObj->GetUniformBlock()->BindUniformBlock(2);
		MaskObj->GetTexture()->BindTexture(3);
		Samplers[layer::SamplerType_LinearBorder].BindSampler(3);
	}
	else if (MaskUniformBlock)
	{
		MaskUniformBlock->BindUniformBlock(2);
	}

	if (SecondTexture)
	{
		SecondTextureUniformBlock->BindUniformBlock(3);
		SecondTexture->BindTexture(2);
		Samplers[layer::SamplerType_LinearClamp].BindSampler(2);
	}
}

void layer::RenderManager::BindVertexBuffer(layer::VertexType InVertexType)
{
	VertexBuffers[InVertexType].BindVertexBuffer(0, 0);
}

void layer::RenderManager::BindVertexBuffer(layer::GeometryData* InGeometryData, uint32 InIndex)
{
	InGeometryData->BindVertexBuffer(InIndex);
}

void layer::RenderManager::BindInstanceBuffer(grlib::InstanceBuffer1* InBuffer, uint32 InOffset, uint32 InSize)
{
	InBuffer->BindVertexBuffer(1, InOffset, InSize);
}

void layer::RenderManager::BindTexture(uint32 InLocation, grlib::Texture* InTexture, layer::SamplerType InSamplerType)
{
	InTexture->BindTexture(InLocation);

	Samplers[InSamplerType].BindSampler(InLocation);
}

void layer::RenderManager::DrawQuad()
{
	IndexBuffers[layer::IndexType_Quad].Draw();
}

void layer::RenderManager::DrawQuadInstanced(uint32 InInstanceCount)
{
	IndexBuffers[layer::IndexType_Quad].DrawInstanced(InInstanceCount);
}

void layer::RenderManager::DrawLineQuad()
{
	IndexBuffers[layer::IndexType_LineQuad].Draw();
}

void layer::RenderManager::DrawPoint()
{
	grlib::State::Draw(grlib::PrimitiveType_PointList, 1);
}

void layer::RenderManager::DrawIndexBuffer(layer::GeometryData* InGeometryData, uint32 InIndex)
{
	InGeometryData->DrawIndexBuffer(InIndex);
}

void layer::RenderManager::SetupShader_Color(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].GaugeDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_GAUGE_TYPE");
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_FILBLEND_TYPE");
	Declarations[InShaderIndex].SecondTextureDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_SECTEX_TYPE");
}

void layer::RenderManager::SetupShader_Tex(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].GaugeDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_GAUGE_TYPE");
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_FILBLEND_TYPE");
	Declarations[InShaderIndex].SecondTextureDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_SECTEX_TYPE");
}

void layer::RenderManager::SetupShader_Font(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].IconDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_ICON_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
}

void layer::RenderManager::SetupShader_Win(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].GaugeDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_GAUGE_TYPE");
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
	Declarations[InShaderIndex].SecondTextureDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_SECTEX_TYPE");
}

void layer::RenderManager::SetupShader_Icon(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].GaugeDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_GAUGE_TYPE");
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_FILBLEND_TYPE");
	Declarations[InShaderIndex].SecondTextureDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_SECTEX_TYPE");
}

void layer::RenderManager::SetupShader_Number(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
	Declarations[InShaderIndex].SecondTextureDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_SECTEX_TYPE");
}

void layer::RenderManager::SetupShader_Poly(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].MaskDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_MASKOBJ_TYPE");
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_USE_TEX");
	Declarations[InShaderIndex].SecondTextureDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_SECTEX_TYPE");
}

void layer::RenderManager::SetupShader_GaussianBlur(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_USE_TEX");
}

void layer::RenderManager::SetupShader_FlowMap(uint32 InShaderIndex)
{
}

void layer::RenderManager::SetupShader_MemWrite(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_DECODE_TYPE");
}

void layer::RenderManager::SetupShader_Gamma(uint32 InShaderIndex)
{
}

void layer::RenderManager::SetupShader_Debug(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].WorldDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_WORLD_TYPE");
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_USE_TEX");
}

void layer::RenderManager::SetupShader_Test(uint32 InShaderIndex)
{
	Declarations[InShaderIndex].ParamDeclarationIndex = ShaderList.GetShader(InShaderIndex)->GetDeclarationIndex("MENU_USE_TEX");
}

void layer::RenderManager::BindShader_Color(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (WorldSpaceUniformBlock)
	{
		WorldSpaceUniformBlock->BindUniformBlock(1);
	}

	if (ShaderType == PendingShaderType
		and GaugeType == PendingGaugeType
		and WorldType == PendingWorldType
		and MaskType == PendingMaskType
		and ParamType == PendingParamType
		and SecondTextureType == PendingSecondTextureType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].GaugeDeclarationIndex, PendingGaugeType);
	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->SetDeclaration(Declarations[InShaderIndex].SecondTextureDeclarationIndex, PendingSecondTextureType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_Color].BindVertexFetch();

	ShaderType = PendingShaderType;
	GaugeType = PendingGaugeType;
	WorldType = PendingWorldType;
	MaskType = PendingMaskType;
	ParamType = PendingParamType;
	SecondTextureType = PendingSecondTextureType;
}

void layer::RenderManager::BindShader_Tex(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (WorldSpaceUniformBlock)
	{
		WorldSpaceUniformBlock->BindUniformBlock(1);
	}

	if (ShaderType == PendingShaderType
		and GaugeType == PendingGaugeType
		and WorldType == PendingWorldType
		and MaskType == PendingMaskType
		and ParamType == PendingParamType
		and SecondTextureType == PendingSecondTextureType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].GaugeDeclarationIndex, PendingGaugeType);
	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->SetDeclaration(Declarations[InShaderIndex].SecondTextureDeclarationIndex, PendingSecondTextureType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_Color_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	GaugeType = PendingGaugeType;
	WorldType = PendingWorldType;
	MaskType = PendingMaskType;
	ParamType = PendingParamType;
	SecondTextureType = PendingSecondTextureType;
}

void layer::RenderManager::BindShader_Font(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (WorldSpaceUniformBlock)
	{
		WorldSpaceUniformBlock->BindUniformBlock(1);
	}

	if (ShaderType == PendingShaderType and WorldType == PendingWorldType and IconType == PendingIconType and MaskType == PendingMaskType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].IconDeclarationIndex, PendingIconType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Font].BindVertexFetch();

	ShaderType = PendingShaderType;
	WorldType = PendingWorldType;
	IconType = PendingIconType;
	MaskType = PendingMaskType;
}

void layer::RenderManager::BindShader_Win(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (WorldSpaceUniformBlock)
	{
		WorldSpaceUniformBlock->BindUniformBlock(1);
	}

	if (ShaderType == PendingShaderType
		and GaugeType == PendingGaugeType
		and WorldType == PendingWorldType
		and MaskType == PendingMaskType
		and SecondTextureType == PendingSecondTextureType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].GaugeDeclarationIndex, PendingGaugeType);
	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->SetDeclaration(Declarations[InShaderIndex].SecondTextureDeclarationIndex, PendingSecondTextureType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos3_Color_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	GaugeType = PendingGaugeType;
	WorldType = PendingWorldType;
	MaskType = PendingMaskType;
	SecondTextureType = PendingSecondTextureType;
}

void layer::RenderManager::BindShader_Icon(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (WorldSpaceUniformBlock)
	{
		WorldSpaceUniformBlock->BindUniformBlock(1);
	}

	if (ShaderType == PendingShaderType
		and GaugeType == PendingGaugeType
		and WorldType == PendingWorldType
		and MaskType == PendingMaskType
		and SecondTextureType == PendingSecondTextureType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].GaugeDeclarationIndex, PendingGaugeType);
	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->SetDeclaration(Declarations[InShaderIndex].SecondTextureDeclarationIndex, PendingSecondTextureType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	GaugeType = PendingGaugeType;
	WorldType = PendingWorldType;
	MaskType = PendingMaskType;
	SecondTextureType = PendingSecondTextureType;
}

void layer::RenderManager::BindShader_Number(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (WorldSpaceUniformBlock)
	{
		WorldSpaceUniformBlock->BindUniformBlock(1);
	}

	if (ShaderType == PendingShaderType
		and WorldType == PendingWorldType
		and MaskType == PendingMaskType
		and SecondTextureType == PendingSecondTextureType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->SetDeclaration(Declarations[InShaderIndex].SecondTextureDeclarationIndex, PendingSecondTextureType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Font].BindVertexFetch();

	ShaderType = PendingShaderType;
	WorldType = PendingWorldType;
	MaskType = PendingMaskType;
	SecondTextureType = PendingSecondTextureType;
}

void layer::RenderManager::BindShader_Poly(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType
		and ParamType == PendingParamType
		and MaskType == PendingMaskType
		and SecondTextureType == PendingSecondTextureType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->SetDeclaration(Declarations[InShaderIndex].MaskDeclarationIndex, PendingMaskType);
	Shader->SetDeclaration(Declarations[InShaderIndex].SecondTextureDeclarationIndex, PendingSecondTextureType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_Color_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	ParamType = PendingParamType;
	MaskType = PendingMaskType;
	SecondTextureType = PendingSecondTextureType;
}

void layer::RenderManager::BindShader_GaussianBlur(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType and ParamType == PendingParamType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	ParamType = PendingParamType;
}

void layer::RenderManager::BindShader_FlowMap(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType)
	{
		return;
	}

	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
}

void layer::RenderManager::BindShader_MemWrite(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType and ParamType == PendingParamType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	ParamType = PendingParamType;
}

void layer::RenderManager::BindShader_Gamma(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType)
	{
		return;
	}

	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_Color_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
}

void layer::RenderManager::BindShader_Debug(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType and WorldType == PendingWorldType and ParamType == PendingParamType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].WorldDeclarationIndex, PendingWorldType);
	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	WorldType = PendingWorldType;
	ParamType = PendingParamType;
}

void layer::RenderManager::BindShader_Test(uint32 InShaderIndex)
{
	grlib::Shader* Shader = ShaderList.GetShader(InShaderIndex);

	if (ShaderType == PendingShaderType and ParamType == PendingParamType)
	{
		return;
	}

	Shader->SetDeclaration(Declarations[InShaderIndex].ParamDeclarationIndex, PendingParamType);
	Shader->BindProgram();

	VertexFetches[layer::VertexFetchType_Pos2_TexCoord].BindVertexFetch();

	ShaderType = PendingShaderType;
	ParamType = PendingParamType;
}

layer::GeometryManager& layer::RenderManager::GetGeometryManager()
{
	return *GeometryManager;
}

layer::TextureManager& layer::RenderManager::GetTextureManager()
{
	return *TextureManager;
}

const layer::RenderGroups& layer::RenderManager::GetRenderGroups() const
{
	return RenderGroups;
}

const mm::Mat44& layer::RenderManager::GetViewMatrix()
{
	return ViewMatrix;
}

const mm::Mat44& layer::RenderManager::GetProjMatrix()
{
	return ProjMatrix;
}

const mm::Mat44& layer::RenderManager::GetViewProjMatrix()
{
	return ViewProjMatrix;
}

float layer::RenderManager::GetPixelSize() const
{
	return PixelSize;
}

mm::Vec2 layer::RenderManager::GetRenderScreenSize() const
{
	return RenderScreenSize;
}

mm::Vec2 layer::RenderManager::GetInternalScreenSize() const
{
	return InternalScreenSize;
}

float layer::RenderManager::GetRenderScale() const
{
	return RenderScale;
}

mm::Vec2 layer::RenderManager::GetScreenSpaceScale() const
{
	return ScreenSpaceScale;
}

layer::Matrix layer::RenderManager::GetScreenSpaceMatrix() const
{
	layer::Matrix Matrix;

	Matrix.O = mm::Vec2(-1.0f, 1.0f);
	Matrix.S = mm::Vec2(ScreenSpaceScale.X, 0.0f);
	Matrix.U = mm::Vec2(0.0f, ScreenSpaceScale.Y);

	return Matrix;
}

float layer::RenderManager::GetGamma() const
{
	if (grlib::Display::Get().IsHDREnable())
	{
		return 2.2f;
	}

	return Gamma;
}

grlib::Texture* layer::RenderManager::GetLutTexture()
{
	return &LutTexture;
}
