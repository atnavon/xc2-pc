#include "StatusManager.h"

#include "Chara.h"
#include "EnvManager.h"
#include "HideManager.h"
#include "HideObj.h"
#include "LodManager.h"
#include "Manager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "QuestManager.h"
#include "SeqManager.h"
#include "SkipManager.h"
#include "UIManager.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gf/GfBdat_EVT_chg.h"
#include "gf/GfBdat_EVT_listList.h"
#include "gf/GfDataFlags.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfDataUtil.h"
#include "gf/GfGameCondition.h"
#include "gf/GfGameEvent.h"
#include "gf/GfGameMercenaries.h"
#include "gf/GfManager.h"
#include "gf/GfMercenariesCommon.h"
#include "gf/GfObjCommon.h"
#include "gf/GfSmallComAchievement.h"
#include "gf/GfSmallComAddMoney.h"
#include "gf/GfSmallComAddTrust.h"
#include "gf/GfSmallComMissionComplete.h"

event::StatusManager::StatusManager()
{
}

event::StatusManager::~StatusManager()
{
}

void event::StatusManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
			Init();
			break;
		case event::MessageType_ClearFirst:
			Clear();
			break;
	}
}

void event::StatusManager::Init()
{
	PendingChanges.Clear();

	Flags.Clear();
}

void event::StatusManager::Clear()
{
	PendingChanges.Clear();

	Flags.Clear();

	GfGameEvent::SetCancel(false);
}

bool event::StatusManager::Change(uint32 InChangeId)
{
	if (not Flags.Test(event::StatusManagerFlag_PendingChanges))
	{
		PendingChanges.Clear();

		for (uint32 IterListId : EVT_listList)
		{
			const char* SheetName = EVT_listList_chgSeat(IterListId);

			if (not mm::String::IsEmpty(SheetName))
			{
				const bdat::Sheet* Sheet = fw::BdatManager::GetSheet(SheetName);

				if (Sheet->IsValidRowId(InChangeId))
				{
					do
					{
						event::StatusChangeInfo& ChangeInfo = PendingChanges.Add();

						ChangeInfo.Type = (event::StatusChangeType)EVT_chg_chgType(InChangeId, Sheet);
						ChangeInfo.Id = EVT_chg_id(InChangeId, Sheet);
						ChangeInfo.Value0 = EVT_chg_value0(InChangeId, Sheet);
						ChangeInfo.Value1 = EVT_chg_value1(InChangeId, Sheet);
						ChangeInfo.String0 = EVT_chg_string0(InChangeId, Sheet);

						InChangeId++;
					}
					while (Sheet->IsValidRowId(InChangeId) and mm::String::IsEmpty(EVT_chg_chgName(InChangeId, Sheet)));

					break;
				}
			}
		}

		Flags.Set(event::StatusManagerFlag_PendingChanges);
	}

	for (auto Iter = PendingChanges.Iter(); Iter; ++Iter)
	{
		event::StatusChangeInfo& ChangeInfo = *Iter;

		if (not Change(ChangeInfo.Type, ChangeInfo.Id, ChangeInfo.Value0, ChangeInfo.Value1, 0, ChangeInfo.String0))
		{
			return false;
		}

		Iter.RemoveCurrent();
	}

	Flags.Clear(event::StatusManagerFlag_PendingChanges);

	return true;
}

