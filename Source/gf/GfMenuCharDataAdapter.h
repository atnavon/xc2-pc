#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfObjCommon.h"
#include "IGfMenuCharDataAdapter.h"
#include "IGfMenuGameObjAdapter.h"
#include "IGfMenuPartyBladeAdapter.h"
#include "IGfMenuPartyDriverAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuCharDataAdapterMode : uint32
{
	GfMenuCharDataAdapterMode_Num_MaxHp,
	GfMenuCharDataAdapterMode_Num_Level,
	GfMenuCharDataAdapterMode_Text_Name,
	GfMenuCharDataAdapterMode_Img_FaceIcon,
	GfMenuCharDataAdapterMode_Num_PhysDef,
	GfMenuCharDataAdapterMode_Num_EtherDef,
	GfMenuCharDataAdapterMode_Num_Guard,
	GfMenuCharDataAdapterMode_Num_AutoAttackDmg,
	GfMenuCharDataAdapterMode_Num_Critical,
	GfMenuCharDataAdapterMode_Img_HobbyIcon,
	GfMenuCharDataAdapterMode_Text_FavoriteItemName,
	GfMenuCharDataAdapterMode_Img_FavoriteItemIcon,
	GfMenuCharDataAdapterMode_Num_Strength,
	GfMenuCharDataAdapterMode_Num_Ether,
	GfMenuCharDataAdapterMode_Num_Dexterity,
	GfMenuCharDataAdapterMode_Num_Agility,
	GfMenuCharDataAdapterMode_Num_Luck,
	GfMenuCharDataAdapterMode_Text_AttrName,
	GfMenuCharDataAdapterMode_Num_DriverExp,
	GfMenuCharDataAdapterMode_Num_DriverExpNext,
	GfMenuCharDataAdapterMode_Num_DriverExpBonus,
	GfMenuCharDataAdapterMode_Num_DriverExpProgress,
	GfMenuCharDataAdapterMode_Num_DriverExpProgressBonus,
	GfMenuCharDataAdapterMode_Disp_DriverLevelUpEnable,
	GfMenuCharDataAdapterMode_Num_DriverWeaponPoints,
	GfMenuCharDataAdapterMode_Num_DriverSkillPoints,
	GfMenuCharDataAdapterMode_Img_DriverEquipBladeFace,
	GfMenuCharDataAdapterMode_Img_DriverBustup,
	GfMenuCharDataAdapterMode_Num_DriverKizunaRingOpen,
	GfMenuCharDataAdapterMode_Num_DriverKizunaRingMax,
	GfMenuCharDataAdapterMode_Num_DriverIdeaPoints,
	GfMenuCharDataAdapterMode_Num_DriverIdeaLevel,
	GfMenuCharDataAdapterMode_Num_DriverExpNextVirtual,
	GfMenuCharDataAdapterMode_Text_DriverClassName,
	GfMenuCharDataAdapterMode_Text_DriverClassBuffName,
	GfMenuCharDataAdapterMode_Num_DriverClassBuffValue,
	GfMenuCharDataAdapterMode_Num_DriverClassBuffLevel,
	GfMenuCharDataAdapterMode_Img_DriverBattleFace,
	GfMenuCharDataAdapterMode_Img_BladeWeaponIcon,
	GfMenuCharDataAdapterMode_Img_BladeAttrIcon,
	GfMenuCharDataAdapterMode_Text_BladeArtsName,
	GfMenuCharDataAdapterMode_Text_BladeArtsDesc,
	GfMenuCharDataAdapterMode_Text_BladeSupportArtsName,
	GfMenuCharDataAdapterMode_Text_BladeSupportArtsDesc,
	GfMenuCharDataAdapterMode_Text_BladeFieldSkillName,
	GfMenuCharDataAdapterMode_Text_BladeFieldSkillDesc,
	GfMenuCharDataAdapterMode_Num_BladeFieldSkillLevel,
	GfMenuCharDataAdapterMode_Text_BladeSkillName,
	GfMenuCharDataAdapterMode_Text_BladeSkillDesc,
	GfMenuCharDataAdapterMode_Num_BladeSkillLevel,
	GfMenuCharDataAdapterMode_Img_BladeBustup,
	GfMenuCharDataAdapterMode_Num_BladePower,
	GfMenuCharDataAdapterMode_Num_BladeAttr,
	GfMenuCharDataAdapterMode_Col_BladeAttrColor,
	GfMenuCharDataAdapterMode_Text_BladeDriverName,
	GfMenuCharDataAdapterMode_Img_BladeDriverFace,
	GfMenuCharDataAdapterMode_Text_BladeWeaponTypeName,
	GfMenuCharDataAdapterMode_Text_BladeGender,
	GfMenuCharDataAdapterMode_Text_BladeRoleName,
	GfMenuCharDataAdapterMode_Img_BladeRoleIcon,
	GfMenuCharDataAdapterMode_Num_BladeIdeaPoints,
	GfMenuCharDataAdapterMode_Num_BladeIdeaLevel,
	GfMenuCharDataAdapterMode_Num_BladeRecastLevel,
	GfMenuCharDataAdapterMode_Img_BladeBattleSkillIcon,
	GfMenuCharDataAdapterMode_Num_BladeBattleSkillLevel,
	GfMenuCharDataAdapterMode_Col_BladeSelectable,
	GfMenuCharDataAdapterMode_Text_BladeTrust,
	GfMenuCharDataAdapterMode_Num_BladeKizunaRingOpen,
	GfMenuCharDataAdapterMode_Num_BladeKizunaRingMax,
	GfMenuCharDataAdapterMode_Text_BladeCorrectiveTypeName,
	GfMenuCharDataAdapterMode_Num_BladeCorrectiveValue,
	GfMenuCharDataAdapterMode_Disp_BladeInMercenary,
	GfMenuCharDataAdapterMode_Img_BladeRank,
	GfMenuCharDataAdapterMode_Img_BladeRarity,
	GfMenuCharDataAdapterMode_Text_BladeVoiceActorName,
	GfMenuCharDataAdapterMode_Text_BladeIllustratorName,
	GfMenuCharDataAdapterMode_Text_BladeTeamName,
	GfMenuCharDataAdapterMode_Img_BladeWeaponImage,
	GfMenuCharDataAdapterMode_Disp_BladeFavorite,
	GfMenuCharDataAdapterMode_Num_EnemyBaseLevel,
	GfMenuCharDataAdapterMode_Text_EnemyFamily,
	GfMenuCharDataAdapterMode_Text_EnemyGenus,
	GfMenuCharDataAdapterMode_Num_EnemyRewardExp,
	GfMenuCharDataAdapterMode_Num_EnemyRewardGold,
	GfMenuCharDataAdapterMode_Time_EnemyDefeatedTime,
	GfMenuCharDataAdapterMode_Time_EnemyDefeatedTime2,
	GfMenuCharDataAdapterMode_Time_DriverPouchTime,
};

