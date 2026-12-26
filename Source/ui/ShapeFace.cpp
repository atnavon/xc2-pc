#include "ShapeFace.h"

ui::ShapeFace::ShapeFace(uint32 InVertexCount)
{
	PendingVertices.Initialize(ui::Mem_Proc, InVertexCount);

	SetupBuffers(InVertexCount, 3 * InVertexCount - 6);
	BuildIndices();
}

ui::ShapeFace::~ShapeFace()
{
}

void ui::ShapeFace::Update(ui::ObjHandle InObjHandle)
{
	if (not bDirty)
	{
		return;
	}

	BuildVertices();
}

void ui::ShapeFace::SetVertex(uint32 InIndex, const mm::Vec2& InPos, const mm::Vec2& InUV, uint32 InColor)
{
	ui::ShapeVertex& Vertex = PendingVertices[InIndex];

	Vertex.Pos = InPos;
	Vertex.UV = InUV;
	Vertex.Color = InColor;

	bDirty = true;
}

void ui::ShapeFace::BuildIndices()
{
	uint32 IndexCount = Indices.GetSize();

	for (uint32 i = 0; i < IndexCount / 3; ++i)
	{
		uint32 BaseIndex = i * 3;
		uint32 BaseVertex = i;

		Indices[BaseIndex + 0] = BaseVertex + 0;
		Indices[BaseIndex + 1] = BaseVertex + 1;
		Indices[BaseIndex + 2] = BaseVertex + 2;
	}

	bIndicesDirty = true;
}

void ui::ShapeFace::BuildVertices()
{
	uint32 VertexCount = Vertices.GetSize();

	mm::Mem::CopyN(Vertices.GetData(), PendingVertices.GetData(), VertexCount);

	for (uint32 i = 0; i < VertexCount - 1; ++i)
	{
		uint32 BestIndex = i;

		for (uint32 j = i + 1; j < VertexCount; ++j)
		{
			const mm::Vec2& BestPos = Vertices[BestIndex].Pos;
			const mm::Vec2& IterPos = Vertices[j].Pos;

			if (IterPos.Y < BestPos.Y or (IterPos.Y == BestPos.Y and IterPos.X > BestPos.X))
			{
				BestIndex = j;
			}
		}

		if (BestIndex != i)
		{
			mm::Swap(Vertices[BestIndex], Vertices[i]);
		}
	}

	for (uint32 i = 0; i < VertexCount - 3; ++i)
	{
		const mm::Vec2& Pos0 = Vertices[i + 0].Pos;
		const mm::Vec2& Pos1 = Vertices[i + 1].Pos;
		const mm::Vec2& Pos2 = Vertices[i + 2].Pos;
		const mm::Vec2& Pos3 = Vertices[i + 3].Pos;

		if (((((Pos0.Y - Pos2.Y) * (Pos0.X - Pos1.X)) + ((Pos0.X - Pos2.X) * (Pos1.Y - Pos0.Y))) * (((Pos0.Y - Pos2.Y) * (Pos0.X - Pos3.X)) + ((Pos0.X - Pos2.X) * (Pos3.Y - Pos0.Y)))) < 0.0f
			and ((((Pos0.Y - Pos1.Y) * (Pos1.X - Pos3.X)) + ((Pos1.X - Pos0.X) * (Pos1.Y - Pos3.Y))) * (((Pos2.Y - Pos1.Y) * (Pos1.X - Pos3.X)) + ((Pos1.X - Pos2.X) * (Pos1.Y - Pos3.Y)))) < 0.0f)
		{
			mm::Swap(Vertices[i], Vertices[i + 1]);
		}
	}

	bVerticesDirty = true;
}