bool event::StatusManager::Change(event::StatusChangeType InType, int32 InId, int32 InValue0, int32 InValue1, int32 InValue2, const char* InString0)
{
	switch (InType)
	{
		case event::StatusChangeType_Scenario:
		{
			GfDataUtil::SetScenario(InId);

			break;
		}
		case event::StatusChangeType_QuestStart:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			bool bResult;

			if (not event::QuestManager::Get().Start(InId, bResult))
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_QuestComplete:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::QuestManager::Get().Complete(InId, InValue0))
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_TownFlag8:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (InValue1 == 0)
			{
				GfDataFlags::Set(GfFlag8_Town_Start, InId, InValue0);
			}
			else if (InValue1 == 1)
			{
				GfDataFlags::Add(GfFlag8_Town_Start, InId, InValue0);
			}
			else
			{
				break;
			}

			break;
		}
		case event::StatusChangeType_TownFlag4:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (InValue1 == 0)
			{
				GfDataFlags::Set(GfFlag4_Town_Start, InId, InValue0);
			}
			else if (InValue1 == 1)
			{
				GfDataFlags::Add(GfFlag4_Town_Start, InId, InValue0);
			}
			else
			{
				break;
			}

			break;
		}
		case event::StatusChangeType_TownFlag1:
		{
			if (GfManager::IsExecModeTheater() and InId != 614)
			{
				break;
			}

			GfDataFlags::Set(GfFlag1_Town_Start, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_SysFlag8:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (InValue1 == 0)
			{
				GfDataFlags::Set(GfFlag8_Sys_Start, InId, InValue0);
			}
			else if (InValue1 == 1)
			{
				GfDataFlags::Add(GfFlag8_Sys_Start, InId, InValue0);
			}
			else
			{
				break;
			}

			break;
		}
		case event::StatusChangeType_SysFlag4:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (InValue1 == 0)
			{
				GfDataFlags::Set(GfFlag4_Sys_Start, InId, InValue0);
			}
			else if (InValue1 == 1)
			{
				GfDataFlags::Add(GfFlag4_Sys_Start, InId, InValue0);
			}
			else
			{
				break;
			}

			break;
		}
		case event::StatusChangeType_SysFlag1:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfDataFlags::Set(GfFlag1_Sys_Start, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_GenericFlag:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (InValue1 == 0)
			{
				GfDataFlags::Set(GfFlag8_Generic_Start, InId, InValue0);
			}
			else if (InValue1 == 1)
			{
				GfDataFlags::Add(GfFlag8_Generic_Start, InId, InValue0);
			}
			else
			{
				break;
			}

			break;
		}
		case event::StatusChangeType_KizunaFlag:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (InValue1 == 0)
			{
				GfDataFlags::Set(GfFlag2_Kizuna_Start, InId + 1, InValue0);
			}
			else if (InValue1 == 1)
			{
				GfDataFlags::Add(GfFlag2_Kizuna_Start, InId + 1, InValue0);
			}
			else
			{
				break;
			}

			break;
		}
		case event::StatusChangeType_MeetFlag:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfDataFlags::Set(GfFlag1_Meet_Start, InId, true);

			break;
		}
		case event::StatusChangeType_CommonWindow:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::UIManager::Get().OpenCommon(InId))
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_QuestEntryDisp:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::QuestManager::Get().Disp(InId, false))
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_QuestResultDisp:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::QuestManager::Get().Disp(InId, true))
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_EventNext:
		{
			if (event::Manager::Get().IsPlay())
			{
				event::SeqManager::Get().SetNextEvent(InId);
			}

			break;
		}
		case event::StatusChangeType_EventCancel:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfGameEvent::SetCancel(InId != 0);

			break;
		}
		case event::StatusChangeType_NpcHide:
		{
			event::HideManager::Get().HideObj(event::HideObjType_Npc, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_NpcRouteHide:
		{
			event::HideManager::Get().HideObj(event::HideObjType_RoutedNpc, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_MapObjHide:
		{
			event::HideManager::Get().HideObj(event::HideObjType_MapObj, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_MapEffectHide:
		{
			event::HideManager::Get().HideObj(event::HideObjType_Effect, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_MapSoundHide:
		{
			event::HideManager::Get().HideObj(event::HideObjType_Sound, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_MapPartHide:
		{
			event::HideManager::Get().HideObj(event::HideObjType_MapPart, InId, InValue0 != 0);

			break;
		}
		case event::StatusChangeType_MapPartAnimation:
		{
			event::LodManager::Get().PlayAnimation(InId, InValue0 != 0, InValue1 != 0);

			break;
		}
		case event::StatusChangeType_ItemReward:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::UIManager::Get().OpenGetItem(InId))
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_PartsOff:
		{
			SetDispPart(InId, InString0, false);

			break;
		}
		case event::StatusChangeType_PartsOn:
		{
			SetDispPart(InId, InString0, true);

			break;
		}
		case event::StatusChangeType_MoneyReward:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfSmallComAddMoney::Create(InValue0);

			break;
		}
		case event::StatusChangeType_TrustReward:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfSmallComAddTrust::Create(InId, InValue0);

			break;
		}
		case event::StatusChangeType_MercStart:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfGameMercenaries::SetMissionState(InId, GfMercenariesMissionState_Ready);

			break;
		}
		case event::StatusChangeType_MercEnd:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfSmallComMissionComplete::Create(InId);

			break;
		}
		case event::StatusChangeType_ExtParam:
		{
			SetEtcParam(InId, InString0, InValue0);

			break;
		}
		case event::StatusChangeType_FieldEnv:
		{
			event::EnvManager::Get().LoadFieldEnvironment();

			break;
		}
		case event::StatusChangeType_WeaponPartsOff:
		{
			SetDispWeaponPart(InId, InString0, false);

			break;
		}
		case event::StatusChangeType_WeaponPartsOn:
		{
			SetDispWeaponPart(InId, InString0, true);

			break;
		}
		case event::StatusChangeType_ShebaGold:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			GfSmallComAchievement::CreateTotal(GfStatsId_RinneGold, InValue0, GfBladeId_Rinne);

			break;
		}
		case event::StatusChangeType_BattleChallenge:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::UIManager::Get().OpenBattleChallengeUI())
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_NamedEnemy:
		{
			if (GfManager::IsExecModeTheater())
			{
				break;
			}

			if (not event::UIManager::Get().OpenNamedUI())
			{
				return false;
			}

			break;
		}
		case event::StatusChangeType_MapPartSwitch:
		{
			event::LodManager::Get().SetSwitch(InId, InValue0);

			break;
		}
	}

	return true;
}

bool event::StatusManager::Judge(event::StatusJudgeType InType, int32 InId, int32 InValue0, int32 InValue1, int32 InValue2, bool& bOutResult)
{
	switch (InType)
	{
		case event::StatusJudgeType_Scenario:
		{
			bOutResult = (uint32)InId <= GfDataUtil::GetScenario();

			break;
		}
		case event::StatusJudgeType_QuestEntry:
		{
			if (not GfManager::IsExecModeTheater())
			{
				if (not event::QuestManager::Get().Start(InId, bOutResult))
				{
					return false;
				}
			}

			break;
		}
		case event::StatusJudgeType_QuestStateMin:
		{
			if (not GfManager::IsExecModeTheater())
			{
				bOutResult = event::QuestManager::Get().GetState(InId) >= InValue0;
			}

			break;
		}
		case event::StatusJudgeType_QuestStateMinMax:
		{
			if (not GfManager::IsExecModeTheater())
			{
				bOutResult = mm::Math::IsWithin(event::QuestManager::Get().GetState(InId), InValue0, InValue1);
			}

			break;
		}
		case event::StatusJudgeType_QuestComplete:
		{
			if (not GfManager::IsExecModeTheater())
			{
				bOutResult = event::QuestManager::Get().Complete(InId, InValue0) == (InValue1 != 0);
			}

			break;
		}
		case event::StatusJudgeType_TownFlag8:
		{
			bOutResult = GfDataFlags::Get(GfFlag8_Town_Start, InId) >= InValue0;

			break;
		}
		case event::StatusJudgeType_TownFlag4:
		{
			bOutResult = GfDataFlags::Get(GfFlag4_Town_Start, InId) >= InValue0;

			break;
		}
		case event::StatusJudgeType_TownFlag1:
		{
			bOutResult = GfDataFlags::Get(GfFlag1_Town_Start, InId) == InValue0;

			break;
		}
		case event::StatusJudgeType_SysFlag8:
		{
			bOutResult = GfDataFlags::Get(GfFlag8_Sys_Start, InId) >= InValue0;

			break;
		}
		case event::StatusJudgeType_SysFlag4:
		{
			bOutResult = GfDataFlags::Get(GfFlag4_Sys_Start, InId) >= InValue0;

			break;
		}
		case event::StatusJudgeType_SysFlag1:
		{
			bOutResult = GfDataFlags::Get(GfFlag1_Sys_Start, InId) == InValue0;

			break;
		}
		case event::StatusJudgeType_GenericFlag:
		{
			bOutResult = GfDataFlags::Get(GfFlag8_Generic_Start, InId) == InValue0;

			break;
		}
		case event::StatusJudgeType_MeetFlag:
		{
			bOutResult = GfDataFlags::Get(GfFlag1_Meet_Start, InId);

			break;
		}
		case event::StatusJudgeType_Condition:
		{
			bOutResult = GfGameCondition::IsCondition(InId);

			break;
		}
		case event::StatusJudgeType_FieldSkill:
		{
			if (not GfManager::IsExecModeTheater())
			{
				if (not event::UIManager::Get().OpenFieldSkill(InId, bOutResult))
				{
					return false;
				}
			}

			break;
		}
		case event::StatusJudgeType_Shop:
		{
			if (not GfManager::IsExecModeTheater())
			{
				if (not event::UIManager::Get().OpenShop(InId, bOutResult))
				{
					return false;
				}
			}

			break;
		}
		case event::StatusJudgeType_MercStateMin:
		{
			bOutResult = GfDataMercenaries::GetMissionState(InId) >= InValue0;

			break;
		}
		case event::StatusJudgeType_MercStateMinMax:
		{
			bOutResult = mm::Math::IsWithin(GfDataMercenaries::GetMissionState(InId), InValue0, InValue1);

			break;
		}
		default:
		{
			MM_UNREACHABLE();
		}
	}

	return true;
}

void event::StatusManager::SetDispPart(uint32 InCharaId, const char* InName, bool bInEnable)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	event::ObjectCharacter* CharacterObject = nullptr;

	if (event::ObjectCharacter* DriverCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, InCharaId))
	{
		CharacterObject = DriverCharacterObject;
	}
	else if (event::ObjectCharacter* BladeCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Blade, InCharaId))
	{
		CharacterObject = BladeCharacterObject;
	}
	else if (event::ObjectCharacter* NpcCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Npc, InCharaId))
	{
		CharacterObject = NpcCharacterObject;
	}
	else if (event::ObjectCharacter* EnemyCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Enemy, InCharaId))
	{
		CharacterObject = EnemyCharacterObject;
	}

	if (CharacterObject)
	{
		CharacterObject->GetCharacter()->SetDispPart(InName, bInEnable);
	}
}

