#pragma once

#include "ui.h"

#include "Shape.h"

MM_NAMESPACE(ui)

class ShapeFace : public ui::Shape
{
public:
	MM_RTTI_CHILD(ui::ShapeFace, ui::Shape)

	explicit ShapeFace(uint32 InVertexCount);
	virtual ~ShapeFace() override;
	virtual void Update(ui::ObjHandle InObjHandle) override;
	void SetVertex(uint32 InIndex, const mm::Vec2& InPos, const mm::Vec2& InUV, uint32 InColor);
	void BuildIndices();
	void BuildVertices();

private:
	bool bDirty = true;
	mm::FixedArray<ui::ShapeVertex> PendingVertices;
};

MM_NAMESPACE_END()
