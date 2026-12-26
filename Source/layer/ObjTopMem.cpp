#include "ObjTopMem.h"

#include "Manager.h"
#include "ObjManager.h"
#include "ObjTopMask.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SortManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/Debug.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"

layer::ObjTopMem::ObjTopMem(uint32 InMemWidth, uint32 InMemHeight)
	: SortObj(this)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Mem %p", this);
#endif
	Type = layer::Type_Mem;
	ObjFlags.Set(layer::ObjFlag_Disp);
	MemObjFlags.Set(layer::MemObjFlag_NeedsInit);
	MemObjFlags.Set(layer::MemObjFlag_Render);
	MemWidth = InMemWidth;
	MemHeight = InMemHeight;

	Initialize();
}

layer::ObjTopMem::~ObjTopMem()
{
}

void layer::ObjTopMem::InitResources()
{
	if (not MemObjFlags.Test(layer::MemObjFlag_NeedsInit))
	{
		return;
	}

	MemObjFlags.Clear(layer::MemObjFlag_NeedsInit);

	ColorTarget.InitializeColorTarget(MemWidth, MemHeight, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	ColorTarget.SetDebugName("Layer mem obj color");
	ColorTarget.ClearColor(mm::Col4::Transparent.V);

	grlib::BufferWriter Writer(MemParamsUniformBlock.GetBuffer());

	Writer.UInt32(MemWidth);
	Writer.UInt32(MemHeight);
	Writer.UInt32(MemWidth);
	Writer.UInt32(MemHeight);

	MemParamsUniformBlock.Flush();
}

void layer::ObjTopMem::Render()
{
#if MM_DEBUG
	GRL_DRAW_SCOPE(DebugName);
#endif

	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	RenderManager.SetShaderType(layer::ShaderType_MemWrite);
	RenderManager.SetParamType(1);

	grlib::Shader* Shader = RenderManager.BindShader();

	grlib::State::SetColorTargetOnly(&ColorTarget, true);

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	MemParamsUniformBlock.BindUniformBlock(Program->GetUniformBlockLocation("U_MENU"));
	DataStorageBuffer_Dbl[layer::DblNow].BindStorageBuffer(0);
	SkipStorageBuffer_Dbl[layer::DblNow].BindStorageBuffer(2);

	RenderManager.BindVertexBuffer(layer::VertexType_PosNDC_TexCoord);
	RenderManager.DrawQuad();

	grlib::State::BarrierOrderPrimitives();

	RenderManager.SetShaderType(layer::ShaderType_MemWrite);
	RenderManager.SetParamType(4);
	RenderManager.BindShader();
	RenderManager.BindVertexBuffer(layer::VertexType_PosNDC_TexCoord);
	RenderManager.DrawPoint();

	grlib::State::BarrierOrderPrimitives();
	grlib::State::SetMainColorTarget();

	if (MemObjFlags.Test(layer::MemObjFlag_Render))
	{
		if (MaskObj and MaskObj->IsRender())
		{
			if (MaskObj->IsClip())
			{
				return;
			}

			RenderManager.SetMaskObj(MaskObj);
		}
		else
		{
			if (View)
			{
				RenderManager.SetMaskView(View);
			}
			else
			{
				RenderManager.SetMaskOff();
			}
		}

		RenderManager.SetBlendType(layer::ObjUtil::GetBlendType(BlendMode, false));

		if (ObjFlags.Test(layer::ObjFlag_Space3D))
		{
			if (ObjFlags.Test(layer::ObjFlag_WorldSpace))
			{
				RenderManager.SetSpaceWorld3D(WorldSpaceUniformBlock);
			}
			else
			{
				RenderManager.SetSpaceScreen3D();
			}
		}
		else
		{
			RenderManager.SetSpaceScreen2D();
		}

		RenderManager.SetGaugeEnabled(false);
		RenderManager.SetParamType(1);
		RenderManager.SetSecondTexture(SecondTextureParams);
		RenderManager.SetShaderType(layer::ShaderType_Tex);
		RenderManager.BindShader(&ParamsUniformBlock);
		RenderManager.BindVertexBuffer(layer::VertexType_Pos_Color_TexCoord);
		RenderManager.BindTexture(0, &ColorTarget, SamplerType);
		RenderManager.DrawQuad();
	}
}

void layer::ObjTopMem::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
{
	View = InView;

	layer::ObjUtil::ResetClip(ClipRect);
	layer::ObjUtil::CalcClip(ClipRect, InMatrix, RenderParams);

	if (not IsRender())
	{
		return;
	}

	UpdateParamsUniformBlock(&ParamsUniformBlock, InMatrix, InColor, nullptr);
}

void layer::ObjTopMem::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
{
	if (not IsRender())
	{
		return;
	}

	if (bInAllow3D and ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		layer::Manager::Get().GetObjManager().GetSortManager().AddObj3D(&SortObj, ViewDistance);
	}
	else if (not IsClip())
	{
		InSortManager.AddObj2D(&SortObj, Priority);
	}
}

void layer::ObjTopMem::Initialize()
{
	ParamsUniformBlock.Initialize(128, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ParamsUniformBlock.SetDebugName("Layer mem obj params");

	RenderParams.PixelPos.X = 0;
	RenderParams.PixelPos.Y = 0;
	RenderParams.PixelSize.X = MemWidth;
	RenderParams.PixelSize.Y = MemHeight;

	uint32 DataSize = 3 * MemWidth * MemHeight;

	MemParamsUniformBlock.Initialize(4 * sizeof(float), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	MemParamsUniformBlock.SetDebugName("Layer mem obj mem params");

	DataStorageBuffer_Dbl[0].Initialize(DataSize, grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Read | grlib::BufferAccessFlag_Write);
	DataStorageBuffer_Dbl[0].SetDebugName("Layer mem obj data");
	DataStorageBuffer_Dbl[1].Initialize(DataSize, grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Read | grlib::BufferAccessFlag_Write);
	DataStorageBuffer_Dbl[1].SetDebugName("Layer mem obj data");

	float SkipData[] =
	{
		0.0f,
		0.0f,
	};

	SkipStorageBuffer_Dbl[0].Initialize(SkipData, 2 * sizeof(float), grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write);
	SkipStorageBuffer_Dbl[0].SetDebugName("Layer mem obj skip");
	SkipStorageBuffer_Dbl[1].Initialize(SkipData, 2 * sizeof(float), grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write);
	SkipStorageBuffer_Dbl[1].SetDebugName("Layer mem obj skip");
}

void layer::ObjTopMem::SetRender(bool bInEnable)
{
	if (bInEnable)
	{
		MemObjFlags.Set(layer::MemObjFlag_Render);
	}
	else
	{
		MemObjFlags.Clear(layer::MemObjFlag_Render);
	}
}

uint32 layer::ObjTopMem::GetMemWidth()
{
	return MemWidth;
}

uint32 layer::ObjTopMem::GetMemHeight()
{
	return MemHeight;
}

void* layer::ObjTopMem::GetMemBuffer()
{
	return DataStorageBuffer_Dbl[layer::DblNow].GetBuffer();
}

void layer::ObjTopMem::FlushMemBuffer()
{
	grlib::BufferWriter Writer(SkipStorageBuffer_Dbl[layer::DblNow].GetBuffer());

	Writer.Float(0.0f);
	Writer.Float(0.0f);

	SkipStorageBuffer_Dbl[layer::DblNow].Flush();
	DataStorageBuffer_Dbl[layer::DblNow].Flush();
}

grlib::Texture* layer::ObjTopMem::GetTexture()
{
	return &ColorTarget;
}
