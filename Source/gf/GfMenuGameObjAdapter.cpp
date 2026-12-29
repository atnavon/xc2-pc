#include "GfMenuGameObjAdapter.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfComBehaviorEnemy.h"
#include "GfDataBlade.h"
#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfGameVisible.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMomoManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjPropertyBlade.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjPropertyEnemy.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"

#include "btl/ArtsData.h"
#include "btl/ElementalComboManager.h"
#include "btl/Utility.h"

#include "mm/Function.h"

#include "ui/Str.h"

class GfMenuGameObjPartyDriverConverter : public IGfMenuGameObjConverter
{
public:
	MM_RTTI_CHILD(GfMenuGameObjPartyDriverConverter, IGfMenuGameObjConverter);

	virtual GfObjHandle GetGameObjHandle() override
	{
		return GfGameParty::GetHandleDriver(PartyIndex);
	}

	uint32 PartyIndex = NO_INDEX;
};

class GfMenuGameObjPartyBladeConverter : public IGfMenuGameObjConverter
{
public:
	MM_RTTI_CHILD(GfMenuGameObjPartyBladeConverter, IGfMenuGameObjConverter);

	virtual GfObjHandle GetGameObjHandle() override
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

		return GfMenuObjUtil::GetBladeHandleFromPartySlot(CheckPartyIndex, BladeSlot, bBeforeBattle);
	}

	uint32 PartyIndex = NO_INDEX;
	uint32 BladeSlot = NO_INDEX;
	bool bBeforeBattle = false;
};

class GfMenuGameObjTargetEnemyConverter : public IGfMenuGameObjConverter
{
public:
	MM_RTTI_CHILD(GfMenuGameObjTargetEnemyConverter, IGfMenuGameObjConverter);

	virtual GfObjHandle GetGameObjHandle() override
	{
		return GfMenuManager::GetTargetObjHandle();
	}
};

