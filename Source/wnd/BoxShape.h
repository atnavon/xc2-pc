#pragma once

#include "wnd.h"

#include "Shape.h"

MM_NAMESPACE(wnd)

class BoxShape : public wnd::Shape
{
public:
	explicit BoxShape(mm::MemHandle InMemHandle, const mm::Vec3& InSize);
	virtual ~BoxShape() override;
	virtual void CalcAABB(const wnd::Transform& InTransform, wnd::AABB& OutAABB) override;
	const mm::Vec3& GetSize() const;

private:
	mm::Vec3 Size = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
