#pragma once

#include "gf.h"

#include "GfPlayerCamera.h"
#include "IGfEvent.h"

#include "fw/CameraTarget.h"
#include "fw/Transform.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

class GfPlayerCameraTarget : public fw::CameraTarget, public IGfEvent, public mm::PtrSingleton<GfPlayerCameraTarget>
{
public:
	MM_RTTI_CHILD(GfPlayerCameraTarget, fw::CameraTarget);

	static GfPlayerCameraTarget* Create();

	GfPlayerCameraTarget();
	virtual ~GfPlayerCameraTarget() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void RequestResetCamera() override;
	virtual void IGfEvent_PartyMembersOk(bool bInOk) override;
	void WriteTargetInfo();
	void SetObjHandle(GfObjHandle InObjHandle);
	GfObjHandle GetObjHandle() const;
	const fw::Transform& GetTransform() const;

private:
	fw::Transform Transform;
	GfObjHandle ObjHandle;
	bool bWall = false;
	bool bBigJump = false;
	bool bAir = false;
	bool bGround = false;
	bool bWater = false;
	bool bAttach = false;
	float GroundHeight = 0.0f;
	float WaterHeight = 0.0f;
	mm::Vec3 GroundNormal = mm::Vec3::UnitY;
	mm::Vec3 WallNormal = mm::Vec3::UnitZ;
	bool bPartyMemberOk = true;
	bool bResetCamera = false;
	GfPlayerCameraControlType ControlType = GfPlayerCameraControlType_Field;

	friend class GfPlayerCamera;
};

MM_NAMESPACE_END()