GfMenuGameObjAdapter* GfMenuGameObjAdapter::Create(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, GfObjHandle InGameObjHandle, bool bInAutoUpdate)
{
	bool (GfMenuGameObjAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;
	bool bAlwaysActive = true;

	switch (InMode)
	{
		case GfMenuGameObjAdapterMode_Num_Hp:
			Callback = &GfMenuGameObjAdapter::Update_Num_Hp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = mm::Math::Max(GF_DRIVER_HP_MAX, GF_ENEMY_HP_MAX);
			break;
		case GfMenuGameObjAdapterMode_Disp_Battle:
			Callback = &GfMenuGameObjAdapter::Update_Disp_Battle;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_InfoBody:
			Callback = &GfMenuGameObjAdapter::Update_Disp_InfoBody;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			bAlwaysActive = false;
			break;
		case GfMenuGameObjAdapterMode_Disp_Info:
			Callback = &GfMenuGameObjAdapter::Update_Disp_Info;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			bAlwaysActive = false;
			break;
		case GfMenuGameObjAdapterMode_Img_InfoIcon:
			Callback = &GfMenuGameObjAdapter::Update_Img_InfoIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Disp_Target:
			Callback = &GfMenuGameObjAdapter::Update_Disp_Target;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_Access:
			Callback = &GfMenuGameObjAdapter::Update_Disp_Access;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Num_EnemyLevel:
			Callback = &GfMenuGameObjAdapter::Update_Num_EnemyLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ENEMY_LEVEL_MAX;
			break;
		case GfMenuGameObjAdapterMode_Text_EnemyArtsName:
			Callback = &GfMenuGameObjAdapter::Update_Text_EnemyArtsName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuGameObjAdapterMode_Num_EnemyArtsId:
			Callback = &GfMenuGameObjAdapter::Update_Num_EnemyArtsId;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = UINT16_MAX;
			break;
		case GfMenuGameObjAdapterMode_Text_EnemyElemComboName:
			Callback = &GfMenuGameObjAdapter::Update_Text_EnemyElemComboName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyAggressive:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyAggressive;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyLink:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyLink;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyArts:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyArts;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Img_EnemyFightComboIcon:
			Callback = &GfMenuGameObjAdapter::Update_Img_EnemyFightComboIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Text_EnemyFightComboName:
			Callback = &GfMenuGameObjAdapter::Update_Text_EnemyFightComboName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuGameObjAdapterMode_Num_EnemyFightComboTime:
			Callback = &GfMenuGameObjAdapter::Update_Num_EnemyFightComboTime;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyFightComboSuspend:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyFightComboSuspend;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Num_EnemyElemComboLevel:
			Callback = &GfMenuGameObjAdapter::Update_Num_EnemyElemComboLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 2;
			break;
		case GfMenuGameObjAdapterMode_Num_EnemyElemComboTime:
			Callback = &GfMenuGameObjAdapter::Update_Num_EnemyElemComboTime;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyElemComboState:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyElemComboState;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Img_EnemyElemComboAttrIcon:
			Callback = &GfMenuGameObjAdapter::Update_Img_EnemyElemComboAttrIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Col_EnemyElemComboAttrColor:
			Callback = &GfMenuGameObjAdapter::Update_Col_EnemyElemComboAttrColor;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyElemComboSuspend:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyElemComboSuspend;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Img_EnemyWeakAttrIcon:
			Callback = &GfMenuGameObjAdapter::Update_Img_EnemyWeakAttrIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyResAttrOn:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyResAttrOn;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyResAttrTarget:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyResAttrTarget;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyResAttrBurst:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyResAttrBurst;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Img_EnemyResAttrHp:
			Callback = &GfMenuGameObjAdapter::Update_Img_EnemyResAttrHp;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Num_EnemyElementalEffectType:
			Callback = &GfMenuGameObjAdapter::Update_Num_EnemyElementalEffectType;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = UINT16_MAX;
			break;
		case GfMenuGameObjAdapterMode_Img_EnemyTypeIcon:
			Callback = &GfMenuGameObjAdapter::Update_Img_EnemyTypeIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Img_EnemyScout:
			Callback = &GfMenuGameObjAdapter::Update_Img_EnemyScout;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyAngry:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyAngry;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_EnemyAwake:
			Callback = &GfMenuGameObjAdapter::Update_Disp_EnemyAwake;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Num_BladeKizuna:
			Callback = &GfMenuGameObjAdapter::Update_Num_BladeKizuna;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 7;
			break;
		case GfMenuGameObjAdapterMode_Num_BladeArts:
			Callback = &GfMenuGameObjAdapter::Update_Num_BladeArts;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuGameObjAdapterMode_Num_BladeArtsLevel:
			Callback = &GfMenuGameObjAdapter::Update_Num_BladeArtsLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 4;
			break;
		case GfMenuGameObjAdapterMode_Num_BladeChangeRecast:
			Callback = &GfMenuGameObjAdapter::Update_Num_BladeChangeRecast;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuGameObjAdapterMode_Num_BladeAwakeningRemaining:
			Callback = &GfMenuGameObjAdapter::Update_Num_AwakeningRemaining;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 100;
			break;
		case GfMenuGameObjAdapterMode_Disp_BladeCurrent:
			Callback = &GfMenuGameObjAdapter::Update_Disp_BladeDispCurrent;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameObjAdapterMode_Disp_BladeComboReady:
			Callback = &GfMenuGameObjAdapter::Update_Disp_BladeComboReady;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuGameObjAdapter* Adapter = mm::New<GfMenuGameObjAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bAlwaysActive, bInAutoUpdate);

	Adapter->ObjHandle = InGameObjHandle;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuGameObjAdapter* GfMenuGameObjAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, IGfMenuGameObjConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfObjHandle ObjHandle = InConverter->GetGameObjHandle();
	GfMenuGameObjAdapter* Adapter = GfMenuGameObjAdapter::Create(InObjHandle, InMode, ObjHandle, bInAutoUpdate);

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

GfMenuGameObjAdapter* GfMenuGameObjAdapter::CreateFromPartyDriver(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, uint32 InPartyIndex, bool bInAutoUpdate)
{
	GfMenuGameObjPartyDriverConverter* Converter = mm::New<GfMenuGameObjPartyDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->PartyIndex = InPartyIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuGameObjAdapter* GfMenuGameObjAdapter::CreateFromPartyBlade(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, uint32 InPartyIndex, uint32 InBladeSlot, bool bInAutoUpdate, bool bInBeforeBattle)
{
	GfMenuGameObjPartyBladeConverter* Converter = mm::New<GfMenuGameObjPartyBladeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->PartyIndex = InPartyIndex;
	Converter->BladeSlot = InBladeSlot;
	Converter->bBeforeBattle = bInBeforeBattle;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuGameObjAdapter* GfMenuGameObjAdapter::CreateFromTargetEnemy(ui::ObjHandle InObjHandle, GfMenuGameObjAdapterMode InMode, bool bInAutoUpdate)
{
	GfMenuGameObjTargetEnemyConverter* Converter = mm::New<GfMenuGameObjTargetEnemyConverter>(MM_TAG_ALLOC(GfMem_Program));

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuGameObjAdapter::GfMenuGameObjAdapter(ui::ObjPlugin* InPlugin, bool bInAlwaysActive, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, bInAlwaysActive, bInAutoUpdate)
{
}

GfMenuGameObjAdapter::~GfMenuGameObjAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuGameObjAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		ChangeGameObj(Converter->GetGameObjHandle());
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (ObjHandle)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuGameObjAdapter::ChangeGameObj(GfObjHandle InObjHandle)
{
	if (ObjHandle != InObjHandle)
	{
		ObjHandle = InObjHandle;

		SetUpdate();
	}
}

void GfMenuGameObjAdapter::ChangePartyDriver(uint32 InPartyIndex)
{
	if (GfMenuGameObjPartyDriverConverter* PartyDriverConverter = mm::RTTI::Cast<GfMenuGameObjPartyDriverConverter>(Converter))
	{
		PartyDriverConverter->PartyIndex = InPartyIndex;
	}
}

void GfMenuGameObjAdapter::ChangePartyBlade(uint32 InPartyIndex, uint32 InBladeSlot)
{
	if (GfMenuGameObjPartyBladeConverter* PartyBladeConverter = mm::RTTI::Cast<GfMenuGameObjPartyBladeConverter>(Converter))
	{
		PartyBladeConverter->PartyIndex = InPartyIndex;
		PartyBladeConverter->BladeSlot = InBladeSlot;
	}
}

void GfMenuGameObjAdapter::SetIndex(int32 InIndex)
{
	Index = InIndex;
}

bool GfMenuGameObjAdapter::Update_Num_Hp()
{
	uint32 Hp;

	if (not GfGameUtil::GetHpForUI(ObjHandle, Hp))
	{
		return false;
	}

	uint32 HpMax;

	if (not GfGameUtil::GetMaxHpForUI(ObjHandle, HpMax))
	{
		return false;
	}

	SetNumberMax(HpMax);
	SetNumber(Hp);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_Battle()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() == GfObjType_Enemy)
	{
		return true;
	}

	if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(ObjHandle))
	{
		return PropertyCharacter->bBattle;
	}

	return false;
}

bool GfMenuGameObjAdapter::Update_Disp_InfoBody()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (not ObjAcc.TestAttribute(GfObjAttributeFlag_Info) and not GfGameVisible::IsVisible(ObjHandle))
	{
		return false;
	}

	if (ObjAcc.GetType() == GfObjType_Enemy and GfMenuManager::IsBattleState(GfMenuBattleState_Battle))
	{
		if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(ObjHandle))
		{
			if (ObjHandle == GfMenuManager::GetTargetObjHandle())
			{
				if (PropertyCharacter->bBattle)
				{
					return false;
				}
			}
			else
			{
				if (not PropertyCharacter->bBattle)
				{
					return false;
				}
			}
		}
		else
		{
			return false;
		}
	}

	if (ObjHandle == GfMenuManager::GetTargetObjHandle())
	{
		return true;
	}

	if (not GfGameUtil::IsUINameDistance(ObjHandle))
	{
		return false;
	}

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_Info()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (not ObjAcc.TestAttribute(GfObjAttributeFlag_Info) and not GfGameVisible::IsVisible(ObjHandle))
	{
		return false;
	}

	if (not GfGameUtil::IsUIIconDistance(ObjHandle))
	{
		return false;
	}

	return true;
}

bool GfMenuGameObjAdapter::Update_Img_InfoIcon()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (not ObjAcc.TestAttribute(GfObjAttributeFlag_Info) and not GfGameVisible::IsVisible(ObjHandle))
	{
		return false;
	}

	uint32 IconId = GfGameUtil::GetUIIconId(ObjHandle);

	if (IconId == NO_INDEX)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	if (not GfGameUtil::IsUIIconDistance(ObjHandle))
	{
		return false;
	}

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_Target()
{
	return ObjHandle == GfMenuManager::GetTargetObjHandle();
}

bool GfMenuGameObjAdapter::Update_Disp_Access()
{
	return ObjHandle == GfMenuManager::GetAccessObjHandle();
}

bool GfMenuGameObjAdapter::Update_Num_EnemyLevel()
{
	GfDataObjAcc DataAcc(ObjHandle);

	if (not DataAcc.IsValid())
	{
		return false;
	}

	SetNumber(DataAcc.GetLevel());

	return true;
}

bool GfMenuGameObjAdapter::Update_Text_EnemyArtsName()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ArtsId)
	{
		return false;
	}

	if (PropertyEnemy->ArtsType != btl::ArtsDataType_Enemy)
	{
		return false;
	}

	ui::Str ArtsName = GfMenuObjUtil::GetEnemyArtsName(PropertyEnemy->ArtsId);

	if (not ArtsName)
	{
		return false;
	}

	SetText(ArtsName);

	return true;
}

