#include "GfMenuCharDataAdapter.h"

#include "GfBdat_BTL_Grow.h"
#include "GfBdat_BTL_NamedList.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_MNU_BlCoolTimeLv.h"
#include "GfBdat_MNU_Msg_Attr.h"
#include "GfBdat_MNU_Msg_Gender.h"
#include "GfBdat_MNU_Msg_Weapon_Type.h"
#include "GfBdat_MNU_MsgEnbFamily.h"
#include "GfBdat_MNU_MsgPouch.h"
#include "GfBdat_MSG_btl_engenus_ms.h"
#include "GfBdat_MSG_itm_pcwpntype_ms.h"
#include "GfBdat_MSG_menu_attr_ms.h"
#include "GfBdat_MSG_menu_cast_name.h"
#include "GfBdat_MSG_menu_enemy_category.h"
#include "GfBdat_MSG_menu_favorite_category.h"
#include "GfBdat_MSG_menu_ilust_name.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfBdat_MSG_menu_role_name_ms.h"
#include "GfBdat_MSG_menu_st_congeniality.h"
#include "GfBdat_MSG_menu_st_correctionvalue.h"
#include "GfBdat_RSC_En.h"
#include "GfBdat_RSC_EnGenus.h"
#include "GfBdat_RSC_PcWpn.h"
#include "GfDataBlade.h"
#include "GfDataBladeArts.h"
#include "GfDataBladeSkill.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataFieldSkill.h"
#include "GfDataIdea.h"
#include "GfDataItem.h"
#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfItemCommon.h"
#include "GfMenuBladeList.h"
#include "GfMenuDriverList.h"
#include "GfMenuIdList.h"
#include "GfMenuItemUtil.h"
#include "GfMenuManager.h"
#include "GfMenuObj.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfObjAcc.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "btl/Utility.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

class GfMenuCharDataGameObjConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataGameObjConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		GfObjAcc GameObjAcc(GameObjHandle);

		OutObjType = GameObjAcc.GetType();
		OutObjId = GameObjAcc.GetId();
	}

	GfObjHandle GameObjHandle;
};

class GfMenuCharDataPartyDriverConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataPartyDriverConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		GfObjAcc GameObjAcc(GfGameParty::GetHandleDriver(PartyIndex));

		OutObjType = GameObjAcc.GetType();
		OutObjId = GameObjAcc.GetId();
	}

	uint32 PartyIndex = NO_INDEX;
};

class GfMenuCharDataPartyBladeConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataPartyBladeConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		uint32 CheckPartyIndex = PartyIndex;

		if (CheckPartyIndex == 0)
		{
			if (GfMenuManager::IsBattleState(GfMenuBattleState_ChainAttack))
			{
				uint32 ChainAttackPartyIndex = GfMenuReference::GetChainAttackActionPartyIndex();

				if (ChainAttackPartyIndex != NO_INDEX)
				{
					CheckPartyIndex = ChainAttackPartyIndex;
				}
			}
		}

		OutObjType = GfObjType_Blade;

		if (bBackSlot)
		{
			OutObjId = GfMenuObjUtil::GetBladeIdFromPartyBackSlot(CheckPartyIndex, BladeSlot, bBeforeBattle);
		}
		else
		{
			OutObjId = GfMenuObjUtil::GetBladeIdFromPartySlot(CheckPartyIndex, BladeSlot, bBeforeBattle);
		}
	}

	uint32 PartyIndex = NO_INDEX;
	uint32 BladeSlot = NO_INDEX;
	bool bBackSlot = false;
	bool bBeforeBattle = false;
};

class GfMenuCharDataNamedListConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataNamedListConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		if (List->IsValidIndex(Index))
		{
			OutObjType = GfObjType_Enemy;
			OutObjId = BTL_NamedList_EnemyID(List->GetId(Index, true));
		}
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuCharDataDriverListConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataDriverListConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		if (List->IsValidIndex(Index))
		{
			OutObjType = GfObjType_Driver;
			OutObjId = List->GetId(Index, true);
		}
	}

	mm::Ref<GfMenuDriverList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuCharDataBladeListConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataBladeListConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		if (List->IsValidIndex(Index))
		{
			OutObjType = GfObjType_Blade;
			OutObjId = List->GetId(Index, true);
		}
	}

	mm::Ref<GfMenuBladeList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuCharDataBladeListDriverConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataBladeListDriverConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		if (List->IsValidIndex(Index))
		{
			OutObjType = GfObjType_Driver;
			OutObjId = GfDataBlade::GetDriverId(List->GetId(Index, true));
		}
	}

	mm::Ref<GfMenuBladeList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuCharDataBladeListOwnerDriverConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataBladeListOwnerDriverConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		if (List->IsValidIndex(Index))
		{
			OutObjType = GfObjType_Driver;
			OutObjId = GfDataBlade::GetCreatorDriverId(List->GetId(Index, true));
		}
	}

	mm::Ref<GfMenuBladeList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuCharDataReferenceDriverConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataReferenceDriverConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		OutObjType = GfObjType_Driver;
		OutObjId = GfMenuReference::GetDriver(DriverRefIndex);
	}

	uint32 DriverRefIndex = NO_INDEX;
};

class GfMenuCharDataReferenceBladeConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataReferenceBladeConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		OutObjType = GfObjType_Blade;
		OutObjId = GfMenuReference::GetBlade(BladeRefIndex);
	}

	uint32 BladeRefIndex = NO_INDEX;
};

class GfMenuCharDataReferenceBladeSetConverter : public IGfMenuCharDataConverter
{
public:
	MM_RTTI_CHILD(GfMenuCharDataReferenceBladeSetConverter, IGfMenuCharDataConverter);

	virtual void GetCharData(GfObjType& OutObjType, uint32& OutObjId) override
	{
		if (uint32 DriverId = GfMenuReference::GetDriver(DriverRefIndex))
		{
			OutObjType = GfObjType_Blade;
			OutObjId = GfMenuObjUtil::GetBladeIdFromDriverSlot(DriverId, SlotIndex);
		}
	}

