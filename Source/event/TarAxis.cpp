#include "TarAxis.h"

#include "DataManager.h"

event::TarAxis::TarAxis()
{
}

event::TarAxis::TarAxis(event::TarAxisType InType, const mm::Vec3& InTarget)
{
	Type = InType;
	Value = InTarget;
}

event::TarAxis::TarAxis(event::TarAxisType InType, float InX, float InY, float InZ)
{
	Type = InType;
	Value = mm::Vec3(InX, InY, InZ);
}

mm::Vec3 event::TarAxis::CalcTar(const mm::Vec3& InPosition) const
{
	return event::DataManager::Get().AxisToTarget(Type, Value, InPosition);
}

event::TarAxisType event::TarAxis::GetType() const
{
	return Type;
}

mm::Vec3 event::TarAxis::GetValue() const
{
	return Value;
}