bool GfMenuGameObjAdapter::Update_Num_EnemyArtsId()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	SetNumber(PropertyEnemy->ArtsId | (PropertyEnemy->ArtsType << 16));

	return true;
}

bool GfMenuGameObjAdapter::Update_Text_EnemyElemComboName()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ElementalComboId)
	{
		return false;
	}

	ui::Str ClassName = GfMenuObjUtil::GetElementalComboName(PropertyEnemy->ElementalComboId);

	if (not ClassName)
	{
		return false;
	}

	SetText(ClassName);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyAggressive()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	if (ObjAcc.IsDestroy() or ObjAcc.TestFlag(GfObjFlag_Out))
	{
		return false;
	}

	GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(ObjHandle);

	if (not ObjSetup)
	{
		return false;
	}

	return CHR_EnArrange_Detects(ObjSetup->ArrangeId) != 0;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyLink()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	if (ObjAcc.IsDestroy() or ObjAcc.TestFlag(GfObjFlag_Out))
	{
		return false;
	}

	GfComBehaviorEnemy* BehaviorComponent = ObjAcc.GetObj()->GetBehaviorEnemyComponent();

	if (not BehaviorComponent)
	{
		return false;
	}

	return BehaviorComponent->IsParty();
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyArts()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ArtsId)
	{
		return false;
	}

	return true;
}

