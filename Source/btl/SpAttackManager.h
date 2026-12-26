#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

struct SpAttackProc
{
	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandle;
	GfObjHandle TargetObjHandle;
	uint32 ArtsSlotIndex = NO_INDEX;
	uint16 DriverArtsId = 0;
	uint16 BladeArtsId = 0;
	btl::AttackHandle AttackHandle;
	btl::SlowHandle SlowHandle;
	bool bActMirror = false;
	bool bDirector = false;
	bool bUpdateAttack = false;
	bool bLastAttackDriver = false;
	bool bTrinityBladeDisp = false;
	bool bMirrorReady = false;
	bool bMirrorTrinityReady = false;
	float TimeoutElapsed = 0.0f;
	uint8 State = 0;
	uint8 MovieState = 0;
	uint8 SlowIndex = 0;
	uint8 DriverVoId = 0;
	uint8 DriverVoIndex = 0;
	uint8 BladeVoId = 0;
	uint8 BladeVoIndex = 0;
	uint8 MovieAnimationIndex = 0;
	uint8 MovieAnimationFrame = 0;
	GfVoiceHandle DriverVoHandle;
	GfVoiceHandle BladeVoHandle;
	GfVoiceHandle TrinityBladeVoHandle;
	GfArtsMovie* ArtsMovie = nullptr;
	GfTrinityAttack* TrinityAttack = nullptr;
};

class SpAttackManager : public GfSingleton<btl::SpAttackManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static bool UpdateMirrorProc(btl::SpAttackProc& InProc, const fw::UpdateInfo& InUpdateInfo);
	static bool UpdateSeparateProc(btl::SpAttackProc& InProc, const fw::UpdateInfo& InUpdateInfo);
	static bool UpdateMovieProc(btl::SpAttackProc& InProc);
	static void UpdateVoiceProc(btl::SpAttackProc& InProc);
	static void UpdateSlowProc(btl::SpAttackProc& InProc, bool bInEnd);
	static void ClearProc(btl::SpAttackProc& InProc);
	static void NotifyMapChange();
	static bool Register(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle, GfObjHandle InTargetObjHandle, bool bInActMirror);
	static void NotifyProgress(GfObjHandle InObjHandle, uint32 InParam);
	static void FinishUpdateAttackData(GfObjHandle InObjHandle);
	static void DeleteCamera(bool bInFadeOut);
	static btl::SpAttackProc* FindProc(GfObjHandle InObjHandle);
	static GfObjHandle GetTargetObjHandle(GfObjHandle InObjHandle);
	static uint32 GetArtsSlotIndex(GfObjHandle InObjHandle);
	static bool IsRegister(GfObjHandle InObjHandle);
	static bool IsLastAttackDriver(GfObjHandle InObjHandle);
	static bool IsTarget(GfObjHandle InObjHandle);
	static bool IsProc();
	static bool IsCameraProc();
	static bool IsMovie();
	static bool IsDispTrinityBlade();

	SpAttackManager();
	virtual ~SpAttackManager() override;

private:
	mm::InlineVector<btl::SpAttackProc, 5> Procs;
	mm::Ref<GfGimmickCamera> Camera;
	float CameraWaitElapsed = 0.0f;
	float CameraEndFade = 0.0f;
	GfObjHandle CameraObjHandles[3];
};

MM_NAMESPACE_END()
