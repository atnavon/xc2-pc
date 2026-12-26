#include "ObjTopPoly.h"

#include "Manager.h"
#include "ObjManager.h"
#include "ObjTopMask.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SortManager.h"
#include "TextureData.h"

#include "grlib/Debug.h"
#include "grlib/IndexBuffer.h"
#include "grlib/VertexBuffer.h"

#include "mm/PackedBufferBuilder.h"

struct V_Poly
{
	float Pos[2];
	uint32 Color;
	float UV[2];
};

layer::ObjTopPoly::ObjTopPoly(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint32 InIndexCount, layer::PolyPrimitive InPrimitive)
	: SortObj(this)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Poly %p", this);
#endif
	Type = layer::Type_Poly;
	ObjFlags.Set(layer::ObjFlag_Disp);
	RenderParams.PixelSize = InPixelSize;

	Initialize(InVertexCount, InIndexCount, InPrimitive);
}

layer::ObjTopPoly::~ObjTopPoly()
{
	mm::Delete(Mem_Graphics, VertexBuffer_Dbl[0]);
	mm::Delete(Mem_Graphics, VertexBuffer_Dbl[1]);
	mm::Delete(Mem_Graphics, IndexBuffer_Dbl[0]);
	mm::Delete(Mem_Graphics, IndexBuffer_Dbl[1]);
	mm::Free(Mem_Graphics, WorkBuffer);
}

void layer::ObjTopPoly::Render()
{
#if MM_DEBUG
	GRL_DRAW_SCOPE(DebugName);
#endif

	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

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

	if (Texture and Texture->IsInitialized())
	{
		RenderManager.SetParamType(2);
	}
	else
	{
		RenderManager.SetParamType(1);
	}

	RenderManager.SetSecondTexture(SecondTextureParams);
	RenderManager.SetShaderType(layer::ShaderType_Poly);
	RenderManager.BindShader(&ParamsUniformBlock);

	if (Texture and Texture->IsInitialized())
	{
		RenderManager.BindTexture(0, Texture, SamplerType);
	}

	VertexBuffer_Dbl[DrawVertexBufferDblNow]->BindVertexBuffer(0, 0);
	IndexBuffer_Dbl[DrawIndexBufferDblNow]->Draw(FirstDrawIndex, DrawIndexCount);
}

void layer::ObjTopPoly::UpdateSetup()
{
	if (PolyFlags.Test(layer::PolyFlag_PendingVertexDataEven + layer::DblNow))
	{
		DrawVertexBufferDblNow = 1 - DrawVertexBufferDblNow;

		mm::Mem::Copy(VertexBuffer_Dbl[DrawVertexBufferDblNow]->GetBuffer(), VertexData_Dbl[layer::DblNow], VertexBuffer_Dbl[DrawVertexBufferDblNow]->GetSize());

		VertexBuffer_Dbl[DrawVertexBufferDblNow]->Flush();
		PolyFlags.Clear(layer::PolyFlag_PendingVertexDataEven + layer::DblNow);
	}

	if (PolyFlags.Test(layer::PolyFlag_PendingIndexDataEven + layer::DblNow))
	{
		DrawIndexBufferDblNow = 1 - DrawIndexBufferDblNow;

		mm::Mem::Copy(IndexBuffer_Dbl[DrawIndexBufferDblNow]->GetBuffer(), IndexData_Dbl[layer::DblNow], IndexBuffer_Dbl[DrawIndexBufferDblNow]->GetSize());

		IndexBuffer_Dbl[DrawIndexBufferDblNow]->Flush();
		PolyFlags.Clear(layer::PolyFlag_PendingIndexDataEven + layer::DblNow);
	}

	if (PolyFlags.Test(layer::PolyFlag_PendingDrawDataEven + layer::DblNow))
	{
		FirstDrawIndex = PendingFirstDrawIndex_Dbl[layer::DblNow];
		DrawIndexCount = PendingDrawIndexCount_Dbl[layer::DblNow];
		PolyFlags.Clear(layer::PolyFlag_PendingDrawDataEven + layer::DblNow);
	}

	TextureList.Update(nullptr, nullptr);
	Texture = TextureList.GetTexture(0, 0);
}

void layer::ObjTopPoly::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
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

void layer::ObjTopPoly::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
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

