#include "ControlRadarGraph.h"

#include "ObjAcc.h"
#include "ObjPluginNumber.h"
#include "ObjPolygon.h"
#include "ShapeFace.h"

ui::ControlRadarGraph* ui::ControlRadarGraph::Create(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ControlObjAcc(InObjHandle);

	if (ControlObjAcc.GetShapeType() != ui::PolygonShapeType_Face)
	{
		return nullptr;
	}

	ui::ShapeFace* Shape = mm::RTTI::Cast<ui::ShapeFace>(ControlObjAcc.GetShape());

	if (not Shape->GetVertexCount())
	{
		return nullptr;
	}

	ui::ControlRadarGraph* RadarGraph = mm::New<ui::ControlRadarGraph>(MM_TAG_ALLOC(ui::Mem_Proc), InObjHandle);

	if (not RadarGraph)
	{
		return nullptr;
	}

	RadarGraph->Points.Initialize(ui::Mem_Proc, Shape->GetVertexCount());

	return RadarGraph;
}

ui::ControlRadarGraph::ControlRadarGraph(ui::ObjHandle InObjHandle)
	: ui::ControlObj(InObjHandle)
{
}

ui::ControlRadarGraph::~ControlRadarGraph()
{
}

void ui::ControlRadarGraph::Update(float InDeltaTime)
{
	ui::ObjAcc ControlObjAcc(ObjHandle);

	if (not ControlObjAcc)
	{
		return;
	}

	ui::ShapeFace* Shape = mm::RTTI::Cast<ui::ShapeFace>(ControlObjAcc.GetShape());

	if (not Shape->GetVertexCount())
	{
		return;
	}

	float Angle = MM_HALF_PI;

	for (uint32 i = 0; i < Points.GetSize(); ++i)
	{
		ui::ControlRadarGraphPoint& Point = Points[i];

		if (Point.Control.IsBusy())
		{
			Point.Control.Update(InDeltaTime);

			Point.Value = Point.Control.GetValue(0);
		}
		else
		{
			Point.Value = Point.NumberPlugin->GetNumber();
		}

		float Fill = mm::Math::FDiv(Point.Value, Point.NumberPlugin->GetMax());

		if (Fill == 0.0f)
		{
			Fill = 0.05f;
		}

		Shape->SetVertex(i, mm::Vec2::RotateCCW(mm::Vec2(Fill, 0.0f), Angle), mm::Vec2::Zero, 0xFFFFFFFF);

		Angle += mm::Math::DegToRad(360.0f / Points.GetSize());
	}
}

void ui::ControlRadarGraph::SetNumberPlugin(uint32 InIndex, ui::ObjHandle InObjHandle)
{
	if (InIndex < Points.GetSize())
	{
		if (ui::Obj* Obj = ui::Util::GetObj(InObjHandle))
		{
			if (ui::ObjPluginNumber* Plugin = Obj->GetPlugin<ui::ObjPluginNumber>())
			{
				Points[InIndex].Value = Plugin->GetNumber();
				Points[InIndex].NumberPlugin = Plugin;
			}
		}
	}
}
