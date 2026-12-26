#include "RotAxis.h"

#include "DataManager.h"

event::RotAxis::RotAxis()
{
}

event::RotAxis::RotAxis(event::RotAxisType InType, const mm::Vec3& InRotation)
{
	Type = InType;
	Value = InRotation;
}

event::RotAxis::RotAxis(event::RotAxisType InType, float InX, float InY, float InZ)
{
	Type = InType;
	Value = mm::Vec3(InX, InY, InZ);
}

mm::Vec3 event::RotAxis::CalcRot(const mm::Vec3& InPosition) const
{
	return event::DataManager::Get().AxisToRotation(Type, Value, InPosition);
}

event::RotAxisType event::RotAxis::GetType() const
{
	return Type;
}

mm::Vec3 event::RotAxis::GetValue() const
{
	return Value;
}
