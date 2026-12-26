#include "WindImpulse.h"

#include "WindManager.h"

#include "wnd/LocalWind.h"
#include "wnd/SphereShape.h"

fw::WindImpulse::WindImpulse(mm::MemHandle InMemHandle, const mm::Vec3& InPosition, float InDistanceMax, float InDistanceMin, float InPower, float InDuration)
	: mm::RefObj(InMemHandle)
{
	Duration = InDuration;
	Power = InPower;

	wnd::SphereShape* Shape = mm::New<wnd::SphereShape>(MM_TAG_ALLOC(InMemHandle), InMemHandle, InDistanceMax);

	wnd::Transform Transform;

	Transform.Position = InPosition;
	Transform.Rotation = mm::Quat::Identity;

	wnd::LocalWindParams LocalWindParams;

	LocalWindParams.Shape = Shape;
	LocalWindParams.Transform = &Transform;
	LocalWindParams.Filter = wnd::ObjectFilter_Dynamic;
	LocalWindParams.Power = InPower;
	LocalWindParams.DistanceMin = InDistanceMin;
	LocalWindParams.DistanceMax = InDistanceMax;

	LocalWind <<= mm::New<wnd::LocalWind>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, LocalWindParams);

	if (fw::WindManager* WindManager = fw::WindManager::GetPtr())
	{
		WindManager->AddImpulse(this);
	}

	mm::SafeRelease(Shape);
}

fw::WindImpulse::~WindImpulse()
{
	if (fw::WindManager* WindManager = fw::WindManager::GetPtr())
	{
		WindManager->RemoveImpulse(this);
	}
}

bool fw::WindImpulse::Update(const fw::UpdateInfo& InUpdateInfo)
{
	Elapsed += InUpdateInfo.ElapsedGameTime;

	if (LocalWind)
	{
		LocalWind->SetPower(Power * (1.0f - mm::Math::Sat(Elapsed / Duration)));
	}

	return Elapsed < Duration;
}

wnd::LocalWind* fw::WindImpulse::GetLocalWind() const
{
	return LocalWind;
}
