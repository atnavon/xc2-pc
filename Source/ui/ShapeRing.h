#pragma once

#include "ui.h"

#include "Shape.h"

MM_NAMESPACE(ui)

class ShapeRing : public ui::Shape
{
public:
	MM_RTTI_CHILD(ui::ShapeRing, ui::Shape)

	explicit ShapeRing(uint32 InSegmentCount, float InWidth);
	virtual ~ShapeRing() override;
	virtual void Update(ui::ObjHandle InObjHandle) override;
	void SetScale(float InScale);
	void SetWidthScale(float InScale);
	void BuildIndices();
	void BuildVertices();

private:
	uint32 SegmentCount = 0;
	float Width = 0.0f;
	float PendingScale = 1.0f;
	float Scale = 1.0f;
	float PendingWidthScale = 1.0f;
	float WidthScale = 1.0f;
};

MM_NAMESPACE_END()
