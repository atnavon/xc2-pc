#pragma once

#include "btl.h"

#include "gf/GfSingleton.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(btl)

enum BladeChangeType : uint8
{
	BladeChangeType_Normal,
	BladeChangeType_Grail,
	BladeChangeType_ForceHikari,
	BladeChangeType_AwakeningEndBattle,
	BladeChangeType_AwakeningEndField,
	BladeChangeType_AwakeningEndReset,
	BladeChangeType_Tora,
	BladeChangeType_Momo,
	BladeChangeType_INVALID = UINT8_MAX,
};

struct BladeChangeProc
{
	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandle;
	GfObjHandle NewBladeObjHandle;
	GfObjHandle MomoObjHandle;
	uint32 SlotIndex = NO_INDEX;
	uint32 BladeId = 0;
	fw::EffectHandle EffectHandle;
	float Elapsed = 0.0f;
	uint8 State = 0;
	btl::BladeChangeType Type = btl::BladeChangeType_Normal;
	bool bFinish = false;
	bool bCanInterrupt = false;
	bool bUseCooldown = false;
	bool bSkipFade = false;
	bool bDriverEnd = false;
	bool bBladeEnd = false;
	float CoolRatio = 0.0f;
};

class BladeChangeManager : public GfSingleton<btl::BladeChangeManager>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static bool UpdateProc(btl::BladeChangeProc& InProc, float InDeltaTime);
	static bool UpdateHomuraChangeProc(btl::BladeChangeProc& InProc, float InDeltaTime);
	static bool UpdateForceHikariProc(btl::BladeChangeProc& InProc, float InDeltaTime);
	static void UpdateEffect(btl::BladeChangeProc& InProc);
	static void AppearBuff(btl::BladeChangeType InChangeType, btl::Character* InDriverCharacter, btl::Character* InBladeCharacter);
	static bool IsRegister(GfObjHandle InObjHandle);
	static bool IsReceiveLater(GfObjHandle InObjHandle);
	static bool StartBladeChange(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle, uint32 InSlotIndex, btl::BladeChangeType InType, bool bInUseCooldown, GfObjHandle InMomoObjHandle = GfObjHandle());
	static void FinishBladeChange(GfObjHandle InObjHandle);
	static btl::BladeChangeProc* FindProc(GfObjHandle InObjHandle);
	static bool IsDisableCancel(GfObjHandle InObjHandle = GfObjHandle());
	static bool IsEnableFieldDead(GfObjHandle InObjHandle);
	static bool IsProcPneuma();
	static bool IsProcPneumaEnd();
	static btl::BladeChangeType GetBladeChangeType(GfObjHandle InObjHandle);
	static uint32 GetBladeChangeSlot(GfObjHandle InObjHandle);
	static uint32 GetBladeId(GfObjHandle InObjHandle);

	BladeChangeManager();
	virtual ~BladeChangeManager() override;

private:
	mm::InlineVector<btl::BladeChangeProc, 10> Procs;
};

MM_NAMESPACE_END()
