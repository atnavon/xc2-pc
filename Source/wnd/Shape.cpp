#include "Shape.h"

wnd::Shape::Shape(mm::MemHandle InMemHandle, wnd::ShapeType InType)
	: mm::RefObj(InMemHandle)
{
	Type = InType;
}

wnd::Shape::~Shape()
{
}

wnd::ShapeType wnd::Shape::GetType() const
{
	return Type;
}
