#pragma once

#include "wnd.h"

#include "Shape.h"

MM_NAMESPACE(wnd)

class SphereShape : public wnd::Shape
{
public:
	explicit SphereShape(mm::MemHandle InMemHandle, float InRadius);
	virtual ~SphereShape() override;
	virtual void CalcAABB(const wnd::Transform& InTransform, wnd::AABB& OutAABB) override;
	float GetRadius() const;

private:
	float Radius = 0.0f;
};

MM_NAMESPACE_END()
