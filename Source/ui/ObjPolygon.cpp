#include "ObjPolygon.h"

#include "ObjLayout.h"
#include "ResourcePack.h"
#include "Shape.h"
#include "ShapeFace.h"
#include "ShapeParticle.h"
#include "ShapeRing.h"
#include "Util.h"

#include "layer/AccLayoutObj.h"
#include "layer/AccManager.h"
#include "layer/AccObj.h"
#include "layer/AccPolyObj.h"
#include "layer/ObjTopPoly.h"

ui::ObjPolygon* ui::ObjPolygon::Create(ui::ObjLayout* InLayoutObj, const ui::PolygonShapeParams& InShapeParams, const ui::Name& InName)
{
	ui::Shape* Shape = CreateShape(InShapeParams);

	if (not Shape)
	{
		return nullptr;
	}

	layer::Obj* LayerObj;

	if (InLayoutObj)
	{
		layer::AccLayoutObj LayoutAcc(InLayoutObj->GetLayerObj());

		LayerObj = LayoutAcc.CreatePolyObj(InShapeParams.PixelSize, Shape->GetVertexCount(), Shape->GetIndexCount(), layer::PolyPrimitive_TriangleList);
	}
	else
	{
		layer::AccManager ManagerAcc;

		LayerObj = ManagerAcc.CreatePolyObj(InShapeParams.PixelSize, Shape->GetVertexCount(), Shape->GetIndexCount(), layer::PolyPrimitive_TriangleList);
	}

	if (not LayerObj)
	{
		return nullptr;
	}

	ui::ObjPolygon* PolygonObj = mm::New<ui::ObjPolygon>(MM_TAG_ALLOC(ui::Mem_Proc), LayerObj, InName);

	PolygonObj->Shape = Shape;
	PolygonObj->ShapeParams = InShapeParams;

	return PolygonObj;
}

ui::ObjPolygon* ui::ObjPolygon::Create(ui::ObjLayout* InLayoutObj, const ui::PolygonShapeParams& InShapeParams, const void* InBinImageData, const ui::Name& InName)
{
	ui::ObjPolygon* PolygonObj = ui::ObjPolygon::Create(InLayoutObj, InShapeParams, InName);

	if (not PolygonObj)
	{
		return nullptr;
	}

	PolygonObj->ShapeParams = InShapeParams;

	layer::AccObj ObjAcc(PolygonObj->LayerObj);

	ObjAcc.SetDebugName(InName.Text);

	layer::AccPolyObj PolyAcc(PolygonObj->LayerObj);

	if (InShapeParams.Type == ui::PolygonShapeType_Particle)
	{
		PolygonObj->Flags.Set(ui::ObjFlag_NoRotation);
	}

	if (InBinImageData)
	{
		PolyAcc.SetTextureData(InBinImageData);
	}

	return PolygonObj;
}

ui::ObjPolygon* ui::ObjPolygon::Create(ui::ObjLayout* InLayoutObj, const ui::PolygonShapeParams& InShapeParams, const ui::CaptureInfo* InCaptureInfo, const ui::Name& InName)
{
	ui::ObjPolygon* PolygonObj = ui::ObjPolygon::Create(InLayoutObj, InShapeParams, InName);

	if (not PolygonObj)
	{
		return nullptr;
	}

	PolygonObj->CaptureInfo = InCaptureInfo;

	layer::AccPolyObj PolyAcc(PolygonObj->LayerObj);

	PolyAcc.SetTexture(InCaptureInfo->ColorTarget);

	return PolygonObj;
}

ui::Shape* ui::ObjPolygon::CreateShape(const ui::PolygonShapeParams& InShapeParams)
{
	switch (InShapeParams.Type)
	{
		case ui::PolygonShapeType_Face:
			return mm::New<ui::ShapeFace>(MM_TAG_ALLOC(ui::Mem_Proc), InShapeParams.Face.VertexCount);
		case ui::PolygonShapeType_Ring:
			return mm::New<ui::ShapeRing>(MM_TAG_ALLOC(ui::Mem_Proc), InShapeParams.Ring.SegmentCount, InShapeParams.Ring.Width);
		case ui::PolygonShapeType_Particle:
			return mm::New<ui::ShapeParticle>(MM_TAG_ALLOC(ui::Mem_Proc), InShapeParams.Particle.BinData, InShapeParams.PixelSize);
	}

	return nullptr;
}

ui::ObjPolygon::ObjPolygon(layer::Obj* InLayerObj, const ui::Name& InName)
	: ui::Obj(InLayerObj, InName, ui::ObjType_Polygon)
{
}

ui::ObjPolygon::~ObjPolygon()
{
	mm::Delete(ui::Mem_Proc, Shape);
}

void ui::ObjPolygon::Apply()
{
	ui::Obj::Apply();

	if (not Shape)
	{
		return;
	}

	Shape->Update(Handle);

	layer::AccPolyObj PolyAcc(LayerObj);

	PolyAcc.SetDrawData(0, Shape->GetDrawIndexCount());

	if (Shape->IsVerticesDirty())
	{
		PolyAcc.LockVertexData();

		uint16 VertexIndex = 0;

		for (const ui::ShapeVertex& Vertex : Shape->GetVertices())
		{
			PolyAcc.SetVertex(VertexIndex++, (Vertex.Pos * 0.5f) + mm::Vec2(0.5f), Vertex.UV, Vertex.Color);
		}

		PolyAcc.UnlockVertexData();
	}

	if (Shape->IsIndicesDirty())
	{
		PolyAcc.LockIndexData();

		uint16 IndexIndex = 0;

		for (uint16 Index : Shape->GetIndices())
		{
			PolyAcc.SetIndex(IndexIndex++, Index);
		}

		PolyAcc.UnlockIndexData();
	}

	Shape->ClearDirty();
}

ui::ObjHandle ui::ObjPolygon::CreateDuplicate(ui::ObjHandle InLayoutHandle) const
{
	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(InLayoutHandle);

	if (not LayoutObj)
	{
		return ui::ObjHandle();
	}

	ui::ObjPolygon* DuplicateObj;

	if (CaptureInfo)
	{
		DuplicateObj = ui::ObjPolygon::Create(LayoutObj, ShapeParams, CaptureInfo, ui::Name(Name, NameHash));
	}
	else
	{
		DuplicateObj = ui::ObjPolygon::Create(LayoutObj, ShapeParams, ui::Name(Name, NameHash));
	}

	if (not DuplicateObj)
	{
		return ui::ObjHandle();
	}

	ui::ObjHandle DuplicateHandle = LayoutObj->AddChild(DuplicateObj, InLayoutHandle);

	DuplicateObj->Release();

	return DuplicateHandle;
}

ui::Shape* ui::ObjPolygon::GetShape()
{
	return Shape;
}

ui::PolygonShapeType ui::ObjPolygon::GetShapeType() const
{
	return ShapeParams.Type;
}
