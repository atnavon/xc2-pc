#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

struct BladeArtsProc
{
	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandle;
	GfObjHandle TargetObjHandle;
	uint32 SlotIndex = NO_INDEX;
	uint8 State = 0;
	btl::ButtonChallengeHandle ButtonChallengeHandle;
	bool bChainAttackBladeChange = false;
};

class BladeArtsManager : public GfSingleton<btl::BladeArtsManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static bool UpdateProc(btl::BladeArtsProc& InProc);
	static void NotifyMapChange();
	static bool Register(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle, GfObjHandle InTargetObjHandle, uint32 InSlotIndex, bool bInChainAttack, bool bInChainAttackBladeChange);
	static bool NotifyProgress(GfObjHandle InObjHandle);
	static void FinishBladeArts(GfObjHandle InObjHandle);
	static void StartButtonChallenge(GfObjHandle InObjHandle);
	static btl::BladeArtsProc* FindProc(GfObjHandle InObjHandle);
	static GfObjHandle GetTargetObjHandle(GfObjHandle InObjHandle);
	static btl::ButtonChallengeHandle GetButtonChallengeHandle(GfObjHandle InObjHandle);
	static bool IsProc();
	static bool IsRegister(GfObjHandle InObjHandle);
	static bool IsBladeStart(GfObjHandle InObjHandle);
	static bool IsBladeAttack(GfObjHandle InObjHandle);

	BladeArtsManager();
	virtual ~BladeArtsManager() override;

private:
	mm::InlineVector<btl::BladeArtsProc, 10> Procs;
};

MM_NAMESPACE_END()