bool GfMenuGameObjAdapter::Update_Img_EnemyFightComboIcon()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (PropertyEnemy->FightComboType == btl::FightComboType_None)
	{
		return false;
	}

	SetNumber(PropertyEnemy->FightComboType - 1);

	return true;
}

bool GfMenuGameObjAdapter::Update_Text_EnemyFightComboName()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (PropertyEnemy->FightComboType == btl::FightComboType_None)
	{
		return false;
	}

	SetText(GfMenuObjUtil::GetFightComboName(PropertyEnemy->FightComboType));

	return true;
}

bool GfMenuGameObjAdapter::Update_Num_EnemyFightComboTime()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	SetNumber(PropertyEnemy->FightComboTime * 100.0f);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyFightComboSuspend()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	return PropertyEnemy->bFightComboSuspend;
}

bool GfMenuGameObjAdapter::Update_Num_EnemyElemComboLevel()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ElementalComboId)
	{
		return false;
	}

	SetNumber(PropertyEnemy->ElementalComboStage - 1);

	return true;
}

bool GfMenuGameObjAdapter::Update_Num_EnemyElemComboTime()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ElementalComboId)
	{
		return false;
	}

	if (PropertyEnemy->ElementalComboStage == btl::ELEM_COMBO_STAGE_MAX)
	{
		return false;
	}

	SetNumber(PropertyEnemy->ElementalComboTimeRatio * 100.0f);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyElemComboState()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ElementalComboId)
	{
		return false;
	}

	return true;
}

