#include "GfPcAttachPlugin.h"

#include "GfComBehavior.h"
#include "GfComDynamics.h"
#include "GfComPropertyPc.h"
#include "GfComTransform.h"
#include "GfEnvSensor.h"
#include "GfGameRide.h"
#include "GfObj.h"
#include "GfObjUtil.h"

GfPcAttachPlugin::GfPcAttachPlugin()
{
}

GfPcAttachPlugin::~GfPcAttachPlugin()
{
}

void GfPcAttachPlugin::OnDeactivate()
{
	Detach();
}

bool GfPcAttachPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = InBehaviorComponent;

	return true;
}

void GfPcAttachPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	Flags.Clear(GfPcAttachPluginFlag_AttachGround);
	BehaviorComponent = nullptr;
}

void GfPcAttachPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (Flags.Test(GfPcAttachPluginFlag_AttachWall))
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	const GfEnvGroundInfo* GroundInfo = PropertyComponent->GetGroundInfo();
	GfObjHandle GroundObjHandle;

	if (GroundInfo)
	{
		GroundObjHandle = GroundInfo->MapObjHandle;
	}

	if (Flags.Test(GfPcAttachPluginFlag_AttachGround))
	{
		NotifyMovement();

		if (GroundObjHandle and GroundInfo and (PropertyComponent->GetTransform().Position.Y - GroundInfo->Position.Y) < 3.0f)
		{
			if (ParentObjHandle != GroundObjHandle)
			{
				Detach();
				Attach(GroundObjHandle);
			}
		}
		else
		{
			Detach();

			Flags.Clear(GfPcAttachPluginFlag_AttachGround);
		}
	}
	else
	{
		if (GroundObjHandle and PropertyComponent->IsLanding())
		{
			Attach(GroundObjHandle);

			Flags.Set(GfPcAttachPluginFlag_AttachGround);
		}
	}
}

void GfPcAttachPlugin::Attach(GfObjHandle InParentObjHandle)
{
	GfObjUtil::Attach(InParentObjHandle, BehaviorComponent->GetObjHandle());

	ParentObjHandle = InParentObjHandle;

	if (GfObj* ParentObj = GfObjUtil::GetObj(InParentObjHandle))
	{
		if (GfComTransform* ParentTransformComponent = ParentObj->GetTransformComponent())
		{
			PrevParentTransform = ParentTransformComponent->GetSyncedTransform();
		}

		if (GfComDynamics* DynamicsComponent = BehaviorComponent->GetObj()->GetDynamicsComponent())
		{
			DynamicsComponent->SetParentMovement(fw::Transform::Identity);

			NotifyExcludeMovementRider(fw::Transform::Identity);
		}
	}
}

void GfPcAttachPlugin::Detach()
{
	if (ParentObjHandle)
	{
		GfObjUtil::Detach(ParentObjHandle, BehaviorComponent->GetObjHandle());

		ParentObjHandle = GfObjHandle();

		if (GfComDynamics* DynamicsComponent = BehaviorComponent->GetObj()->GetDynamicsComponent())
		{
			DynamicsComponent->SetParentMovement(fw::Transform::Identity);

			NotifyExcludeMovementRider(fw::Transform::Identity);
		}
	}
}

void GfPcAttachPlugin::SetWallMode(bool bInEnable)
{
	bool bWasAttach = Flags.Test(GfPcAttachPluginFlag_AttachWall);

	if (bWasAttach == bInEnable)
	{
		return;
	}

	if (bInEnable)
	{
		GfComPropertyPc* PropertyComponent = BehaviorComponent->GetObj()->GetPropertyPcComponent();
		const GfEnvSensor& EnvSensor = PropertyComponent->GetEnvSensor();

		if (EnvSensor.IsWater())
		{
			if (GfObjHandle WallObjHandle = EnvSensor.GetWallObjHandle())
			{
				Detach();
				Attach(WallObjHandle);
			}
		}

		Flags.Set(GfPcAttachPluginFlag_AttachWall);
	}
	else
	{
		Detach();

		Flags.Clear(GfPcAttachPluginFlag_AttachWall);
	}
}

void GfPcAttachPlugin::NotifyMovement()
{
	GfObj* ParentObj = GfObjUtil::GetObj(ParentObjHandle);

	if (not ParentObj)
	{
		return;
	}

	GfComTransform* ParentTransformComponent = ParentObj->GetTransformComponent();

	if (not ParentTransformComponent)
	{
		return;
	}

	GfComDynamics* DynamicsComponent = BehaviorComponent->GetObj()->GetDynamicsComponent();

	if (not DynamicsComponent)
	{
		return;
	}

	fw::Transform MovementTransform;
	fw::Transform ParentTransform = ParentTransformComponent->GetSyncedTransform();

	MovementTransform.Position = ParentTransform.Position - PrevParentTransform.Position;
	MovementTransform.Rotation = mm::Quat::Mul(ParentTransform.Rotation, mm::Quat::Invert(PrevParentTransform.Rotation));

	DynamicsComponent->SetParentMovement(MovementTransform);

	NotifyExcludeMovementRider(MovementTransform);

	PrevParentTransform = ParentTransform;
}

void GfPcAttachPlugin::NotifyExcludeMovementRider(const fw::Transform& InTransform)
{
	if (not GfGameRide::IsVehicle(BehaviorComponent->GetObj()->GetObjHandle()))
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = BehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (GfObj* RiderObj = GfObjUtil::GetObj(PropertyComponent->GetBuddyObjHandle()))
	{
		GfComPropertyPc* RiderPropertyComponent = RiderObj->GetPropertyPcComponent();

		if (RiderPropertyComponent->IsRide())
		{
			if (GfComDynamics* RiderDynamicsComponent = RiderObj->GetDynamicsComponent())
			{
				RiderDynamicsComponent->SetParentMovement(InTransform);
			}
		}
	}
}

GfObjHandle GfPcAttachPlugin::GetParentObjHandle() const
{
	return ParentObjHandle;
}
