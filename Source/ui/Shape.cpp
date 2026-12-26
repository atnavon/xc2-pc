#include "Shape.h"

ui::Shape::Shape()
{
}

ui::Shape::~Shape()
{
}

void ui::Shape::Update(ui::ObjHandle InObjHandle)
{
}

void ui::Shape::SetupBuffers(uint32 InVertexCount, uint32 InIndexCount)
{
	Vertices.Initialize(ui::Mem_Proc, InVertexCount);
	Indices.Initialize(ui::Mem_Proc, InIndexCount);

	DrawIndexCount = InIndexCount;
	bVerticesDirty = true;
	bIndicesDirty = true;
}

void ui::Shape::ClearDirty()
{
	bVerticesDirty = false;
	bIndicesDirty = false;
}

bool ui::Shape::IsVerticesDirty() const
{
	return bVerticesDirty;
}

bool ui::Shape::IsIndicesDirty() const
{
	return bIndicesDirty;
}

void ui::Shape::SetDrawIndexCount(uint32 InCount)
{
	DrawIndexCount = mm::Math::Min(InCount, Indices.GetSize());
}

uint32 ui::Shape::GetDrawIndexCount() const
{
	return DrawIndexCount;
}

uint32 ui::Shape::GetVertexCount() const
{
	return Vertices.GetSize();
}

uint32 ui::Shape::GetIndexCount() const
{
	return Indices.GetSize();
}

const mm::FixedArray<ui::ShapeVertex>& ui::Shape::GetVertices() const
{
	return Vertices;
}

const mm::FixedArray<uint16>& ui::Shape::GetIndices() const
{
	return Indices;
}