bool GfMenuGameObjAdapter::Update_Img_EnemyElemComboAttrIcon()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ElementalComboId)
	{
		return false;
	}

	GfAttribute Attribute = GfMenuObjUtil::GetElementalComboAttribute(PropertyEnemy->ElementalComboId);

	SetNumber(Attribute);

	return true;
}

bool GfMenuGameObjAdapter::Update_Col_EnemyElemComboAttrColor()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->ElementalComboId)
	{
		return false;
	}

	const char* ColorName = GfMenuObjUtil::GetElementalComboAttributeColor(PropertyEnemy->ElementalComboId);

	if (not ColorName)
	{
		return false;
	}

	SetColor(ColorName);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyElemComboSuspend()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	return PropertyEnemy->bElementalComboSuspend;
}

bool GfMenuGameObjAdapter::Update_Img_EnemyWeakAttrIcon()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	SetNumber(PropertyEnemy->WeakAttribute);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyResAttrOn()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if ((uint32)Index >= PropertyEnemy->ChainAttackResistantAttributes.GetSize())
	{
		return false;
	}

	GfAttribute Attribute = PropertyEnemy->ChainAttackResistantAttributes[Index];
	GfEnemyAttributeInfo& AttributeInfo = PropertyEnemy->AttributeInfos[Attribute];

	return AttributeInfo.Flags.Test(GfEnemyAttributeFlag_Resistant);
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyResAttrTarget()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if ((uint32)Index >= PropertyEnemy->ChainAttackResistantAttributes.GetSize())
	{
		return false;
	}

	GfAttribute Attribute = PropertyEnemy->ChainAttackResistantAttributes[Index];
	GfEnemyAttributeInfo& AttributeInfo = PropertyEnemy->AttributeInfos[Attribute];

	if (AttributeInfo.Flags.Test(GfEnemyAttributeFlag_Burst))
	{
		return false;
	}

	return AttributeInfo.Flags.Test(GfEnemyAttributeFlag_Target);
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyResAttrBurst()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if ((uint32)Index >= PropertyEnemy->ChainAttackResistantAttributes.GetSize())
	{
		return false;
	}

	GfAttribute Attribute = PropertyEnemy->ChainAttackResistantAttributes[Index];
	GfEnemyAttributeInfo& AttributeInfo = PropertyEnemy->AttributeInfos[Attribute];

	return AttributeInfo.Flags.Test(GfEnemyAttributeFlag_Burst);
}

bool GfMenuGameObjAdapter::Update_Img_EnemyResAttrHp()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if ((uint32)Index >= PropertyEnemy->ChainAttackResistantAttributes.GetSize())
	{
		return false;
	}

	GfAttribute Attribute = PropertyEnemy->ChainAttackResistantAttributes[Index];
	GfEnemyAttributeInfo& AttributeInfo = PropertyEnemy->AttributeInfos[Attribute];

	SetNumber(4 * Attribute - 1 - AttributeInfo.Hp);

	return true;
}

bool GfMenuGameObjAdapter::Update_Num_EnemyElementalEffectType()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	SetNumber(PropertyEnemy->ElementalEffectType);

	return true;
}

bool GfMenuGameObjAdapter::Update_Img_EnemyTypeIcon()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	uint32 ImageIndex;

	if (GfMenuObjUtil::IsEnemyBoss(ObjHandle))
	{
		ImageIndex = 2;
	}
	else if (GfMenuObjUtil::IsEnemyNamed(ObjHandle))
	{
		ImageIndex = 1;
	}
	else
	{
		ImageIndex = 0;
	}

	SetNumber(ImageIndex);

	return true;
}

bool GfMenuGameObjAdapter::Update_Img_EnemyScout()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	if (not PropertyEnemy->bScout)
	{
		return false;
	}

	SetNumber(0);

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyAngry()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	return PropertyEnemy->bAngry;
}

bool GfMenuGameObjAdapter::Update_Disp_EnemyAwake()
{
	GfObjPropertyEnemy* PropertyEnemy = GfObjUtil::GetPropertyEnemy(ObjHandle);

	if (not PropertyEnemy)
	{
		return false;
	}

	return PropertyEnemy->bElementalAwake;
}

