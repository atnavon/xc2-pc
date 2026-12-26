#pragma once

#include "ui.h"

#include "mm/FixedArray.h"
#include "mm/RTTI.h"

MM_NAMESPACE(ui)

struct ShapeVertex
{
	mm::Vec2 Pos = mm::Vec2::Zero;
	mm::Vec2 UV = mm::Vec2::Zero;
	uint32 Color = 0xFFFFFFFF;
};

class Shape : public mm::NoCopy
{
public:
	MM_RTTI(ui::Shape);

	Shape();
	virtual ~Shape();
	virtual void Update(ui::ObjHandle InObjHandle);
	void SetupBuffers(uint32 InVertexCount, uint32 InIndexCount);
	void ClearDirty();
	bool IsVerticesDirty() const;
	bool IsIndicesDirty() const;
	void SetDrawIndexCount(uint32 InCount);
	uint32 GetDrawIndexCount() const;
	uint32 GetVertexCount() const;
	uint32 GetIndexCount() const;
	const mm::FixedArray<ui::ShapeVertex>& GetVertices() const;
	const mm::FixedArray<uint16>& GetIndices() const;

protected:
	bool bVerticesDirty = false;
	bool bIndicesDirty = false;
	uint32 DrawIndexCount = 0;
	mm::FixedArray<ui::ShapeVertex> Vertices;
	mm::FixedArray<uint16> Indices;
};

MM_NAMESPACE_END()
