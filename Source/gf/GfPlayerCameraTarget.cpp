#include "GfPlayerCameraTarget.h"

#include "GfComProperty.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGamePlayerCamera.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjProperty.h"
#include "GfObjPropertyPc.h"
#include "GfObjUtil.h"

GfPlayerCameraTarget* GfPlayerCameraTarget::Create()
{
	return mm::New<GfPlayerCameraTarget>(MM_TAG_ALLOC(GfMem_Program));
}

GfPlayerCameraTarget::GfPlayerCameraTarget()
	: fw::CameraTarget(GfMem_Program)
{
	WriteTargetInfo();

	GfEventManager::AddListener(this);
}

GfPlayerCameraTarget::~GfPlayerCameraTarget()
{
	GfEventManager::RemoveListener(this);
}

void GfPlayerCameraTarget::Update(const fw::UpdateInfo& InUpdateInfo)
{
	WriteTargetInfo();

	if (bResetCamera)
	{
		GfGamePlayerCamera::ResetCamera();

		bResetCamera = false;
	}
}

void GfPlayerCameraTarget::RequestResetCamera()
{
	bResetCamera = true;
}

void GfPlayerCameraTarget::IGfEvent_PartyMembersOk(bool bInOk)
{
	bPartyMemberOk = bInOk;
}

void GfPlayerCameraTarget::WriteTargetInfo()
{
	if (not bPartyMemberOk)
	{
		ObjHandle = GfObjHandle();

		return;
	}

	GfObjHandle TargetObjHandle = ObjHandle;

	if (not TargetObjHandle)
	{
		TargetObjHandle = GfGameManager::GetControlMover();
	}

	if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(TargetObjHandle))
	{
		Transform = ObjPropertyPc->Transform;
		bWall = ObjPropertyPc->State == GfPropertyPcState_Wall;
		bBigJump = (ObjPropertyPc->State == GfPropertyPcState_SpecialAction) and not ObjPropertyPc->bLanding;
		bAir = ObjPropertyPc->State == GfPropertyPcState_Air;
		bAttach = ObjPropertyPc->AttachParentObjHandle != GfObjHandle();
		WallNormal = mm::Plane::GetNormal(ObjPropertyPc->WallPlane);
	}

	if (GfObj* Obj = GfObjUtil::GetObj(TargetObjHandle))
	{
		if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
		{
			if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
			{
				bGround = false;
				bWater = false;
				GroundNormal = mm::Vec3::UnitY;

				if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
				{
					GroundHeight = EnvProperty->Water.Height - 1.0f;
					GroundNormal = mm::Plane::GetNormal(EnvProperty->Water.Plane);
					WaterHeight = EnvProperty->Water.Height;
					bGround = true;
					bWater = true;
				}

				if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Ground))
				{
					if (bWater)
					{
						if (GroundHeight < EnvProperty->Ground[GfEnvGroundType_Root].Position.Y)
						{
							GroundHeight = EnvProperty->Ground[GfEnvGroundType_Root].Position.Y;
							GroundNormal = mm::Plane::GetNormal(EnvProperty->Ground[GfEnvGroundType_Root].Plane);
						}
					}
					else
					{
						GroundHeight = EnvProperty->Ground[GfEnvGroundType_Root].Position.Y;
						GroundNormal = mm::Plane::GetNormal(EnvProperty->Ground[GfEnvGroundType_Root].Plane);
						bGround = true;
					}
				}
			}
		}

		switch (GfMountManager::GetMountType(TargetObjHandle, GfObjMountSlot_Weapon))
		{
			case GfObjMountType_None:
			case GfObjMountType_Out:
			case GfObjMountType_Blade:
				ControlType = GfPlayerCameraControlType_Battle;
				break;
			default:
				ControlType = GfPlayerCameraControlType_Field;
				break;
		}
	}
}

void GfPlayerCameraTarget::SetObjHandle(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;
}

GfObjHandle GfPlayerCameraTarget::GetObjHandle() const
{
	return ObjHandle;
}

const fw::Transform& GfPlayerCameraTarget::GetTransform() const
{
	return Transform;
}