bool GfMenuGameObjAdapter::Update_Num_BladeKizuna()
{
	GfObjPropertyBlade* PropertyBlade = GfObjUtil::GetPropertyBlade(ObjHandle);

	if (not PropertyBlade)
	{
		return false;
	}

	uint32 KizunaStage = btl::Utility::GetKizunaStage(PropertyBlade->Kizuna, nullptr);

	SetNumber(KizunaStage + 1);

	return true;
}

bool GfMenuGameObjAdapter::Update_Num_BladeArts()
{
	GfObjPropertyBlade* PropertyBlade = GfObjUtil::GetPropertyBlade(ObjHandle);

	if (not PropertyBlade)
	{
		return false;
	}

	int32 Number;

	if (Index == PropertyBlade->SpAttackLevel)
	{
		Number = mm::Math::Trunc(PropertyBlade->SpAttackRecastRate * 100.0f);
	}
	else if (Index > PropertyBlade->SpAttackLevel)
	{
		Number = 0;
	}
	else
	{
		Number = GetNumberMax();
	}

	SetNumber(Number);

	return Number > 0;
}

bool GfMenuGameObjAdapter::Update_Num_BladeArtsLevel()
{
	GfObjPropertyBlade* PropertyBlade = GfObjUtil::GetPropertyBlade(ObjHandle);

	if (not PropertyBlade)
	{
		return false;
	}

	SetNumber(PropertyBlade->SpAttackLevel);

	return true;
}

bool GfMenuGameObjAdapter::Update_Num_BladeChangeRecast()
{
	if (GfMenuManager::IsBattleState(GfMenuBattleState_Awakening))
	{
		GfDataObjAcc DataAcc(ObjHandle);

		if (not DataAcc.IsValid())
		{
			return false;
		}

		uint32 BladeId = DataAcc.GetId();

		if (BladeId == GfBladeId_Pneuma)
		{
			if (GfMenuManager::IsBattleState(GfMenuBattleState_ChainAttack))
			{
				SetNumber(100);

				return true;
			}
		}
		else
		{
			uint32 DriverId = GfDataBlade::GetDriverId(BladeId);

			if (not DriverId and GfMomoManager::IsMomo(BladeId))
			{
				DriverId = GfDataBlade::GetDriverId(GfMomoManager::GetOtherBladeId(BladeId));
			}

			if (DriverId == GfDataBlade::GetDriverId(GfBladeId_Pneuma))
			{
				SetNumber(0);

				return false;
			}
		}
	}

	GfObjPropertyBlade* BladeProperty = GfObjUtil::GetPropertyBlade(ObjHandle);

	if (not BladeProperty)
	{
		return false;
	}

	SetNumber(mm::Math::Trunc(BladeProperty->CoolTimeRatio * 100.0f));

	return BladeProperty->CoolTimeRatio > 0.0f;
}

bool GfMenuGameObjAdapter::Update_Num_AwakeningRemaining()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (not GfMenuManager::IsBattleState(GfMenuBattleState_Awakening))
	{
		return false;
	}

	if (ObjAcc.GetId() != GfBladeId_Pneuma)
	{
		return false;
	}

	if (GfMenuManager::IsBattleState(GfMenuBattleState_ChainAttack))
	{
		return false;
	}

	SetNumber(mm::Math::Trunc(GfMenuReference::GetAwakeningRemainingTimeRatio() * 100.0f));

	return true;
}

bool GfMenuGameObjAdapter::Update_Disp_BladeDispCurrent()
{
	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	if (GfMenuManager::IsBattleState(GfMenuBattleState_ChainAttack))
	{
		if (GfMenuReference::GetChainAttackActionPartyIndex() != NO_INDEX)
		{
			return false;
		}
	}

	return ObjHandle == GfGameParty::GetHandleBlade(0);
}

bool GfMenuGameObjAdapter::Update_Disp_BladeComboReady()
{
	if (GfMenuManager::IsBattleState(GfMenuBattleState_ChainAttack))
	{
		return false;
	}

	GfObjPropertyBlade* BladeProperty = GfObjUtil::GetPropertyBlade(ObjHandle);

	if (not BladeProperty)
	{
		return false;
	}

	return BladeProperty->bFightComboOpportunity or BladeProperty->bElementalComboOpportunity;
}