class IGfMenuCharDataConverter
{
public:
	MM_RTTI(IGfMenuCharDataConverter);

	virtual ~IGfMenuCharDataConverter() = default;
	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) = 0;
};

class GfMenuCharDataAdapter : public GfMenuAdapter, public IGfMenuCharDataAdapter, public IGfMenuGameObjAdapter, public IGfMenuPartyDriverAdapter, public IGfMenuPartyBladeAdapter
{
public:
	static GfMenuCharDataAdapter* Create(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfObjType InObjType, uint32 InObjId, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, IGfMenuCharDataConverter* InConverter, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromGameObj(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfObjHandle InGameObjHandle, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromPartyDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InPartyIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromPartyBlade(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InPartyIndex, uint32 InBladeSlot, bool bInAutoUpdate, bool bInBackSlot, bool bInBeforeBattle);
	static GfMenuCharDataAdapter* CreateFromNamedList(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromDriverList(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuDriverList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromBladeList(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuBladeList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromBladeListDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuBladeList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromBladeListOwnerDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuBladeList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromReferenceDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InDriverRefIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InBladeRefIndex, bool bInAutoUpdate);
	static GfMenuCharDataAdapter* CreateFromReferenceBladeSet(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InDriverRefIndex, uint32 InSlotIndex, bool bInAutoUpdate);

	explicit GfMenuCharDataAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuCharDataAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void ChangeCharData(GfObjType InObjType, uint32 InObjId) override;
	virtual void ChangeGameObj(GfObjHandle InObjHandle) override;
	virtual void ChangePartyDriver(uint32 InPartyIndex) override;
	virtual void ChangePartyBlade(uint32 InPartyIndex, uint32 InBladeSlot) override;
	void SetVirtual(bool bInEnable);
	void SetIndex(uint32 InIndex);
	uint32 GetBladeSkillIndex(const GfDataObjAcc& InDataAcc);
	uint32 GetBladeFieldSkillIndex(const GfDataObjAcc& InDataAcc);
	bool Update_Num_MaxHp(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Level(const GfDataObjAcc& InDataAcc);
	bool Update_Text_Name(const GfDataObjAcc& InDataAcc);
	bool Update_Img_FaceIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Num_PhysDef(const GfDataObjAcc& InDataAcc);
	bool Update_Num_EtherDef(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Guard(const GfDataObjAcc& InDataAcc);
	bool Update_Num_AutoAttackDmg(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Critical(const GfDataObjAcc& InDataAcc);
	bool Update_Img_HobbyIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Text_FavoriteItemName(const GfDataObjAcc& InDataAcc);
	bool Update_Img_FavoriteItemIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Strength(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Ether(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Dexterity(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Agility(const GfDataObjAcc& InDataAcc);
	bool Update_Num_Luck(const GfDataObjAcc& InDataAcc);
	bool Update_Text_AttrName(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverExp(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverExpNext(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverExpBonus(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverExpProgress(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverExpProgressBonus(const GfDataObjAcc& InDataAcc);
	bool Update_Disp_DriverLevelUpEnable(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverWeaponPoints(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverSkillPoints(const GfDataObjAcc& InDataAcc);
	bool Update_Img_DriverEquipBladeFace(const GfDataObjAcc& InDataAcc);
	bool Update_Img_DriverBustup(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverKizunaRingOpen(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverKizunaRingMax(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverIdeaPoints(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverIdeaLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverExpNextVirtual(const GfDataObjAcc& InDataAcc);
	bool Update_Text_DriverClassName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_DriverClassBuffName(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverClassBuffValue(const GfDataObjAcc& InDataAcc);
	bool Update_Num_DriverClassBuffLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Img_DriverBattleFace(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeWeaponIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeAttrIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeArtsName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeArtsDesc(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeSupportArtsName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeSupportArtsDesc(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeFieldSkillName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeFieldSkillDesc(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeFieldSkillLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeSkillName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeSkillDesc(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeSkillLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeBustup(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladePower(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeAttr(const GfDataObjAcc& InDataAcc);
	bool Update_Col_BladeAttrColor(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeDriverName(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeDriverFace(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeWeaponTypeName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeGender(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeRoleName(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeRoleIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeIdeaPoints(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeIdeaLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeRecastLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeBattleSkillIcon(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeBattleSkillLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Col_BladeSelectable(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeTrust(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeKizunaRingOpen(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeKizunaRingMax(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeCorrectiveTypeName(const GfDataObjAcc& InDataAcc);
	bool Update_Num_BladeCorrectiveValue(const GfDataObjAcc& InDataAcc);
	bool Update_Disp_BladeInMercenary(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeRank(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeRarity(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeVoiceActorName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeIllustratorName(const GfDataObjAcc& InDataAcc);
	bool Update_Text_BladeTeamName(const GfDataObjAcc& InDataAcc);
	bool Update_Img_BladeWeaponImage(const GfDataObjAcc& InDataAcc);
	bool Update_Disp_BladeFavorite(const GfDataObjAcc& InDataAcc);
	bool Update_Num_EnemyBaseLevel(const GfDataObjAcc& InDataAcc);
	bool Update_Time_EnemyDefeatedTime(const GfDataObjAcc& InDataAcc);
	bool Update_Time_EnemyDefeatedTime2(const GfDataObjAcc& InDataAcc);
	bool Update_Time_DriverPouchTime(const GfDataObjAcc& InDataAcc);

private:
	GfObjType ObjType = GfObjType_None;
	uint32 ObjId = 0;
	uint32 Index = 0;
	bool bVirtual = false;
	IGfMenuCharDataConverter* Converter = nullptr;
	mm::Delegate<bool(const GfDataObjAcc&)> Callback;
};

MM_NAMESPACE_END()
