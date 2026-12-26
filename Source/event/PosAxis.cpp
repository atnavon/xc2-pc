#include "PosAxis.h"

#include "DataManager.h"

event::PosAxis::PosAxis()
{
}

event::PosAxis::PosAxis(event::PosAxisType InType, const mm::Vec3& InPosition)
{
	Type = InType;
	Value = InPosition;
}

event::PosAxis::PosAxis(event::PosAxisType InType, float InX, float InY, float InZ)
{
	Type = InType;
	Value = mm::Vec3(InX, InY, InZ);
}

mm::Vec3 event::PosAxis::CalcPos() const
{
	return event::DataManager::Get().AxisToPosition(Type, Value);
}

event::PosAxisType event::PosAxis::GetType() const
{
	return Type;
}

mm::Vec3 event::PosAxis::GetValue() const
{
	return Value;
}
