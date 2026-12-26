#include "ShapeRing.h"

ui::ShapeRing::ShapeRing(uint32 InSegmentCount, float InWidth)
{
	SegmentCount = InSegmentCount * 4;
	Width = InWidth;

	SetupBuffers(SegmentCount * 2, SegmentCount * 6);
	BuildIndices();
	BuildVertices();
}

ui::ShapeRing::~ShapeRing()
{
}

void ui::ShapeRing::Update(ui::ObjHandle InObjHandle)
{
	if (PendingScale == Scale and PendingWidthScale == WidthScale)
	{
		return;
	}

	Scale = PendingScale;
	WidthScale = PendingWidthScale;
	BuildVertices();
}

void ui::ShapeRing::SetScale(float InScale)
{
	PendingScale = InScale;
}

void ui::ShapeRing::SetWidthScale(float InScale)
{
	PendingWidthScale = InScale;
}

void ui::ShapeRing::BuildIndices()
{
	uint32 VertexCount = SegmentCount * 2;

	for (uint32 i = 0; i < SegmentCount; ++i)
	{
		uint32 BaseIndex = i * 6;
		uint32 BaseVertex = i * 2;

		Indices[BaseIndex + 0] = (BaseVertex + 0) % VertexCount;
		Indices[BaseIndex + 1] = (BaseVertex + 2) % VertexCount;
		Indices[BaseIndex + 2] = (BaseVertex + 1) % VertexCount;
		Indices[BaseIndex + 3] = (BaseVertex + 2) % VertexCount;
		Indices[BaseIndex + 4] = (BaseVertex + 1) % VertexCount;
		Indices[BaseIndex + 5] = (BaseVertex + 3) % VertexCount;
	}

	bIndicesDirty = true;
}

void ui::ShapeRing::BuildVertices()
{
	float Angle = mm::Math::DegToRad(90.0f);
	float AngleDelta = mm::Math::DegToRad(360.0f / SegmentCount);
	float RingW = Width * WidthScale * 0.5f;
	float RingH = Scale;

	for (uint32 i = 0; i < SegmentCount; ++i)
	{
		float Sin;
		float Cos;

		mm::Math::SinCos(Angle, Sin, Cos);

		ui::ShapeVertex& Vertex0 = Vertices[(i * 2) + 0];

		Vertex0.Pos.X = (RingH * Cos) + (RingW * Cos);
		Vertex0.Pos.Y = (RingH * -Sin) + (RingW * -Sin);
		Vertex0.UV = mm::Vec2(0.0f, 0.0f);

		ui::ShapeVertex& Vertex1 = Vertices[(i * 2) + 1];

		Vertex1.Pos.X = (RingH * Cos) + (RingW * -Cos);
		Vertex1.Pos.Y = (RingH * -Sin) + (RingW * Sin);
		Vertex1.UV = mm::Vec2(0.0f, 1.0f);

		Angle += AngleDelta;
	}

	bVerticesDirty = true;
}
