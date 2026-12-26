#include "LocalWind.h"

wnd::LocalWind::LocalWind(mm::MemHandle InMemHandle, const wnd::LocalWindParams& InParams)
	: wnd::Object(InMemHandle, wnd::ObjectType_LocalWind, InParams)
{
	Power = InParams.Power;
	DistanceMin = InParams.DistanceMin;
	DistanceMax = InParams.DistanceMax;
}

wnd::LocalWind::~LocalWind()
{
}

void wnd::LocalWind::SetPower(float InPower)
{
	Power = InPower;
}

mm::Vec3 wnd::LocalWind::CalcWindForce(const mm::Vec3& InPosition) const
{
	mm::Vec3 Vector = InPosition - Transform.Position;
	float DistanceAlpha = 1.0f - mm::Math::Sat(mm::Math::Alpha(mm::Vec3::Length(Vector), DistanceMin, DistanceMax));

	return mm::Vec3::Normalize(Vector) * Power * DistanceAlpha;
}