void layer::ObjTopPoly::Initialize(uint16 InVertexCount, uint32 InIndexCount, layer::PolyPrimitive InPrimitive)
{
	ParamsUniformBlock.Initialize(96, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ParamsUniformBlock.SetDebugName("Layer poly obj params");

	VertexCount = InVertexCount;
	IndexCount = InIndexCount;
	DrawVertexBufferDblNow = 1;
	DrawIndexBufferDblNow = 1;
	FirstDrawIndex = 0;
	DrawIndexCount = InIndexCount;

	mm::PackedBufferBuilder Builder;

	Builder.ReserveRaw(InVertexCount * sizeof(V_Poly));
	Builder.ReserveRaw(InVertexCount * sizeof(V_Poly));

	Builder.ReserveRaw(InIndexCount * sizeof(uint16));
	Builder.ReserveRaw(InIndexCount * sizeof(uint16));

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(Mem_Graphics));

	VertexData_Dbl[0] = Builder.AddRaw(InVertexCount * sizeof(V_Poly));
	VertexData_Dbl[1] = Builder.AddRaw(InVertexCount * sizeof(V_Poly));

	IndexData_Dbl[0] = Builder.AddRaw(InIndexCount * sizeof(uint16));
	IndexData_Dbl[1] = Builder.AddRaw(InIndexCount * sizeof(uint16));

	VertexBuffer_Dbl[0] = mm::New<grlib::VertexBuffer>(MM_TAG_ALLOC(Mem_Graphics));
	VertexBuffer_Dbl[1] = mm::New<grlib::VertexBuffer>(MM_TAG_ALLOC(Mem_Graphics));

	VertexBuffer_Dbl[0]->Initialize(InVertexCount, sizeof(V_Poly));
	VertexBuffer_Dbl[0]->SetDebugName("Layer poly vtx");
	VertexBuffer_Dbl[1]->Initialize(InVertexCount, sizeof(V_Poly));
	VertexBuffer_Dbl[1]->SetDebugName("Layer poly vtx");

	grlib::PrimitiveType PrimitiveType = InPrimitive == layer::PolyPrimitive_TriangleFan ? grlib::PrimitiveType_TriangleFan : grlib::PrimitiveType_TriangleList;

	IndexBuffer_Dbl[0] = mm::New<grlib::IndexBuffer>(MM_TAG_ALLOC(Mem_Graphics));
	IndexBuffer_Dbl[1] = mm::New<grlib::IndexBuffer>(MM_TAG_ALLOC(Mem_Graphics));

	IndexBuffer_Dbl[0]->Initialize(InIndexCount, PrimitiveType, grlib::IndexType_Int16);
	IndexBuffer_Dbl[0]->SetDebugName("Layer poly idx");
	IndexBuffer_Dbl[1]->Initialize(InIndexCount, PrimitiveType, grlib::IndexType_Int16);
	IndexBuffer_Dbl[1]->SetDebugName("Layer poly idx");
}

void layer::ObjTopPoly::SetTextureData(const void* InBinData)
{
	TextureList.AddTexture(0, InBinData);
}

void layer::ObjTopPoly::SetTexture(grlib::Texture* InTexture)
{
	TextureList.AddTexture(0, InTexture);
}

void layer::ObjTopPoly::LockVertexData()
{
	MM_ASSERT(not LockedVertexData);

	LockedVertexData = VertexData_Dbl[layer::DblNext];
}

void layer::ObjTopPoly::LockIndexData()
{
	MM_ASSERT(not LockedIndexData);

	LockedIndexData = IndexData_Dbl[layer::DblNext];
}

void layer::ObjTopPoly::UnlockVertexData()
{
	MM_ASSERT(LockedVertexData);

	PolyFlags.Set(layer::PolyFlag_PendingVertexDataEven + layer::DblNext);
	LockedVertexData = nullptr;
}

void layer::ObjTopPoly::UnlockIndexData()
{
	MM_ASSERT(LockedIndexData);

	PolyFlags.Set(layer::PolyFlag_PendingIndexDataEven + layer::DblNext);
	LockedIndexData = nullptr;
}

void layer::ObjTopPoly::SetVertex(uint32 InIndex, const mm::Vec2& InPos, const mm::Vec2& InUV, uint32 InColor)
{
	MM_ASSERT(LockedVertexData);

	V_Poly& Vertex = mm::Cast<V_Poly>(LockedVertexData)[InIndex];

	Vertex.Pos[0] = InPos.X;
	Vertex.Pos[1] = InPos.Y;
	Vertex.UV[0] = InUV.X;
	Vertex.UV[1] = InUV.Y;
	Vertex.Color = InColor;
}

void layer::ObjTopPoly::SetIndex(uint32 InIndex, uint16 InValue)
{
	MM_ASSERT(LockedIndexData);

	mm::Cast<uint16>(LockedIndexData)[InIndex] = InValue;
}

void layer::ObjTopPoly::SetDrawData(uint16 InFirstIndex, uint16 InIndexCount)
{
	PendingFirstDrawIndex_Dbl[layer::DblNext] = InFirstIndex;
	PendingDrawIndexCount_Dbl[layer::DblNext] = InIndexCount;
	PolyFlags.Set(layer::PolyFlag_PendingDrawDataEven + layer::DblNext);
}
