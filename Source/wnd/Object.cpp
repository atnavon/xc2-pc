#include "Object.h"

#include "Shape.h"

wnd::Object::Object(mm::MemHandle InMemHandle, wnd::ObjectType InType, const wnd::ObjectParams& InParams)
	: mm::RefObj(InMemHandle)
{
	Type = InType;
	Filter = InParams.Filter;
	Shape = InParams.Shape;
	Transform = *InParams.Transform;
}

wnd::Object::~Object()
{
	MM_ASSERT(not Proxy);
}

void wnd::Object::SetProxy(wnd::BroadphaseProxy* InProxy)
{
	Proxy = InProxy;
}

void wnd::Object::SetTransform(const wnd::Transform& InTransform)
{
	MM_ASSERT(Filter == wnd::ObjectFilter_Dynamic);

	Transform = InTransform;
	bTransformDirty = true;
}

void wnd::Object::ClearTransformDirty()
{
	bTransformDirty = false;
}

const wnd::Transform& wnd::Object::GetTransform() const
{
	return Transform;
}

wnd::ObjectType wnd::Object::GetType() const
{
	return Type;
}

wnd::ObjectFilter wnd::Object::GetFilter() const
{
	return Filter;
}

wnd::Shape* wnd::Object::GetShape() const
{
	return Shape;
}

wnd::BroadphaseProxy* wnd::Object::GetProxy() const
{
	return Proxy;
}

bool wnd::Object::IsTransformDirty() const
{
	return bTransformDirty;
}
