#include "GfPcColiVelocityPlugin.h"

#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfObj.h"

GfPcColiVelocityPlugin::GfPcColiVelocityPlugin()
{
}

GfPcColiVelocityPlugin::~GfPcColiVelocityPlugin()
{
}

void GfPcColiVelocityPlugin::OnActivate()
{
	bLanding = true;
}

bool GfPcColiVelocityPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	return true;
}

void GfPcColiVelocityPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcColiVelocityPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	const GfEnvGroundInfo* GroundInfo = PropertyComponent->GetGroundInfo();

	if (PropertyComponent->IsLanding())
	{
		if (GroundInfo and not PropertyComponent->IsOnSlideGround())
		{
			PropertyComponent->SetCollisionVelocity(GroundInfo->Force);
		}
		else
		{
			PropertyComponent->SetCollisionVelocity(mm::Vec3::Zero);
		}

		bLanding = true;
	}
	else
	{
		const GfPcMoveParams* MoveParams = PropertyComponent->GetMoveParams();
		float Speed = mm::Vec3::Length(PropertyComponent->GetCollisionVelocity());

		if (bLanding
			and GroundInfo
			and mm::Plane::Distance(GroundInfo->Plane, PropertyComponent->GetTransform().Position) <= 2.0f
			and mm::Vec3::IsNearlyZero(GroundInfo->Force))
		{
			Speed = mm::Math::Min(Speed, MoveParams->CollisionVelocityLaunchMax);
		}

		Speed = mm::Math::Max(Speed - (MoveParams->CollisionVelocityDamping * InUpdateInfo.ElapsedGameTime), 0.0f);

		PropertyComponent->SetCollisionVelocity(mm::Vec3::Normalize(PropertyComponent->GetCollisionVelocity()) * Speed);

		bLanding = false;
	}
}