void event::StatusManager::SetDispWeaponPart(uint32 InCharaId, const char* InName, bool bInEnable)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	event::ObjectCharacter* CharacterObject = nullptr;

	if (event::ObjectCharacter* DriverCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, InCharaId))
	{
		CharacterObject = DriverCharacterObject;
	}
	else if (event::ObjectCharacter* BladeCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Blade, InCharaId))
	{
		CharacterObject = BladeCharacterObject;
	}

	if (CharacterObject)
	{
		CharacterObject->GetCharacter()->SetDispWeaponPart(InName, bInEnable);
	}
}

void event::StatusManager::SetEtcParam(uint32 InCharaId, const char* InName, float InParam)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	event::ObjectCharacter* CharacterObject = nullptr;

	if (event::ObjectCharacter* DriverCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, InCharaId))
	{
		CharacterObject = DriverCharacterObject;
	}
	else if (event::ObjectCharacter* BladeCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Blade, InCharaId))
	{
		CharacterObject = BladeCharacterObject;
	}
	else if (event::ObjectCharacter* NpcCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Npc, InCharaId))
	{
		CharacterObject = NpcCharacterObject;
	}
	else if (event::ObjectCharacter* EnemyCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Enemy, InCharaId))
	{
		CharacterObject = EnemyCharacterObject;
	}

	if (CharacterObject)
	{
		CharacterObject->GetCharacter()->SetEtcParam(InName, InParam);
	}
}

bool event::StatusManager::IsPneumaNameHikari() const
{
	return GfDataFlags::Get(GfFlag1_PneumaNameHikari);
}
