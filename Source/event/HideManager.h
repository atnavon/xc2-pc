#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum HideGroup : uint8
{
	HideGroup_Driver,
	HideGroup_DriverWeapon,
	HideGroup_Blade,
	HideGroup_Enemy,
	HideGroup_EnemyWeapon,
	HideGroup_Npc,
	HideGroup_Mob,
	HideGroup_FieldObj,
	HideGroup_Map,
	HideGroup_Collection,
	HideGroup_Salvage,
	HideGroup_Precious,
	HideGroup_TreasureBox,
	HideGroup_Jump,
	HideGroup_Warp,
	HideGroup_DmgEffect,
	HideGroup_DmgSound,
	HideGroup_Grave,
	HideGroup_COUNT,
};

enum HideManagerFlag : uint8
{
	HideManagerFlag_GroupHide,
	HideManagerFlag_ListHide,
	HideManagerFlag_COUNT,
};

MM_ENUM_BITMAP(HideManagerFlag, HideManagerFlags);

class HideManager : public event::IManager, public mm::Singleton<event::HideManager>
{
public:
	HideManager();
	virtual ~HideManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void ResetObjects();
	void DefineGroup(uint32 InBitmap);
	void HideGroup(bool bInHide);
	void DefineList(const uint32* InNpcIds, uint32 InNpcCount, const uint32* InEnemyIds, uint32 InEnemyCount);
	void HideList(bool bInHide);
	void HideObj(event::HideObjType InType, uint32 InId, bool bInHide);
	event::HideObj* SearchObj(event::HideObjType InType, uint32 InId);
	uint32 GetGroupBitmap() const;

private:
	event::HideManagerFlags Flags;
	uint32 GroupBitmap = 0;
	mm::InlineVector<event::HideObj*, 64> Objects;
	mm::InlineVector<uint32, 1024> NpcIds;
	mm::InlineVector<uint32, 1024> EnemyIds;
};

MM_NAMESPACE_END()