	uint32 DriverRefIndex = NO_INDEX;
	uint32 SlotIndex = NO_INDEX;
};

GfMenuCharDataAdapter* GfMenuCharDataAdapter::Create(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfObjType InObjType, uint32 InObjId, bool bInAutoUpdate)
{
	bool (GfMenuCharDataAdapter::* Callback)(const GfDataObjAcc&);
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuCharDataAdapterMode_Num_MaxHp:
			Callback = &GfMenuCharDataAdapter::Update_Num_MaxHp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = mm::Math::Max(GF_DRIVER_HP_MAX, GF_ENEMY_HP_MAX);
			break;
		case GfMenuCharDataAdapterMode_Num_Level:
			Callback = &GfMenuCharDataAdapter::Update_Num_Level;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = mm::Math::Max(GF_DRIVER_LEVEL_MAX, GF_ENEMY_LEVEL_MAX);
			break;
		case GfMenuCharDataAdapterMode_Text_Name:
			Callback = &GfMenuCharDataAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Img_FaceIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_FaceIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Num_PhysDef:
			Callback = &GfMenuCharDataAdapter::Update_Num_PhysDef;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Num_EtherDef:
			Callback = &GfMenuCharDataAdapter::Update_Num_EtherDef;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Num_Guard:
			Callback = &GfMenuCharDataAdapter::Update_Num_Guard;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Num_AutoAttackDmg:
			Callback = &GfMenuCharDataAdapter::Update_Num_AutoAttackDmg;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99999;
			break;
		case GfMenuCharDataAdapterMode_Num_Critical:
			Callback = &GfMenuCharDataAdapter::Update_Num_Critical;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Img_HobbyIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_HobbyIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Text_FavoriteItemName:
			Callback = &GfMenuCharDataAdapter::Update_Text_FavoriteItemName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Img_FavoriteItemIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_FavoriteItemIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Num_Strength:
			Callback = &GfMenuCharDataAdapter::Update_Num_Strength;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_STR_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_Ether:
			Callback = &GfMenuCharDataAdapter::Update_Num_Ether;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_ETH_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_Dexterity:
			Callback = &GfMenuCharDataAdapter::Update_Num_Dexterity;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_DEX_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_Agility:
			Callback = &GfMenuCharDataAdapter::Update_Num_Agility;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_AGI_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_Luck:
			Callback = &GfMenuCharDataAdapter::Update_Num_Luck;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_LUK_MAX;
			break;
		case GfMenuCharDataAdapterMode_Text_AttrName:
			Callback = &GfMenuCharDataAdapter::Update_Text_AttrName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverExp:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverExp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_EXP_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverExpNext:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverExpNext;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_EXP_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverExpBonus:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverExpBonus;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_EXP_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverExpProgress:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverExpProgress;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverExpProgressBonus:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverExpProgressBonus;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Disp_DriverLevelUpEnable:
			Callback = &GfMenuCharDataAdapter::Update_Disp_DriverLevelUpEnable;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverWeaponPoints:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverWeaponPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_WP_MAX;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverSkillPoints:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverSkillPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_SP_MAX;
			break;
		case GfMenuCharDataAdapterMode_Img_DriverEquipBladeFace:
			Callback = &GfMenuCharDataAdapter::Update_Img_DriverEquipBladeFace;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Img_DriverBustup:
			Callback = &GfMenuCharDataAdapter::Update_Img_DriverBustup;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverKizunaRingOpen:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverKizunaRingOpen;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverKizunaRingMax:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverKizunaRingMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverIdeaPoints:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverIdeaPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 10000;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverIdeaLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverIdeaLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 10;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverExpNextVirtual:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverExpNextVirtual;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_EXP_MAX;
			break;
		case GfMenuCharDataAdapterMode_Text_DriverClassName:
			Callback = &GfMenuCharDataAdapter::Update_Text_DriverClassName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_DriverClassBuffName:
			Callback = &GfMenuCharDataAdapter::Update_Text_DriverClassBuffName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverClassBuffValue:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverClassBuffValue;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = -99;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuCharDataAdapterMode_Num_DriverClassBuffLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_DriverClassBuffLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 3;
			break;
		case GfMenuCharDataAdapterMode_Img_DriverBattleFace:
			Callback = &GfMenuCharDataAdapter::Update_Img_DriverBattleFace;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeWeaponIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeWeaponIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeAttrIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeAttrIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeArtsName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeArtsName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeArtsDesc:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeArtsDesc;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeSupportArtsName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeSupportArtsName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeSupportArtsDesc:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeSupportArtsDesc;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeFieldSkillName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeFieldSkillName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeFieldSkillDesc:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeFieldSkillDesc;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeFieldSkillLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeFieldSkillLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeSkillName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeSkillName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeSkillDesc:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeSkillDesc;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeSkillLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeSkillLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 5;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeBustup:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeBustup;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Num_BladePower:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladePower;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeAttr:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeAttr;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GfAttribute_COUNT - 1;
			break;
		case GfMenuCharDataAdapterMode_Col_BladeAttrColor:
			Callback = &GfMenuCharDataAdapter::Update_Col_BladeAttrColor;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeDriverName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeDriverName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeDriverFace:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeDriverFace;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeWeaponTypeName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeWeaponTypeName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeGender:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeGender;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeRoleName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeRoleName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeRoleIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeRoleIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeIdeaPoints:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeIdeaPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 10000;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeIdeaLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeIdeaLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 10;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeRecastLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeRecastLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 5;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeBattleSkillIcon:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeBattleSkillIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeBattleSkillLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeBattleSkillLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 5;
			break;
		case GfMenuCharDataAdapterMode_Col_BladeSelectable:
			Callback = &GfMenuCharDataAdapter::Update_Col_BladeSelectable;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeTrust:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeTrust;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeKizunaRingOpen:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeKizunaRingOpen;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeKizunaRingMax:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeKizunaRingMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeCorrectiveTypeName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeCorrectiveTypeName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Num_BladeCorrectiveValue:
			Callback = &GfMenuCharDataAdapter::Update_Num_BladeCorrectiveValue;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuCharDataAdapterMode_Disp_BladeInMercenary:
			Callback = &GfMenuCharDataAdapter::Update_Disp_BladeInMercenary;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeRank:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeRank;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeRarity:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeRarity;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeVoiceActorName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeVoiceActorName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeIllustratorName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeIllustratorName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Text_BladeTeamName:
			Callback = &GfMenuCharDataAdapter::Update_Text_BladeTeamName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuCharDataAdapterMode_Img_BladeWeaponImage:
			Callback = &GfMenuCharDataAdapter::Update_Img_BladeWeaponImage;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuCharDataAdapterMode_Disp_BladeFavorite:
			Callback = &GfMenuCharDataAdapter::Update_Disp_BladeFavorite;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuCharDataAdapterMode_Num_EnemyBaseLevel:
			Callback = &GfMenuCharDataAdapter::Update_Num_EnemyBaseLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ENEMY_LEVEL_MAX;
			break;
		case GfMenuCharDataAdapterMode_Time_EnemyDefeatedTime:
			Callback = &GfMenuCharDataAdapter::Update_Time_EnemyDefeatedTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_MinuteSecond;
			break;
		case GfMenuCharDataAdapterMode_Time_EnemyDefeatedTime2:
			Callback = &GfMenuCharDataAdapter::Update_Time_EnemyDefeatedTime2;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_MinuteSecond;
			break;
		case GfMenuCharDataAdapterMode_Time_DriverPouchTime:
			Callback = &GfMenuCharDataAdapter::Update_Time_DriverPouchTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuCharDataAdapter* Adapter = mm::New<GfMenuCharDataAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ObjType = InObjType;
	Adapter->ObjId = InObjId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, IGfMenuCharDataConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfObjType ObjType = GfObjType_None;
	uint32 ObjId = 0;

	InConverter->GetCharData(ObjType, ObjId);

	GfMenuCharDataAdapter* Adapter = GfMenuCharDataAdapter::Create(InObjHandle, InMode, ObjType, ObjId, bInAutoUpdate);

	if (Adapter)
	{
		Adapter->Converter = InConverter;
	}
	else
	{
		mm::Delete(GfMem_Program, InConverter);
	}

	return Adapter;
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromGameObj(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfObjHandle InGameObjHandle, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataGameObjConverter* Converter = mm::New<GfMenuCharDataGameObjConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->GameObjHandle = InGameObjHandle;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromPartyDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InPartyIndex, bool bInAutoUpdate)
{
	GfMenuCharDataPartyDriverConverter* Converter = mm::New<GfMenuCharDataPartyDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->PartyIndex = InPartyIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromPartyBlade(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InPartyIndex, uint32 InBladeSlot, bool bInAutoUpdate, bool bInBackSlot, bool bInBeforeBattle)
{
	GfMenuCharDataPartyBladeConverter* Converter = mm::New<GfMenuCharDataPartyBladeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->PartyIndex = InPartyIndex;
	Converter->BladeSlot = InBladeSlot;
	Converter->bBackSlot = bInBackSlot;
	Converter->bBeforeBattle = bInBeforeBattle;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromNamedList(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataNamedListConverter* Converter = mm::New<GfMenuCharDataNamedListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromDriverList(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuDriverList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataDriverListConverter* Converter = mm::New<GfMenuCharDataDriverListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromBladeList(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuBladeList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataBladeListConverter* Converter = mm::New<GfMenuCharDataBladeListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromBladeListDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuBladeList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataBladeListDriverConverter* Converter = mm::New<GfMenuCharDataBladeListDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromBladeListOwnerDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, GfMenuBladeList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataBladeListOwnerDriverConverter* Converter = mm::New<GfMenuCharDataBladeListOwnerDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromReferenceDriver(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InDriverRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataReferenceDriverConverter* Converter = mm::New<GfMenuCharDataReferenceDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InBladeRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataReferenceBladeConverter* Converter = mm::New<GfMenuCharDataReferenceBladeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter* GfMenuCharDataAdapter::CreateFromReferenceBladeSet(ui::ObjHandle InObjHandle, GfMenuCharDataAdapterMode InMode, uint32 InDriverRefIndex, uint32 InSlotIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuCharDataReferenceBladeSetConverter* Converter = mm::New<GfMenuCharDataReferenceBladeSetConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;
	Converter->SlotIndex = InSlotIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuCharDataAdapter::GfMenuCharDataAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuCharDataAdapter::~GfMenuCharDataAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuCharDataAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		GfObjType NewObjType = GfObjType_None;
		uint32 NewObjId = 0;

		Converter->GetCharData(NewObjType, NewObjId);

		ChangeCharData(NewObjType, NewObjId);
	}

	if (IsUpdate() and Callback)
	{
		GfDataObjAcc DataAcc(ObjType, ObjId);
		bool bDisp = false;

		if (DataAcc.IsValid())
		{
			DataAcc.SetMenuParam();

			if (bVirtual)
			{
				if (ObjType == GfObjType_Driver)
				{
					if (uint32 VirtualLevel = GfMenuReference::GetDriverVirtualLevel())
					{
						DataAcc.SetVirtualLevel(VirtualLevel);
					}

					if (uint32 VirtualBladeId = GfMenuReference::GetDriverVirtualBlade())
					{
						uint32 VirtualBladeSlot;

						if (DataAcc.GetId() == GfDataBlade::GetDriverId(VirtualBladeId))
						{
							VirtualBladeSlot = GfDataBlade::GetBladeSlot(VirtualBladeId);
						}
						else
						{
							VirtualBladeSlot = GfMenuReference::GetDriverVirtualBladeSlot();
						}

						DataAcc.SetVirtualBladeId(VirtualBladeId, VirtualBladeSlot);
					}

					if (uint32 VirtualAccessoryItemId = GfMenuReference::GetDriverVirtualAccessoryItem())
					{
						DataAcc.SetVirtualAccessoryItemId(GfMenuReference::GetDriverVirtualAccessorySlot(), VirtualAccessoryItemId);
					}
				}
				else if (ObjType == GfObjType_Blade)
				{
					if (uint32 VirtualWeaponChipItemId = GfMenuReference::GetBladeVirtualWeaponChipItem())
					{
						DataAcc.SetVirtualWeaponChipItemId(VirtualWeaponChipItemId);
					}

					if (uint32 VirtualOrbItemId = GfMenuReference::GetBladeVirtualOrbItem())
					{
						DataAcc.SetVirtualOrbItemId(GfMenuReference::GetBladeVirtualOrbSlot(), VirtualOrbItemId);
					}
				}
			}

			if (DataAcc.GetType() != GfObjType_Blade or GfMenuObjUtil::IsValidBlade(DataAcc.GetId()))
			{
				bDisp = Callback(DataAcc);
			}
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuCharDataAdapter::ChangeCharData(GfObjType InObjType, uint32 InObjId)
{
	if (ObjType != InObjType or ObjId != InObjId)
	{
		ObjType = InObjType;
		ObjId = InObjId;

		SetUpdate();
	}
}

void GfMenuCharDataAdapter::ChangeGameObj(GfObjHandle InObjHandle)
{
	if (GfMenuCharDataGameObjConverter* GameObjConverter = mm::RTTI::Cast<GfMenuCharDataGameObjConverter>(Converter))
	{
		GameObjConverter->GameObjHandle = InObjHandle;
	}
}

void GfMenuCharDataAdapter::ChangePartyDriver(uint32 InPartyIndex)
{
	if (GfMenuCharDataPartyDriverConverter* PartyDriverConverter = mm::RTTI::Cast<GfMenuCharDataPartyDriverConverter>(Converter))
	{
		PartyDriverConverter->PartyIndex = InPartyIndex;
	}
}

void GfMenuCharDataAdapter::ChangePartyBlade(uint32 InPartyIndex, uint32 InBladeSlot)
{
	if (GfMenuCharDataPartyBladeConverter* PartyBladeConverter = mm::RTTI::Cast<GfMenuCharDataPartyBladeConverter>(Converter))
	{
		PartyBladeConverter->PartyIndex = InPartyIndex;
		PartyBladeConverter->BladeSlot = InBladeSlot;
	}
}

void GfMenuCharDataAdapter::SetVirtual(bool bInEnable)
{
	bVirtual = bInEnable;
}

void GfMenuCharDataAdapter::SetIndex(uint32 InIndex)
{
	Index = InIndex;
}

uint32 GfMenuCharDataAdapter::GetBladeSkillIndex(const GfDataObjAcc& InDataAcc)
{
	uint32 Count = 0;

	for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
	{
		if (InDataAcc.GetBladeSkillId(i) and InDataAcc.GetBladeSkillLevel(i))
		{
			if (Count == Index)
			{
				return i;
			}
			else
			{
				Count++;
			}
		}
	}

	return NO_INDEX;
}

uint32 GfMenuCharDataAdapter::GetBladeFieldSkillIndex(const GfDataObjAcc& InDataAcc)
{
	uint32 Count = 0;

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		if (InDataAcc.GetBladeFieldSkillId(i) and InDataAcc.GetBladeFieldSkillLevel(i))
		{
			if (Count == Index)
			{
				return i;
			}
			else
			{
				Count++;
			}
		}
	}

	return NO_INDEX;
}

bool GfMenuCharDataAdapter::Update_Num_MaxHp(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetHpMax(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Level(const GfDataObjAcc& InDataAcc)
{
	if (not mm::OneOf(InDataAcc.GetType(), GfObjType_Driver, GfObjType_Blade, GfObjType_Enemy))
	{
		return false;
	}

	SetNumber(InDataAcc.GetLevel(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_Name(const GfDataObjAcc& InDataAcc)
{
	SetText(InDataAcc.GetName());

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_FaceIcon(const GfDataObjAcc& InDataAcc)
{
	uint16 IconId = GfMenuObjUtil::GetFaceIconId(InDataAcc.GetType(), InDataAcc.GetId());

	if (not IconId)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_PhysDef(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetPhysicalArmor(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_EtherDef(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetEtherArmor(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Guard(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetGuardRate(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_AutoAttackDmg(const GfDataObjAcc& InDataAcc)
{
	uint32 DamageMin = InDataAcc.GetAutoAttackDamageMin(bVirtual);
	uint32 DamageMax = InDataAcc.GetAutoAttackDamageMax(bVirtual);

	SetNumber((DamageMin + DamageMax) / 2);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Critical(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetCriticalRate(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_HobbyIcon(const GfDataObjAcc& InDataAcc)
{
	uint32 Category;
	bool bKnown;

	if (InDataAcc.GetType() == GfObjType_Driver)
	{
		Category = GfDataDriver::GetFavorite(InDataAcc.GetId(), GfFavoriteType_Category1 + Index);
		bKnown = GfDataDriver::IsFavoriteKnown(InDataAcc.GetId(), GfFavoriteType_Category1 + Index);
	}
	else if (InDataAcc.GetType() == GfObjType_Blade)
	{
		Category = GfDataBlade::GetFavorite(InDataAcc.GetId(), GfFavoriteType_Category1 + Index);
		bKnown = GfDataBlade::IsFavoriteKnown(InDataAcc.GetId(), GfFavoriteType_Category1 + Index);
	}
	else
	{
		return false;
	}

	if (Category == 0)
	{
		return false;
	}

	uint32 IconIndex;

	if (bKnown)
	{
		if (not GfMenuItemUtil::GetIconIndex(GfItemType_Favorite, Category, IconIndex, false))
		{
			return false;
		}
	}
	else
	{
		IconIndex = 64;
	}

	SetNumber(IconIndex);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_FavoriteItemName(const GfDataObjAcc& InDataAcc)
{
	uint32 ItemId;
	bool bKnown;

	if (InDataAcc.GetType() == GfObjType_Driver)
	{
		ItemId = GfDataDriver::GetFavorite(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
		bKnown = GfDataDriver::IsFavoriteKnown(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
	}
	else if (InDataAcc.GetType() == GfObjType_Blade)
	{
		ItemId = GfDataBlade::GetFavorite(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
		bKnown = GfDataBlade::IsFavoriteKnown(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
	}
	else
	{
		return false;
	}

	ui::Str ItemName;

	if (not ItemId)
	{
		ItemName = ui::Str(menu_ms, MNU_MsgPouch_name(2));
	}
	else if (bKnown)
	{
		ItemName = GfMenuItemUtil::GetItemName(GfItemType_Favorite, ItemId);
	}

	if (not ItemName)
	{
		return false;
	}

	SetText(ItemName);

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_FavoriteItemIcon(const GfDataObjAcc& InDataAcc)
{
	uint32 ItemId;
	bool bKnown;

	if (InDataAcc.GetType() == GfObjType_Driver)
	{
		ItemId = GfDataDriver::GetFavorite(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
		bKnown = GfDataDriver::IsFavoriteKnown(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
	}
	else if (InDataAcc.GetType() == GfObjType_Blade)
	{
		ItemId = GfDataBlade::GetFavorite(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
		bKnown = GfDataBlade::IsFavoriteKnown(InDataAcc.GetId(), GfFavoriteType_Item1 + Index);
	}
	else
	{
		return false;
	}

	if (not ItemId)
	{
		return false;
	}

	uint32 IconIndex;

	if (bKnown)
	{
		uint32 Category = GfDataItem::GetCategory(ItemId);

		if (Category >= GfItemCategory_FavoriteStapleFood)
		{
			if (not GfMenuItemUtil::GetIconIndex(GfItemType_Favorite, Category, IconIndex, false))
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	else
	{
		IconIndex = 64;
	}

	SetNumber(IconIndex);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Strength(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetStrength(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Ether(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetEther(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Dexterity(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetDexterity(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Agility(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetAgility(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_Luck(const GfDataObjAcc& InDataAcc)
{
	SetNumber(InDataAcc.GetLuck(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_AttrName(const GfDataObjAcc& InDataAcc)
{
	if (not mm::OneOf(InDataAcc.GetType(), GfObjType_Blade, GfObjType_Enemy))
	{
		return false;
	}

	SetText(ui::Str(menu_attr_ms, MNU_Msg_Attr_name(InDataAcc.GetAttribute() + 1)));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverExp(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetExpUsed(InDataAcc.GetId()) + GfDataDriver::GetBattleExp(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverExpNext(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetExpNext(InDataAcc.GetId()));

	return GfDataDriver::GetLevel(InDataAcc.GetId()) < GF_DRIVER_LEVEL_MAX;
}

bool GfMenuCharDataAdapter::Update_Num_DriverExpBonus(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetExp(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverExpProgress(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 Progress = 0;

	if (GfDataDriver::GetLevel(InDataAcc.GetId()) < GF_DRIVER_LEVEL_MAX)
	{
		uint32 BattleExp = GfDataDriver::GetBattleExp(InDataAcc.GetId());
		uint32 NextLevelExp = BTL_Grow_LevelExp(GfDataDriver::GetLevel(InDataAcc.GetId()) + 1);

		if (BattleExp >= NextLevelExp)
		{
			Progress = 100;
		}
		else
		{
			Progress = mm::Math::Trunc(mm::Math::FDiv(BattleExp, NextLevelExp) * 100.0f);
		}
	}

	SetNumber(Progress);
	SetNumberMax(100);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverExpProgressBonus(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 Progress = 0;

	if (GfDataDriver::GetLevel(InDataAcc.GetId()) < GF_DRIVER_LEVEL_MAX)
	{
		uint32 TotalExp = GfDataDriver::GetExp(InDataAcc.GetId()) + GfDataDriver::GetBattleExp(InDataAcc.GetId());
		uint32 NextLevelExp = BTL_Grow_LevelExp(GfDataDriver::GetLevel(InDataAcc.GetId()) + 1);

		if (TotalExp >= NextLevelExp)
		{
			Progress = 100;
		}
		else
		{
			Progress = mm::Math::Trunc(mm::Math::FDiv(TotalExp, NextLevelExp) * 100.0f);
		}
	}
	else
	{
		SetNumber(0);
	}

	SetNumber(Progress);
	SetNumberMax(100);

	return true;
}

bool GfMenuCharDataAdapter::Update_Disp_DriverLevelUpEnable(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	return GfDataDriver::IsEnableLevelUp(InDataAcc.GetId());
}

bool GfMenuCharDataAdapter::Update_Num_DriverWeaponPoints(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetWeaponPoint(InDataAcc.GetId(), Index));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverSkillPoints(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetSkillPoint(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_DriverEquipBladeFace(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 BladeId = InDataAcc.GetBladeId();

	if (not BladeId)
	{
		return false;
	}

	if (GfDataBlade::IsDummyBlade(BladeId))
	{
		return false;
	}

	GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

	uint32 IconId = BladeDataAcc.GetFaceIconId();

	if (not IconId)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_DriverBustup(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfMenuObjUtil::GetMenuDriverId(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverKizunaRingOpen(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetKizunaRingCompleteCount(InDataAcc.GetId(), 0));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverKizunaRingMax(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetKizunaRingCount(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverIdeaPoints(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	SetNumber(GfDataIdea::GetPoint(GfDataDriver::GetIdeagramData(InDataAcc.GetId()), (GfIdea)Index));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverIdeaLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 Level = GfDataIdea::GetLevel(GfDataDriver::GetIdeagramData(InDataAcc.GetId()), (GfIdea)Index);

	if (bVirtual)
	{
		SetNumberMax(GF_DRIVER_IDEA_LEVEL_ADD_MAX);

		Level = mm::Math::Clamp(Level + GfMenuReference::GetDriverVirtualIdeaLevelAdd(Index), 0, GF_DRIVER_IDEA_LEVEL_ADD_MAX);
	}

	SetNumber(Level);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverExpNextVirtual(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	if (uint32 VirtualLevel = GfMenuReference::GetDriverVirtualLevel())
	{
		SetNumber(BTL_Grow_LevelExp(VirtualLevel + 1));

		return VirtualLevel < GF_DRIVER_LEVEL_MAX;
	}
	else
	{
		SetNumber(GfDataDriver::GetExpNext(InDataAcc.GetId()));

		return GfDataDriver::GetLevel(InDataAcc.GetId()) < GF_DRIVER_LEVEL_MAX;
	}
}

bool GfMenuCharDataAdapter::Update_Text_DriverClassName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 ClassId = InDataAcc.GetClass(bVirtual);

	if (not ClassId)
	{
		return false;
	}

	ui::Str ClassName = GfMenuObjUtil::GetClassName(ClassId);

	if (not ClassName)
	{
		return false;
	}

	SetText(ClassName);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_DriverClassBuffName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 ClassId = InDataAcc.GetClass(bVirtual);

	if (not ClassId)
	{
		return false;
	}

	ui::Str ClassBuffName = GfMenuObjUtil::GetClassBuffName(ClassId, Index);

	if (not ClassBuffName)
	{
		return false;
	}

	SetText(ClassBuffName);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverClassBuffValue(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 ClassId = InDataAcc.GetClass(bVirtual);

	if (not ClassId)
	{
		return false;
	}

	SetNumber(GfMenuObjUtil::GetClassBuffValue(ClassId, Index));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_DriverClassBuffLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	uint32 Class = InDataAcc.GetClass(bVirtual);

	if (not Class)
	{
		return false;
	}

	uint32 ClassId = InDataAcc.GetClass(bVirtual);

	if (not ClassId)
	{
		return false;
	}

	uint32 BuffLevel = GfMenuObjUtil::GetClassBuffLevel(ClassId, Index);

	if (not BuffLevel)
	{
		return false;
	}

	SetNumber(BuffLevel - 1);

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_DriverBattleFace(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	if (InDataAcc.GetId() == GfDriverId_Rex and GfGameManager::IsRexAwakening())
	{
		SetNumber(8);

		return true;
	}

	uint32 IconId = InDataAcc.GetFaceIconId();

	if (not IconId)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeWeaponIcon(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InDataAcc.GetId());

	if (not WeaponTypeId)
	{
		return false;
	}

	uint32 IconIndex = GfMenuObjUtil::GetWeaponTypeIconIndex(WeaponTypeId);

	SetNumber(IconIndex);

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeAttrIcon(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 IconId = GfIconId_AttributeNone + GfDataBlade::GetAttribute(InDataAcc.GetId());

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeArtsName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	ui::Str Name;

	if (Index < GF_BLADE_ARTS_MAX)
	{
		uint32 ArtsId = InDataAcc.GetBladeArtsId(Index, false);

		if (not ArtsId)
		{
			return false;
		}

		Name = GfDataBladeArts::GetName(ArtsId);
	}
	else
	{
		uint32 ArtsId = InDataAcc.GetBladeArtsExId(false);

		if (not ArtsId)
		{
			return false;
		}

		Name = GfDataBladeArts::GetExName(ArtsId);
	}

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeArtsDesc(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	ui::Str Desc;

	if (Index < GF_BLADE_ARTS_MAX)
	{
		uint32 ArtsId = InDataAcc.GetBladeArtsId(Index, false);

		if (not ArtsId)
		{
			return false;
		}

		Desc = GfDataBladeArts::GetCaption(ArtsId);
	}
	else
	{
		uint32 ArtsId = InDataAcc.GetBladeArtsExId(false);

		if (not ArtsId)
		{
			return false;
		}

		Desc = GfDataBladeArts::GetExCaption(ArtsId);
	}

	if (not Desc)
	{
		return false;
	}

	SetText(Desc);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeSupportArtsName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 ArtsId = InDataAcc.GetBladeSupportArtsId(Index, false);

	if (not ArtsId)
	{
		return false;
	}

	ui::Str Name = GfDataBladeArts::GetSupportName(ArtsId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeSupportArtsDesc(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 ArtsId = InDataAcc.GetBladeSupportArtsId(Index, false);

	if (not ArtsId)
	{
		return false;
	}

	ui::Str Caption = GfDataBladeArts::GetSupportCaption(ArtsId);

	if (not Caption)
	{
		return false;
	}

	SetText(Caption);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeFieldSkillName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 FieldSkillIndex = GetBladeFieldSkillIndex(InDataAcc);

	if (FieldSkillIndex == NO_INDEX)
	{
		return false;
	}

	uint32 FieldSkillId = InDataAcc.GetBladeFieldSkillId(FieldSkillIndex);

	if (not FieldSkillId)
	{
		return false;
	}

	uint32 FieldSkillLevel = InDataAcc.GetBladeFieldSkillLevel(FieldSkillIndex);

	if (not FieldSkillLevel)
	{
		return false;
	}

	ui::Str Name = GfDataFieldSkill::GetName(FieldSkillId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeFieldSkillDesc(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 FieldSkillIndex = GetBladeFieldSkillIndex(InDataAcc);

	if (FieldSkillIndex == NO_INDEX)
	{
		return false;
	}

	uint32 FieldSkillId = InDataAcc.GetBladeFieldSkillId(FieldSkillIndex);

	if (not FieldSkillId)
	{
		return false;
	}

	ui::Str Caption = GfDataFieldSkill::GetCaption(FieldSkillId);

	if (not Caption)
	{
		return false;
	}

	SetText(Caption);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeFieldSkillLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 FieldSkillIndex = GetBladeFieldSkillIndex(InDataAcc);

	if (FieldSkillIndex == NO_INDEX)
	{
		return false;
	}

	uint32 FieldSkillId = InDataAcc.GetBladeFieldSkillId(FieldSkillIndex);

	if (not FieldSkillId)
	{
		return false;
	}

	uint32 FieldSkillLevel = InDataAcc.GetBladeFieldSkillLevel(FieldSkillIndex);

	if (not FieldSkillLevel)
	{
		return false;
	}

	SetNumber(FieldSkillLevel);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeSkillName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 SkillIndex = GetBladeSkillIndex(InDataAcc);

	if (SkillIndex == NO_INDEX)
	{
		return false;
	}

	uint32 SkillId = InDataAcc.GetBladeSkillId(SkillIndex);

	if (not SkillId)
	{
		return false;
	}

	uint32 SkillLevel = InDataAcc.GetBladeSkillLevel(SkillIndex);

	if (not SkillLevel)
	{
		return false;
	}

	ui::Str Name = GfDataBladeSkill::GetName(SkillId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeSkillDesc(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 SkillIndex = GetBladeSkillIndex(InDataAcc);

	if (SkillIndex == NO_INDEX)
	{
		return false;
	}

	uint32 SkillId = InDataAcc.GetBladeSkillId(SkillIndex);

	if (not SkillId)
	{
		return false;
	}

	uint32 SkillLevel = InDataAcc.GetBladeSkillLevel(SkillIndex);

	if (not SkillLevel)
	{
		return false;
	}

	ui::Str Caption = GfDataBladeSkill::GetEnhanceCaption(SkillId, SkillLevel);

	if (not Caption)
	{
		return false;
	}

	SetText(Caption);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeSkillLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 SkillIndex = GetBladeSkillIndex(InDataAcc);

	if (SkillIndex == NO_INDEX)
	{
		return false;
	}

	uint32 SkillLevel = InDataAcc.GetBladeSkillLevel(SkillIndex);

	SetNumber(SkillLevel);

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeBustup(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(GfMenuObjUtil::GetMenuBladeId(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladePower(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(InDataAcc.GetBladePower(bVirtual));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeAttr(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	GfAttribute Attribute = GfDataBlade::GetAttribute(InDataAcc.GetId());

	SetNumber(Attribute);

	return true;
}

bool GfMenuCharDataAdapter::Update_Col_BladeAttrColor(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	GfAttribute Attribute = GfDataBlade::GetAttribute(InDataAcc.GetBladeId());

	SetColor(mm::Str32::Format("elemental%02d", Attribute));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeDriverName(const GfDataObjAcc& InDataAcc)
{
	uint32 DriverId = GfDataBlade::GetCreatorDriverId(InDataAcc.GetId());

	if (not DriverId)
	{
		return false;
	}

	SetText(GfDataDriver::GetName(DriverId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeDriverFace(const GfDataObjAcc& InDataAcc)
{
	uint32 DriverId = GfDataBlade::GetCreatorDriverId(InDataAcc.GetId());

	if (not DriverId)
	{
		return false;
	}

	uint16 IconId = GfMenuObjUtil::GetFaceIconId(GfObjType_Driver, DriverId);

	if (not IconId)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeWeaponTypeName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InDataAcc.GetId());

	SetText(ui::Str(itm_pcwpntype_ms, MNU_Msg_Weapon_Type_name(WeaponTypeId)));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeGender(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	GfGender Gender;

	if (GfDataBlade::IsMale(InDataAcc.GetId()))
	{
		Gender = GfGender_Male;
	}
	else if (GfDataBlade::IsFemale(InDataAcc.GetId()))
	{
		Gender = GfGender_Female;
	}
	else
	{
		Gender = GfGender_Animal;
	}

	SetText(ui::Str(menu_ms, MNU_Msg_Gender_name(Gender)));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeRoleName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	GfRole Role = GfDataBlade::GetRole(InDataAcc.GetId());

	SetText(ui::Str(menu_role_name_ms, Role));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeRoleIcon(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	GfRole Role = GfDataBlade::GetRole(InDataAcc.GetId());

	switch (Role)
	{
		case GfRole_Tank:
			SetNumber(1);
			return true;
		case GfRole_Attacker:
			SetNumber(0);
			return true;
		case GfRole_Healer:
			SetNumber(2);
			return true;
	}

	return false;
}

bool GfMenuCharDataAdapter::Update_Num_BladeIdeaPoints(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(GfDataIdea::GetPoint(GfDataBlade::GetIdeagramData(InDataAcc.GetId()), (GfIdea)Index));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeIdeaLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(GfDataIdea::GetLevel(GfDataBlade::GetIdeagramData(InDataAcc.GetId()), (GfIdea)Index));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeRecastLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 BladeId = InDataAcc.GetId();
	uint32 CoolTime;

	if (bVirtual and GfMenuReference::GetBladeVirtualOrbItem())
	{
		uint32 OrbSlot = GfMenuReference::GetBladeVirtualOrbSlot();
		uint32 VirtualOrbItemId = GfMenuReference::GetBladeVirtualOrbItem();
		uint32 PrevOrbItemId = GfDataBlade::GetOrbItemId(BladeId, OrbSlot);

		GfDataBlade::SetOrbItemId(BladeId, OrbSlot, VirtualOrbItemId);

		CoolTime = btl::Utility::GetBladeCoolTime(BladeId);

		GfDataBlade::SetOrbItemId(BladeId, OrbSlot, PrevOrbItemId);
	}
	else
	{
		CoolTime = btl::Utility::GetBladeCoolTime(BladeId);
	}

	uint32 CoolFrames = mm::Math::Round(CoolTime * 30.0f);
	uint32 CoolLevel = 0;

	for (uint32 i = 0; i < MNU_BlCoolTimeLv->GetRowCount(); ++i)
	{
		if (CoolFrames >= MNU_BlCoolTimeLv_value(MNU_BlCoolTimeLv->GetFirstRowId() + i))
		{
			break;
		}

		CoolLevel++;
	}

	SetNumber(CoolLevel);

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeBattleSkillIcon(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(0);

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeBattleSkillLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(InDataAcc.GetBladeSkillLevel(Index));

	return true;
}

bool GfMenuCharDataAdapter::Update_Col_BladeSelectable(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (GfMenuReference::GetDriver(0) == GfDriverId_Rex or not GfDataBlade::IsEnableEngageRex(InDataAcc.GetId()))
	{
		SetColorMul("white");
	}
	else
	{
		SetColorMul("unuse");
	}

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeTrust(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 TrustRank = GfDataBlade::GetTrustRank(InDataAcc.GetId());

	SetText(ui::Str(menu_st_congeniality, TrustRank));

	return TrustRank != 0;
}

bool GfMenuCharDataAdapter::Update_Num_BladeKizunaRingOpen(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(GfDataBlade::GetKizunaRingCompleteCount(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeKizunaRingMax(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	SetNumber(GfDataBlade::GetKizunaRingCount(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeCorrectiveTypeName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 RevType = GfMenuObjUtil::GetBladeRevType(InDataAcc.GetId());

	if (not RevType)
	{
		return false;
	}

	SetText(ui::Str(menu_st_correctionvalue, RevType));

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_BladeCorrectiveValue(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 RevType = GfMenuObjUtil::GetBladeRevType(InDataAcc.GetId());

	if (not RevType)
	{
		return false;
	}

	SetNumber(GfMenuObjUtil::GetBladeRev(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Disp_BladeInMercenary(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfDataBlade::IsActivateMercenaryTeam(InDataAcc.GetId()))
	{
		return false;
	}

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeRank(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfMenuObjUtil::IsValidBlade(InDataAcc.GetId()))
	{
		return false;
	}

	SetNumber(GfDataBlade::GetRank(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeRarity(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfMenuObjUtil::IsValidBlade(InDataAcc.GetId()))
	{
		return false;
	}

	SetNumber(GfDataBlade::GetRarity(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeVoiceActorName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfMenuObjUtil::IsValidBlade(InDataAcc.GetId()))
	{
		return false;
	}

	uint32 NameId = CHR_Bl_MnuCastName(InDataAcc.GetId());

	if (not NameId)
	{
		return false;
	}

	SetText(ui::Str(menu_cast_name, NameId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeIllustratorName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfMenuObjUtil::IsValidBlade(InDataAcc.GetId()))
	{
		return false;
	}

	uint32 NameId = CHR_Bl_MnuIlustName(InDataAcc.GetId());

	if (not NameId)
	{
		return false;
	}

	SetText(ui::Str(menu_ilust_name, NameId));

	return true;
}

bool GfMenuCharDataAdapter::Update_Text_BladeTeamName(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfMenuObjUtil::IsValidBlade(InDataAcc.GetId()))
	{
		return false;
	}

	ui::Str TeamName = GfMenuObjUtil::GetBladeTeamName(InDataAcc.GetId());

	if (not TeamName)
	{
		return false;
	}

	SetText(TeamName);

	return true;
}

bool GfMenuCharDataAdapter::Update_Img_BladeWeaponImage(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	uint32 WeaponItemId = InDataAcc.GetWeaponItemId(0, bVirtual);

	if (not WeaponItemId)
	{
		return false;
	}

	if (CHR_Bl_PrivateWpnR(InDataAcc.GetId()) and CHR_Bl_OnlyWpn(InDataAcc.GetId()))
	{
		if (GfDataBlade::GetWeaponTypeId(InDataAcc.GetId()) != GfWeaponTypeId_GrailSword)
		{
			WeaponItemId = CHR_Bl_DefWeapon(InDataAcc.GetId());
		}
	}

	uint32 ResourceId = 0;

	if (not GfDataBlade::IsCommonBlade(InDataAcc.GetId()) and ITM_PcWpn_Private(WeaponItemId))
	{
		ResourceId = CHR_Bl_PrivateWpnR_Driver(InDataAcc.GetId());

		if (not ResourceId)
		{
			ResourceId = CHR_Bl_PrivateWpnR(InDataAcc.GetId());
		}
	}

	if (not ResourceId)
	{
		ResourceId = ITM_PcWpn_RscR(WeaponItemId);
	}

	if (not ResourceId)
	{
		return false;
	}

	uint32 ImageIndex = RSC_PcWpn_MenuImageID(ResourceId);

	if (ImageIndex == 0)
	{
		return false;
	}

	SetNumber(ImageIndex);

	return true;
}

bool GfMenuCharDataAdapter::Update_Disp_BladeFavorite(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfDataBlade::IsFavorite(InDataAcc.GetId()))
	{
		return false;
	}

	return true;
}

bool GfMenuCharDataAdapter::Update_Num_EnemyBaseLevel(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	SetNumber(CHR_EnArrange_Lv(InDataAcc.GetId()));

	return true;
}

bool GfMenuCharDataAdapter::Update_Time_EnemyDefeatedTime(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	if (not GfGameManager::IsEnableNamedRecord())
	{
		return false;
	}

	uint32 ClearTime = GfGameUtil::GetClearNamedTime(InDataAcc.GetId(), GfMenuReference::GetBattleChallengeDifficulty());
	mm::DateTime Time;

	Time.Minute = ClearTime / 60;
	Time.Second = ClearTime % 60;

	SetTime(Time);

	return true;
}

bool GfMenuCharDataAdapter::Update_Time_EnemyDefeatedTime2(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	if (not GfGameManager::IsEnableNamedRecord())
	{
		return false;
	}

	uint32 ClearTime = GfGameUtil::GetClearNamedTime(InDataAcc.GetId(), GfGameManager::GetBattleDifficulty());
	mm::DateTime Time;

	Time.Minute = ClearTime / 60;
	Time.Second = ClearTime % 60;

	SetTime(Time);

	return true;
}

bool GfMenuCharDataAdapter::Update_Time_DriverPouchTime(const GfDataObjAcc& InDataAcc)
{
	if (InDataAcc.GetType() != GfObjType_Driver)
	{
		return false;
	}

	const GfDriverPouchData& PouchData = GfDataDriver::GetPouchData(InDataAcc.GetId(), Index);

	if (not PouchData.FavoriteItemId)
	{
		return false;
	}

	uint32 RemainingSeconds = mm::Math::Trunc(PouchData.Remaining);
	mm::DateTime Time;

	Time.Second = RemainingSeconds % 60;
	Time.Minute = (RemainingSeconds / 60) % 60;
	Time.Hour = RemainingSeconds / 3600;

	SetTime(Time);

	return true;
}
