#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfObjListener.h"

MM_NAMESPACE(gf)

enum GfPartyListType : uint32
{
	GfPartyListType_Formation,
	GfPartyListType_Reserve,
	GfPartyListType_All,
	GfPartyListType_MercAvailable,
	GfPartyListType_MercInUse,
	GfPartyListType_Unuse,
	GfPartyListType_Accessory,
};

enum GfPartyObjState : uint8
{
	GfPartyObjState_None,
	GfPartyObjState_NotOk,
	GfPartyObjState_Ok,
};

struct GfPartyCreateParams
{
	float LeaderHealth = 1.0f;
	bool bPosition = false;
	mm::Vec3 Position = mm::Vec3::Zero;
	float Rotation = 0.0f;
};

struct GfGamePartyActiveMemberInfo
{
	GfObjHandle DriverObjHandle;
	GfObjHandle BladeObjHandles[GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE];
	GfObjHandle TrinityBladeObjHandle;
	uint32 BattleStartBladeSlot = NO_INDEX;
	GfPartyObjState ObjState = GfPartyObjState_None;
	mm::Ref<GfStatusProperty> StatusProperty;
};

class GfGameParty : public GfSingleton<GfGameParty>, public IGfObjListener
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_GameObjEnter(GfObjHandle InObjHandle);
	static void Event_GameObjLeave(GfObjHandle InObjHandle);
	static void Event_PartyMemberOk(bool bInOk, uint32 InPartyIndex);
	static void Event_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex);
	static bool IsExistDestroyObj();
	static bool IsReadyObj();
	static bool IsPartyMemberInGameObj();
	static bool IsMemberEmpty();
	static bool IsExistMismatchScenarioMask(uint32 InPartyIndex = NO_INDEX);
	static void RecalcHierarchy();
	static void SetupNewGameParty();
	static void SetupParty(const GfPartySetupParams& InParams);
	static void CreateParty(const GfPartyCreateParams& InParams);
	static void DestroyParty(mm::InlineVector<GfObjHandle, 32>& OutObjHandles);
	static void SetupBattleStartBladeSlot(uint32 InPartyIndex);
	static void ResetBattleStartBladeSlot(uint32 InPartyIndex);
	static void CreateStatusProperty(uint32 InPartyIndex, uint32 InHpMax, uint32 InHp);
	static void RefreshPartyMemberPosition();
	static void ApplyPartyMemberPosition(const GfPartyPositionInfo& InPositionInfo);
	static void ApplyPartyMemberPosition(GfObjHandle InObjHandle, const GfPartyPositionInfo& InPositionInfo);
	static void JudgeRandomTalkWarp();
	static uint32 GetPartyIndex(GfObjHandle InObjHandle);
	static uint32 GetPartyIndex(GfObjType InObjType, uint32 InObjId);
	static uint32 GetDriverPartyIndex(uint32 InDriverId);
	static uint32 GetDriverId(uint32 InPartyIndex);
	static uint32 GetBladeId(uint32 InPartyIndex, uint32 InBladeSlot = NO_INDEX);
	static uint32 GetActiveBladeSlot(uint32 InPartyIndex, uint32 InBladeSlot = NO_INDEX);
	static uint32 GetHierarchyMax();
	static uint32 GetHierarchyByHandle(GfObjHandle InObjHandle);
	static GfObjHandle GetHandleByHierarchy(uint32 InHierarchy);
	static GfObjHandle GetHandleMover(uint32 InPartyIndex);
	static GfObjHandle GetHandleDriver(uint32 InPartyIndex);
	static GfObjHandle GetHandleDriverById(uint32 InDriverId);
	static GfObjHandle GetHandleBladeById(uint32 InBladeId);
	static GfObjHandle GetHandleBlade(uint32 InPartyIndex, uint32 InBladeSlot = NO_INDEX, bool bInMomoCurrent = true);
	static GfAppendHandles* GetWeaponAppendHandles(uint32 InPartyIndex, uint32 InBladeSlot = NO_INDEX, bool bInMomoCurrent = true);
	static GfStatusProperty* GetStatusProperty(uint32 InPartyIndex);
	static GfObjHandle GetLeader();
	static uint32 GetPartyMemberCount();
	static uint32 GetDriverCount();
	static uint32 GetBattleStartBladeSlot(uint32 InPartyIndex);
	static GfComTransform* GetLeaderTransform();
	static GfPartyInfo GetCurrentPartyInfo();
	static GfPartyDriverInfo GetCurrentPartyDriverInfo();
	static GfPartyPositionInfo GetCurrentPartyPosition();
	static void SetPartyGauge(uint32 InValue);
	static uint32 GetPartyGauge();

	GfGameParty();
	virtual ~GfGameParty() override;
	virtual void IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType) override;
	void AddObjHandle(GfObjHandle InObjHandle, GfObjType InObjType);
	void RemoveObjHandle(GfObjHandle InObjHandle);
	void CreatedObject(GfObjHandle InObjHandle);
	void DestroyedObject(GfObjHandle InObjHandle);
	void UpdatePartyObjReady();
	void CheckPartyObjReady();
	void SetPartyObjState(uint32 InPartyIndex, GfPartyObjState InState);
	void SetPartyStateForObjDestroy(GfObjHandle InObjHandle);
	bool IsReadyAllObjDisplay(bool bInRequireLeader);

private:
	bool bObjNotReady = false;
	uint32 ObjReadyFrameCounter = 0;
	GfGamePartyActiveMemberInfo Members[GF_PARTY_ACTIVE_MAX];
	GfObjHandle PartyLeaderObjHandle;
};

MM_NAMESPACE_END()
