#include "GfPcSlidePlugin.h"

#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfObj.h"

GfPcSlidePlugin::GfPcSlidePlugin()
{
}

GfPcSlidePlugin::~GfPcSlidePlugin()
{
}

bool GfPcSlidePlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	return true;
}

void GfPcSlidePlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcSlidePlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (PropertyComponent->IsNoSlide())
	{
		PropertyComponent->SetSlideSpeed(0.0f);
	}
	else if (PropertyComponent->IsLanding())
	{
		if (const GfEnvGroundInfo* GroundInfo = PropertyComponent->GetGroundInfo())
		{
			const GfPcSlideParams* SlideParams = PropertyComponent->GetSlideParams();
			mm::Vec3 GroundNormal = mm::Plane::GetNormal(GroundInfo->Plane);
			float Angle = mm::Math::RadToDeg(mm::Vec3::Angle(GroundNormal, mm::Vec3::UnitY));
			mm::Vec3 SlopeNormal = (Angle >= SlideParams->AngleMin) ? GroundNormal : mm::Vec3::UnitY;
			float GroundSpeed = 1.0f;

			if (not mm::Vec3::IsNearlyZero(GroundInfo->Force))
			{
				GroundSpeed = mm::Vec3::Length(GroundInfo->Force);
			}

			mm::Vec3 ImpartedVelocity = -mm::Vec3::UnitY * SlideParams->Gravity * GroundSpeed;
			mm::Vec3 SlideVelocity = mm::Vec3::ProjectOnPlane((PropertyComponent->GetSlideDir() * PropertyComponent->GetSlideSpeed()) + mm::Vec3::ProjectOnPlane(ImpartedVelocity, SlopeNormal) * InUpdateInfo.ElapsedGameTime, GroundNormal);

			if (mm::Vec3::IsNearlyZero(SlideVelocity))
			{
				PropertyComponent->SetSlideSpeed(0.0f);
			}
			else
			{
				float Friction = PropertyComponent->IsOnSlideGround() ? SlideParams->SlideFriction : SlideParams->Friction;
				float Damping = Friction * mm::Math::Abs(mm::Vec3::Dot(ImpartedVelocity, SlopeNormal));

				PropertyComponent->SetSlideSpeed(mm::Math::Clamp(mm::Vec3::Length(SlideVelocity) - (Damping * InUpdateInfo.ElapsedGameTime), 0.0f, SlideParams->SpeedMax));
				PropertyComponent->SetSlideDir(mm::Vec3::Normalize(SlideVelocity));
			}

			if (not mm::Vec3::IsNearlyZero(GroundInfo->Force))
			{
				PropertyComponent->SetSlideDir(mm::Vec3::Normalize(GroundInfo->Force));
			}
		}
	}
}
