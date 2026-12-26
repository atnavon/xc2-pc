#pragma once

#include "wnd.h"

#include "mm/RefObj.h"

MM_NAMESPACE(wnd)

class Shape : public mm::RefObj
{
public:
	explicit Shape(mm::MemHandle InMemHandle, wnd::ShapeType InType);
	virtual ~Shape() override;
	virtual void CalcAABB(const wnd::Transform& InTransform, wnd::AABB& OutAABB) = 0;
	wnd::ShapeType GetType() const;

private:
	wnd::ShapeType Type;
};

MM_NAMESPACE_END()
