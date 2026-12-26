#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"

MM_NAMESPACE(gf)

class GfGamePlayerCamera : public IGfEvent, public GfSingleton<GfGamePlayerCamera>
{
public:
	static void ResetCamera();
	static void ResetCameraLoad();
	static void ResetCameraClimb(float InDuration);
	static void ResetCameraBattleWarp();
	static void ResetCameraForSceneJump();
	static void RequestResetCamera();
	static void SetTargetPlayer(GfObjHandle InObjHandle);
	static void SetTargetObj(GfObjHandle InObjHandle);
	static float GetYaw();
	static float GetPitch();
	static float GetDistance();
	static float GetHeight();
	static uint8 GetSide();
	static bool IsManual();
	static GfObjHandle GetTargetPlayer();

	GfGamePlayerCamera();
	virtual ~GfGamePlayerCamera() override;
	virtual void IGfEvent_PartyMembersOk(bool bInOk) override;

private:
	mm::Ref<GfPlayerCamera> Camera;
	mm::Ref<GfPlayerCameraTarget> CameraTarget;
};

MM_NAMESPACE_END()
