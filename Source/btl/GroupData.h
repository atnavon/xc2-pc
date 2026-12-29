#pragma once

#include "btl.h"

#include "GroupBladeData.h"

MM_NAMESPACE(btl)

enum GroupFlag : uint8
{
	GroupFlag_ArtsEnable,
	GroupFlag_NeedArtsPermit,
	GroupFlag_ArtsPermit,
	GroupFlag_ArtsExec,
	GroupFlag_ElementalComboEnableStart,
	GroupFlag_ElementalComboTalk,
	GroupFlag_MapSupportArtsEnable,
	GroupFlag_Dummy,
	GroupFlag_KizunaLink,
	GroupFlag_ElementalComboDirector,
	GroupFlag_BladeChange,
	GroupFlag_KizunaUpdate,
	GroupFlag_Active,
	GroupFlag_COUNT,
};

MM_ENUM_BITMAP(GroupFlag, GroupFlags);

struct GroupDataUpdateParams
{
	btl::CharacterHandle DriverHandle;
	btl::CharacterHandle BladeHandle;
	float DeltaTime = 0.0f;
	float MapAttackRev = 1.0f;
	float MapDefenseRev = 1.0f;
	uint16 MapKizunaMax = 0;
	uint8 BladeArtsSlotMax = 4;
	bool bEnableSupportArts = true;
	bool bProgressCoolTime = false;
	bool bProgressKizuna = false;
	bool bDead = false;
	bool bLockKizuna = false;
};

class GroupData : public mm::NoCopy
{
public:
	GroupData();
	~GroupData();
	void Initialize(uint32 InIndex);
	void Update(const btl::GroupDataUpdateParams& InParams);
	void Reset(GfObjHandle InObjHandle);
	void SetBuddyBladeIndex(uint32 InIndex);
	void SetArtsEnable(uint32 InSlotIndex, bool bInEnable);
	void SetNeedArtsPermit(bool bInEnable);
	void SetArtsPermit();
	void SetArtsExec();
	void SetKizunaLink(bool bInEnable);
	void SetElementalComboDirector(bool bInEnable);
	void SetElementalCombo(uint32 InId, uint32 InStage, bool bInEnableStart);
	void SetElementalComboTalk();
	void SetDummy(bool bInEnable);
	void SetBladeChange();
	void AddBladeChangeCount();
	void ResetArtsPermit();
	void ProgressCoolTime(float InDeltaTime);
	void FinishCoolTime();
	void SyncHomuraData(uint32 InBladeSlot, uint32 InHomuraSlot);
	void SyncMomoData(uint32 InBladeSlot, uint32 InOtherBladeSlot);
	GfObjHandle GetObjHandle() const;
	uint32 GetBuddyBladeIndex() const;
	uint32 GetArtsSlotIndex() const;
	uint32 GetElementalComboId() const;
	uint32 GetElementalComboStage() const;
	bool IsActive() const;
	bool IsPlayer() const;
	bool IsArtsEnable() const;
	bool IsNeedArtsPermit() const;
	bool IsArtsPermit() const;
	bool IsArtsExec() const;
	bool IsElementalComboEnableStart() const;
	bool IsElementalComboTalk() const;
	bool IsMapNoSupportArts() const;
	bool IsKizunaLink() const;
	bool IsDummy() const;
	bool IsElementalComboDirector() const;
	btl::GroupBladeData& GetBlade(uint32 InIndex = NO_INDEX);
	float GetMapAttackRev() const;
	float GetMapDefenseRev() const;
	float GetBuddyBladeElapsed() const;
	uint32 GetBladeChangeCount() const;
	uint32 GetBladeArtsSlotMax() const;

private:
	btl::GroupFlags Flags;
	GfObjHandle ObjHandle;
	uint8 Index = NO_INDEX;
	uint8 BuddyBladeIndex = NO_INDEX;
	uint8 ArtsSlotIndex = NO_INDEX;
	uint8 BladeArtsSlotMax = 4;
	uint16 ElementalComboId = 0;
	uint8 ElementalComboStage = 0;
	uint16 BladeChangeCount = 0;
	btl::GroupBladeData Blades[GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO];
	float RecastRate[btl::REGULAR_ARTS_SLOT_MAX] = {};
	float BuddyBladeElapsed = 0.0f;
	float MapAttackRev = 1.0f;
	float MapDefenseRev = 1.0f;
};

MM_NAMESPACE_END()
