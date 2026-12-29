#include "GfGameUtil.h"

#include "GfAppendHandles.h"
#include "GfAppendWire.h"
#include "GfArenaBattle.h"
#include "GfArenaUtil.h"
#include "GfBdat_BLD_ReleaceReward.h"
#include "GfBdat_BTL_Bl_KizunaLinkSet.h"
#include "GfBdat_BTL_Grow.h"
#include "GfBdat_BTL_NamedList.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_CHR_EnParamTable.h"
#include "GfBdat_FLD_AchievementList.h"
#include "GfBdat_FLD_DevelopmentLevel.h"
#include "GfBdat_FLD_DoorGimmick.h"
#include "GfBdat_FLD_ElevatorGimmick.h"
#include "GfBdat_FLD_EnemyPop.h"
#include "GfBdat_FLD_EventPop.h"
#include "GfBdat_FLD_FieldSkillSetting.h"
#include "GfBdat_FLD_IdeaTable.h"
#include "GfBdat_FLD_JumpGimmick.h"
#include "GfBdat_FLD_LandmarkPop.h"
#include "GfBdat_FLD_MapGimmick.h"
#include "GfBdat_FLD_maplist.h"
#include "GfBdat_FLD_NpcPop.h"
#include "GfBdat_FLD_OwnerBonus.h"
#include "GfBdat_FLD_OwnerBonusParam.h"
#include "GfBdat_FLD_WarpGimmick.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_ITM_BoosterList.h"
#include "GfBdat_ITM_HanaAssist.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_PcEquip.h"
#include "GfBdat_MNU_Tutorial.h"
#include "GfBdat_MSG_fld_actionwindow.h"
#include "GfBdat_MSG_fld_gmkname.h"
#include "GfBdat_RSC_BgmCondition.h"
#include "GfBdat_RSC_BgmList.h"
#include "GfBdat_RSC_En.h"
#include "GfBdat_RSC_TboxList.h"
#include "GfBladeCreate.h"
#include "GfComBehaviorEnemy.h"
#include "GfComBehaviorEvent.h"
#include "GfComBehaviorNpc.h"
#include "GfComProperty.h"
#include "GfComPropertyPc.h"
#include "GfDataAchievement.h"
#include "GfDataAoc.h"
#include "GfDataBlade.h"
#include "GfDataBladeCreate.h"
#include "GfDataDevelop.h"
#include "GfDataDriver.h"
#include "GfDataDriverArts.h"
#include "GfDataDriverSkill.h"
#include "GfDataEnemy.h"
#include "GfDataEvent.h"
#include "GfDataFieldSkill.h"
#include "GfDataFlags.h"
#include "GfDataHana.h"
#include "GfDataIdea.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataMercenaries.h"
#include "GfDataMob.h"
#include "GfDataNanakoori.h"
#include "GfDataNpc.h"
#include "GfDataObjAcc.h"
#include "GfDataShop.h"
#include "GfDataUtil.h"
#include "GfEquipUtil.h"
#include "GfEventManager.h"
#include "GfFieldGimmick.h"
#include "GfFieldManager.h"
#include "GfFieldTime.h"
#include "GfFieldWeather.h"
#include "GfGameArena.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameEvent.h"
#include "GfGameInsideBattleLock.h"
#include "GfGameManager.h"
#include "GfGameMercenaries.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfGameTarget.h"
#include "GfGameVisible.h"
#include "GfGameVoice.h"
#include "GfItemUtil.h"
#include "GfMenuFieldSkill.h"
#include "GfMercenariesCommon.h"
#include "GfMessage.h"
#include "GfMomoManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjSetup.h"
#include "GfObjSetupEnemy.h"
#include "GfObjSetupGimmick.h"
#include "GfObjSetupMob.h"
#include "GfObjSetupNpc.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"
#include "GfQuestManager.h"
#include "GfQuestTarget.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComAddIdea.h"
#include "GfSmallComAddMoney.h"
#include "GfSmallComCurrentBlade.h"
#include "GfSmallComFieldSkill.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComLevelUpDevelop.h"
#include "GfSmallComMaximumHeal.h"
#include "GfSmallComObjAlpha.h"
#include "GfSmallComPartyChange.h"
#include "GfSmallComPopup.h"

#include "bdat/Sheet.h"

#include "btl/DataManager.h"

#include "fw/BdatManager.h"

#include "gmk/Manager.h"
#include "gmk/Obj.h"
#include "gmk/ObjCollection.h"
#include "gmk/ObjDoor.h"
#include "gmk/ObjElevator.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjEnemyWave.h"
#include "gmk/ObjEvent.h"
#include "gmk/ObjJump.h"
#include "gmk/ObjMapGimmick.h"
#include "gmk/ObjRoutedEnemy.h"
#include "gmk/ObjSalvageLocator.h"
#include "gmk/ObjTreasureBox.h"
#include "gmk/ObjWarp.h"
#include "gmk/Util.h"

#include "mm/Path.h"

#include "navi/Obj.h"

#include "tl/TitleMain.h"

#include "ui/Str.h"

void GfGameUtil::SetGameObjWait(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjUtil::SetFlag(InObjHandle, GfObjFlag_Waiting, bInEnable);

	mm::InlineVector<GfObjHandle, 768> FollowObjHandles;

	if (GfObjManager::GetFollowObj(FollowObjHandles, InObjHandle))
	{
		for (GfObjHandle FollowObjHandle : FollowObjHandles)
		{
			SetGameObjWait(FollowObjHandle, bInEnable);
		}
	}
}

bool GfGameUtil::IsGameObjWait(GfObjHandle InObjHandle)
{
	return GfObjUtil::TestFlag(InObjHandle, GfObjFlag_Waiting);
}

bool GfGameUtil::IsEnableDeleteObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	return not ObjAcc.IsBattle();
}

void GfGameUtil::ChangeStopLayer(GfObjHandle InObjHandle, bool bInStop)
{
	GfObjAcc ObjAcc(InObjHandle);
	GfObj* Obj = ObjAcc.GetObj();

	if (not Obj)
	{
		return;
	}

	GfObjLayer StopLayer = bInStop ? GfObjLayer_Stop1 : GfObjLayer_Game1;
	GfObjLayer ObjLayer = ObjAcc.GetLayer();
	GfObjLayer ObjBaseLayer = GfObjUtil::GetBaseLayer(ObjLayer);

	if (ObjBaseLayer != StopLayer and not GfObjUtil::GetParentHandle(InObjHandle))
	{
		GfObjLayer NewLayer = StopLayer + (ObjLayer - ObjBaseLayer);

		for (fw::UpdatableObj* ChildObj : Obj->GetChildObjects())
		{
			mm::RTTI::Cast<GfObj>(ChildObj)->ChangeLayer(NewLayer);
		}

		Obj->ChangeLayer(NewLayer);
	}
}

template <uint32 TCount, uint32 TCountEx>
static bool CheckPrecious(uint32 InPreciousItemId, const GfItemData(&InItemList)[TCount], const GfItemData(&InItemListEx)[TCountEx])
{
	GfItemType Type;
	uint32 Index;

	if (not GfDataItem::GetItemType(Type, Index, InPreciousItemId))
	{
		return false;
	}

	uint32 Count = 0;

	for (uint32 i = 0; i < TCount; ++i)
	{
		if (InItemList[i].Index == Index)
		{
			Count += InItemList[i].Count;
		}
	}

	for (uint32 i = 0; i < TCountEx; ++i)
	{
		if (InItemListEx[i].Index == Index)
		{
			Count += InItemListEx[i].Count;
		}
	}

	return Count != 0;
}

bool GfGameUtil::IsAdvancedGameOption()
{
	const GfGameData* GameData;

	if (tl::TitleMain::GetPtr() and (GfManager::IsExecModeTitle() or GfManager::IsExecModeTheater()))
	{
		GameData = &tl::TitleMain::Get().GetSaveBuffer()->Game;
	}
	else
	{
		GameData = &GfDataManager::GetGameData();
	}

	return CheckPrecious(GfPreciousItemId_AdvancedGameOption, GameData->ItemBox.Precious, GameData->ItemBoxEx.Precious);
}

bool GfGameUtil::IsAdvancedDifficulty()
{
	const GfGameData* GameData;

	if (tl::TitleMain::GetPtr() and (GfManager::IsExecModeTitle() or GfManager::IsExecModeTheater()))
	{
		GameData = &tl::TitleMain::Get().GetSaveBuffer()->Game;
	}
	else
	{
		GameData = &GfDataManager::GetGameData();
	}

	return CheckPrecious(GfPreciousItemId_AdvancedDifficulty, GameData->ItemBox.Precious, GameData->ItemBoxEx.Precious);
}

void GfGameUtil::ClearAdvancedGameOption(GfOptionsData& InOptionsData)
{
	InOptionsData.AutoBattle = 0;
	InOptionsData.AutoButtonChallenges = 0;
	InOptionsData.EnemyAggression = 0;
}

void GfGameUtil::ClearAdvancedDifficulty(GfOptionsData& InOptionsData)
{
	if (InOptionsData.Difficulty >= GfGameDifficulty_Hard)
	{
		InOptionsData.Difficulty = GfGameDifficulty_Normal;
	}
}

void GfGameUtil::ClearBattleChallengeOption(GfOptionsData& InOptionsData)
{
	InOptionsData.SpecialBgm = 0;
}

bool GfGameUtil::IsCondDriverModel(uint32 InDriverId)
{
	return GfGameCondition::IsCondition(CHR_Dr_Condition(InDriverId));
}

bool GfGameUtil::IsCondBladeModel(uint32 InBladeId)
{
	if (GfGameManager::IsChangeNormalHomuraForce(InBladeId))
	{
		return false;
	}

	GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(GfGameParty::GetPartyIndex(GfObjType_Blade, InBladeId)));

	if (DriverObjAcc and DriverObjAcc.IsBattle())
	{
		return false;
	}

	if (GfGameManager::IsBattle())
	{
		return false;
	}

	uint32 ConditionId = GfDataBlade::GetConditionId(InBladeId);

	return ConditionId and GfGameCondition::IsCondition(GfDataBlade::GetConditionId(InBladeId));
}

const char* GfGameUtil::GetDriverModel(uint32 InDriverId, bool bInEvent, bool bInEventCutscene)
{
	const char* ModelName = GetDriverAccessoryModel(InDriverId, bInEvent, bInEventCutscene);

	if (not ModelName)
	{
		ModelName = CHR_Dr_Model(InDriverId);

		if (not mm::String::IsNullOrEmpty(CHR_Dr_Model2(InDriverId)))
		{
			if (IsCondDriverModel(InDriverId))
			{
				ModelName = CHR_Dr_Model2(InDriverId);
			}
		}
	}

	return ModelName;
}

const char* GfGameUtil::GetDriverAccessoryModel(uint32 InDriverId, bool bInEvent, bool bInEventCutscene)
{
	bool bInvalidMelefRetarget = bInEventCutscene;

	if (InDriverId == GfDriverId_Melef and bInEvent)
	{
		bInvalidMelefRetarget |= GfDataEvent::IsInvalidMelefRetarget(GfGameEvent::GetStartEventId());
	}

	const char* ModelName = nullptr;

	for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
	{
		if (uint32 AccessoryItemId = GfDataDriver::GetAccessoryItemId(InDriverId, i))
		{
			const char* EquipModelName = ITM_PcEquip_Model(AccessoryItemId);

			if (not mm::String::IsNullOrEmpty(EquipModelName) and ITM_PcEquip_Driver(AccessoryItemId) == InDriverId)
			{
				ModelName = EquipModelName;

				break;
			}
		}
	}

	if (not ModelName)
	{
		return nullptr;
	}

	if (InDriverId == GfDriverId_Melef and bInvalidMelefRetarget and mm::String::Equals(ModelName, "pc/pc110601"))
	{
		return "pc/pc110602";
	}

	return ModelName;
}

const char* GfGameUtil::GetDriverSalvageModel(uint32 InDriverId)
{
	if (InDriverId != GfDriverId_Rex)
	{
		return "";
	}

	if (IsCondDriverModel(InDriverId))
	{
		return "pc/pc000104";
	}
	else
	{
		return "pc/pc000102";
	}
}

const char* GfGameUtil::GetBladeModel(uint32 InBladeId, bool bInForceMain)
{
	const GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);

	if (not bInForceMain and not BladeData.Model2Resource.IsEmpty())
	{
		if (IsCondBladeModel(InBladeId))
		{
			return BladeData.Model2Resource;
		}
	}

	if (const char* BladeAccessoryModel = GfGameUtil::GetBladeAccessoryModel(InBladeId))
	{
		return BladeAccessoryModel;
	}

	return BladeData.ModelResource;
}

const char* GfGameUtil::GetBladeMotion(uint32 InBladeId, bool bInForceMain)
{
	const GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);

	if (not bInForceMain and not BladeData.Motion2Resource.IsEmpty())
	{
		if (IsCondBladeModel(InBladeId))
		{
			return BladeData.Motion2Resource;
		}
	}

	return BladeData.MotionResource;
}

const char* GfGameUtil::GetBladeAccessoryModel(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		const GfHanaEquipData& EquipData = GfDataHana::GetHanaEquipData(InBladeId);

		for (uint16 ItemId : EquipData.SkillItemIds)
		{
			if (ItemId)
			{
				if (const char* Model = mm::String::NullIfEmpty(ITM_HanaAssist_Model(ItemId)))
				{
					if (InBladeId == ITM_HanaAssist_Blade(ItemId))
					{
						return Model;
					}
				}
			}
		}

		for (uint16 ItemId : EquipData.SkillExItemIds)
		{
			if (ItemId)
			{
				if (const char* Model = mm::String::NullIfEmpty(ITM_HanaAssist_Model(ItemId)))
				{
					if (InBladeId == ITM_HanaAssist_Blade(ItemId))
					{
						return Model;
					}
				}
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < GF_BLADE_ORB_MAX; ++i)
		{
			if (uint32 ItemId = GfDataBlade::GetOrbItemId(InBladeId, i))
			{
				if (const char* Model = mm::String::NullIfEmpty(ITM_OrbEquip_Model(ItemId)))
				{
					if (InBladeId == ITM_OrbEquip_Blade(ItemId))
					{
						return Model;
					}
				}
			}
		}
	}

	return nullptr;
}

static void AddDlcItems(const uint32* InItemIds, uint32 InCount)
{
	for (uint32 i = 0; i < InCount; ++i)
	{
		uint32 ItemId = InItemIds[i];

		if (GfItemUtil::GetBoxItemCount(ItemId) == 0)
		{
			GfItemUtil::AddItemBoxSilent(ItemId, 1);
		}
	}
}

static void AddDlcItems()
{
	static const uint32 CommonItemIds[] =
	{
		GfPreciousItemId_AdvancedGameOption,
		GfPreciousItemId_AdvancedDifficulty,
	};

	static const uint32 QuestItemIds[] =
	{
		GfPreciousItemId_DlcQuest1,
		GfPreciousItemId_DlcQuest2,
		GfPreciousItemId_DlcQuest3,
		GfPreciousItemId_DlcQuest4,
		GfPreciousItemId_DlcQuest5,
		GfPreciousItemId_DlcQuest6,
		GfPreciousItemId_DlcQuest7,
		GfPreciousItemId_DlcQuest8,
		GfPreciousItemId_DlcQuest9,
		GfPreciousItemId_DlcQuest10,
		GfPreciousItemId_DlcQuest11,
		GfPreciousItemId_DlcQuest12,
		GfPreciousItemId_DlcQuest14,
		GfPreciousItemId_DlcQuest15,
		GfPreciousItemId_DlcQuest16,
		GfPreciousItemId_DlcQuest17,
		GfPreciousItemId_DlcQuest18,
		GfPreciousItemId_DlcQuest19,
		GfPreciousItemId_DlcQuest20,
	};

	static const uint32 RareBladeItemIds[] =
	{
		GfPreciousItemId_KamuyaEnable,
		GfPreciousItemId_HibanaEnable,
		GfPreciousItemId_HanaBusterQuest,
	};

	static const uint32 ChallengeModeItemIds[] =
	{
		GfPreciousItemId_BattleChallengeEnable,
		GfPreciousItemId_BattleChallengeEnable2,
		GfPreciousExItemId_BattleChallengeTreasureUp,
		GfPreciousExItemId_BattleChallengeTreasureUp2,
	};

	AddDlcItems(CommonItemIds, mm::CountOf(CommonItemIds));

	if (GfDataAoc::IsInstalled(GfDataAocType_QuestsPack))
	{
		AddDlcItems(QuestItemIds, mm::CountOf(QuestItemIds));
	}

	if (GfDataAoc::IsInstalled(GfDataAocType_RareBladePack))
	{
		AddDlcItems(RareBladeItemIds, mm::CountOf(RareBladeItemIds));
	}

	if (GfDataAoc::IsInstalled(GfDataAocType_ChallengeModePack))
	{
		AddDlcItems(ChallengeModeItemIds, mm::CountOf(ChallengeModeItemIds));
	}
}

void GfGameUtil::SetupNewGame(const GfGameData& InGameData)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < mm::CountOf(GameData.Events); ++i)
	{
		GameData.Events[i] = InGameData.Events[i];
	}

	GameData.EventCount = InGameData.EventCount;

	for (uint32 i = 0; i < GameData.EventCount; ++i)
	{
		if (GameData.Events[i].EventId == 10200)
		{
			GameData.Events[i] = GameData.Events[GameData.EventCount - 1];
			GameData.EventCount--;

			break;
		}
	}

	for (uint32 i = 0; i < GameData.EventCount; ++i)
	{
		if (GameData.Events[i].EventId == 10201)
		{
			GameData.Events[i] = GameData.Events[GameData.EventCount - 1];
			GameData.EventCount--;

			break;
		}
	}

	for (uint32 i = 0; i < 100; ++i)
	{
		GfDataFlags::Set(GameData.Flags, GfFlag1_BladeCreateEventWatched_Start, i, GfDataFlags::Get(InGameData.Flags, GfFlag1_BladeCreateEventWatched_Start, i));
	}

	for (uint32 i = 0; i < 200; ++i)
	{
		GfDataFlags::Set(GameData.Flags, GfFlag1_BladeQuestEventWatched_Start, i, GfDataFlags::Get(InGameData.Flags, GfFlag1_BladeQuestEventWatched_Start, i));
	}

	GameData.CameraSide = InGameData.CameraSide;
	GameData.CameraYaw = InGameData.CameraYaw;
	GameData.CameraPitch = InGameData.CameraPitch;
	GameData.bCameraManual = InGameData.bCameraManual;
	GameData.CameraHeight = InGameData.CameraHeight;
	GameData.CameraDistance = InGameData.CameraDistance;
	GameData.GameClearCount = InGameData.GameClearCount;

	GfDataFlags::Set(GameData.Flags, GfFlag1_ClearGameAny, GameData.GameClearCount != 0);

	AddDlcItems();
}

void GfGameUtil::SetupGame()
{
	if (GfDataBladeCreate::GetAppearType() == 0)
	{
		GfDataBladeCreate::SetAppearType(mm::ThreadRand::Int(1, 5));
		GfDataBladeCreate::ResetAssureCount();
	}

	AddDlcItems();

	if (GfMomoManager::IsEnable())
	{
		static constexpr uint32 MomoBladeIds[] =
		{
			GfBladeId_Momo,
			GfBladeId_MomoImaginary,
		};

		for (uint32 BladeId : MomoBladeIds)
		{
			if (not GfDataBlade::IsReleaseLock(BladeId))
			{
				GfDataBlade::SetupBladeData(GfDataBlade::GetBladeData(BladeId), BladeId, false);
			}
		}
	}
}

void GfGameUtil::SetChangeClothes(GfGameData& InDestGameData, const GfGameData& InSrcGameData)
{
	mm::Mem::Copy(InDestGameData.Drivers, InSrcGameData.Drivers);
	mm::Mem::Copy(InDestGameData.Blades, InSrcGameData.Blades);

	for (GfDriverData& DriverData : InDestGameData.Drivers)
	{
		DriverData.State = GfDriverState_Inactive;
		DriverData.ActiveBladeSlot = -1;

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
		{
			DriverData.BladeIds[i] = 0;
		}

		for (uint32 i = 0; i < GF_DRIVER_POUCH_MAX; ++i)
		{
			DriverData.Pouch[i] = GfDriverPouchData();
		}
	}

	for (GfBladeData& BladeData : InDestGameData.Blades)
	{
		BladeData.State = GfBladeState_Inactive;

		for (uint32 i = 0; i < GF_BLADE_ARTS_MAX; ++i)
		{
			BladeData.ArtsAchievements[i] = GfBladeAchievementData();
		}

		for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
		{
			BladeData.SkillAchievements[i] = GfBladeAchievementData();
		}

		for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
		{
			BladeData.FieldSkillAchievements[i] = GfBladeAchievementData();
		}

		BladeData.KeyAchievement = GfBladeAchievementData();
		BladeData.KeyAchievementReleaseLevel = 1;

		if (GfDataBlade::IsRegularBlade(BladeData.Id))
		{
			BladeData.WeaponItemId = GfDataBlade::GetDefaultWeaponId(BladeData.Id);
		}
	}
}

void GfGameUtil::SetActiveBladeSlot(GfObjHandle InDriverObjHandle, uint32 InBladeSlot)
{
	GfDataObjAcc DriverDataAcc(InDriverObjHandle);
	GfAttribute PrevAttribute = DriverDataAcc.GetAttribute();

	DriverDataAcc.SetActiveBladeSlot(InBladeSlot);

	if (GfObj* DriverObj = GfObjUtil::GetObj(InDriverObjHandle))
	{
		GfMsgObjNotifyChangeAttribute NotifyChangeAttributeMsg;

		NotifyChangeAttributeMsg.PrevAttribute = PrevAttribute;
		NotifyChangeAttributeMsg.Attribute = DriverDataAcc.GetAttribute();

		DriverObj->ReceiveMessage(NotifyChangeAttributeMsg);
	}
}

void GfGameUtil::ChangeHikariCurrent(bool bInEnable)
{
	GfDataBlade::SetHikariCurrent(bInEnable);
	GfEventManager::CallHikariCurrent(bInEnable);
}

bool GfGameUtil::ExecPartyBladeFollow(bool bInRexOnly, bool bInExcludeTora)
{
	GfDriverIdList DriverIds;

	DriverIds.Add(GfDriverId_Rex);

	if (not bInRexOnly)
	{
		DriverIds.Add(GfDriverId_Nia);
		DriverIds.Add(GfDriverId_Sieg);

		if (not bInExcludeTora)
		{
			DriverIds.Add(GfDriverId_Tora);
		}

		DriverIds.Add(GfDriverId_Vandamme);
		DriverIds.Add(GfDriverId_Melef);
	}

	bool bEquipped = false;

	for (uint32 DriverId : DriverIds)
	{
		if (GfDataDriver::IsActivateUnuse(DriverId) and not bInRexOnly)
		{
			continue;
		}

		bool bDummyBlade = DriverId == GfDriverId_Rex
			and GfDataUtil::GetScenario() >= GF_SCENARIO(1, 31)
			and GfDataBlade::IsDummyBlade(GfDataDriver::GetBladeId(DriverId, NO_INDEX));

		if (bDummyBlade or GfDataDriver::GetActiveBladeSlot(DriverId) == NO_INDEX)
		{
			if (GfDataDriver::GetDummyBladeSlot(DriverId) != NO_INDEX)
			{
				GfDataDriver::UnsetBlade(GfDataDriver::GetDummyBladeId(DriverId));
			}

			if (EquipDriverBladeForce(DriverId))
			{
				bEquipped = true;
			}
		}

		if (not GfDataDriver::GetBladeId(DriverId, NO_INDEX))
		{
			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				if (GfDataDriver::GetBladeId(DriverId, i))
				{
					GfDataDriver::SetActiveBladeSlot(DriverId, i, true);

					break;
				}
			}
		}
	}

	return bEquipped;
}

bool GfGameUtil::ExecEquipMercenariesBlade(uint32 InDriverId, uint32 InBladeId, bool bInForce)
{
	if (not GfDataBlade::IsActivateMercenaryTeam(InBladeId))
	{
		return false;
	}

	if (bInForce or GfDataDriver::GetActiveBladeSlot(InDriverId) == NO_INDEX or GfDataBlade::IsDummyBlade(GfDataDriver::GetBladeId(InDriverId, NO_INDEX)))
	{
		uint32 TeamId = GfDataMercenaries::GetTeamIdByBlade(InBladeId);

		GfGameMercenaries::CancelMission(GfDataMercenaries::GetMissionIdByBlade(InBladeId));
		GfGameMercenaries::ClearTeamMember(TeamId);

		if (GfDataBlade::IsActivateReserve(InBladeId))
		{
			GfDataBlade::SetActivateDriver(InBladeId, NO_INDEX, InDriverId, 0);
		}
	}

	return true;
}

bool GfGameUtil::EquipDriverBladeForce(uint32 InDriverId)
{
	if (GfDataDriver::EquipDriverBladeFromReserveBlade(InDriverId))
	{
		return false;
	}

	switch (InDriverId)
	{
		case GfDriverId_Rex:
			return ExecEquipMercenariesBlade(GfDriverId_Rex, GfDataBlade::GetRexDefaultCommonBladeId(), false);
		case GfDriverId_Nia:
			return ExecEquipMercenariesBlade(GfDriverId_Nia, GfBladeId_Byakko, false);
		case GfDriverId_Sieg:
			return ExecEquipMercenariesBlade(GfDriverId_Sieg, GfBladeId_Saika, false);
		case GfDriverId_Melef:
			return ExecEquipMercenariesBlade(GfDriverId_Melef, GfBladeId_Kagutsuchi, false);
	}

	return false;
}

bool GfGameUtil::ExecBladeActivateReserve(uint32 InBladeId)
{
	if (GfDataBlade::IsActivateReserve(InBladeId))
	{
		if (GfDataBlade::GetDriverId(InBladeId))
		{
			GfDataDriver::UnsetBlade(InBladeId);
		}

		return true;
	}
	else
	{
		GfActivateType PrevActivateType = GfDataBlade::GetActivateType(InBladeId);

		if (GfDataBlade::SetActivateReserve(InBladeId))
		{
			GfEventManager::CallBladeActivate(InBladeId, PrevActivateType, GfActivateType_Reserve);

			return true;
		}
	}

	return false;
}

void GfGameUtil::ExecBladeActivateUnuse(uint32 InBladeId, bool bInRelease)
{
	if (GfDataBlade::IsCommonBlade(InBladeId))
	{
		GfGameBladeKizunaRing::RemoveAchievement(InBladeId);
	}

	if (bInRelease)
	{
		uint32 OrbSlotCount = GfDataBlade::GetOrbSlotCount(InBladeId);

		for (uint32 i = 0; i < OrbSlotCount; ++i)
		{
			GfEquipUtil::EquipOrb(InBladeId, i, 0);
		}
	}

	GfActivateType ActiveteType = GfDataBlade::GetActivateType(InBladeId);

	if (GfDataBlade::SetActivateUnuse(InBladeId))
	{
		if (bInRelease and GfDataBlade::IsRareBlade(InBladeId))
		{
			GfDataBlade::ResetAttachedParty(InBladeId);
		}

		GfEventManager::CallBladeActivate(InBladeId, ActiveteType, GfActivateType_Unuse);
	}
}

bool GfGameUtil::ExecBladeActivateMercenaryTeam(uint32 InBladeId)
{
	if (GfDataBlade::IsActivateMercenaryTeam(InBladeId))
	{
		return false;
	}

	GfActivateType PrevActivateType = GfDataBlade::GetActivateType(InBladeId);

	GfDataBlade::SetActivateMercenaryTeam(InBladeId);

	GfEventManager::CallBladeActivate(InBladeId, PrevActivateType, GfActivateType_Mercenary);

	return true;
}

void GfGameUtil::ExecDriverEquipDefaultAccessory(uint32 InDriverId)
{
	if (not InDriverId)
	{
		return;
	}

	if (not GfDataDriver::IsEquipDefaultAccessory(InDriverId))
	{
		GfDataDriver::SetEquipDefaultAccessory(InDriverId, true);

		if (uint32 AccessoryItemId = CHR_Dr_DefAcce(InDriverId))
		{
			if (GfItemUtil::IsEnableAddItemBox(AccessoryItemId, 1))
			{
				GfItemUtil::AddItemBoxSilent(AccessoryItemId, 1);
			}

			GfEquipUtil::EquipAccessory(InDriverId, 0, AccessoryItemId);
		}
	}
}

void GfGameUtil::ExecDriverDead(uint32 InDriverId)
{
	for (uint32 i = 0; i < GF_DRIVER_ACCESSORY_MAX; ++i)
	{
		GfEquipUtil::EquipAccessory(InDriverId, i, 0);
	}

	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InDriverId);

	for (int32 i = BladeSlotCount - 1; i >= 0; --i)
	{
		if (uint32 BladeId = GfDataDriver::GetBladeId(InDriverId, i))
		{
			GfDataDriver::UnsetBlade(BladeId);
		}
	}
}

mm::Str32 GfGameUtil::MakeStateIdle(GfObjHandle InObjHandle, bool bInBattle)
{
	if (bInBattle)
	{
		GfDataObjAcc DataAcc(InObjHandle);

		if (mm::OneOf(DataAcc.GetType(), GfObjType_Blade, GfObjType_Enemy))
		{
			return "S_btidle";
		}
		else
		{
			uint32 BladeId = DataAcc.GetBladeId();

			if (not BladeId)
			{
				return "";
			}

			return MakeStateIdleByBlade(BladeId, bInBattle);
		}
	}
	else
	{
		return "S_idle";
	}
}

mm::Str32 GfGameUtil::MakeStateIdleByBlade(uint32 InBladeId, bool bInBattle)
{
	if (bInBattle)
	{
		uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InBladeId);

		if (GfGameManager::IsEvent(false) and mm::OneOf(WeaponTypeId, GfWeaponTypeId_Nodachi, GfWeaponTypeId_Tonfa))
		{
			return "S_btidle";
		}
		else
		{
			mm::Str32 State = "S_";

			State.AppendFormat("%02d_", WeaponTypeId);
			State.Append("btidle");

			return State;
		}
	}
	else
	{
		return "S_idle";
	}
}

mm::Str32 GfGameUtil::MakeStateBattle(GfObjHandle InObjHandle, bool bInStart)
{
	mm::Str32 State = "S_";

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Driver)
	{
		switch (ObjAcc.GetId())
		{
			case GfDriverId_Shin:
			case GfDriverId_Metsu:
			case GfDriverId_Shin_Pc:
			{
				State.AppendFormat("%02d_", GfDataObjAcc(InObjHandle).GetWeaponTypeId());

				break;
			}
		}
	}

	if (bInStart)
	{
		State.Append("btstart");
	}
	else
	{
		State.Append("btend");
	}

	return State;
}

mm::Str32 GfGameUtil::MakeStateBattleByBlade(uint32 InBladeId, bool bInStart)
{
	GfDataObjAcc DataAcc(GfObjType_Blade, InBladeId);

	mm::Str32 State = "S_";

	State.AppendFormat("%02d_", DataAcc.GetWeaponTypeId());

	if (bInStart)
	{
		State.Append("btstart");
	}
	else
	{
		State.Append("btend");
	}

	return State;
}

mm::Str32 GfGameUtil::MakeCommandBattle(bool bInStart)
{
	mm::Str32 Command = "C_";

	if (bInStart)
	{
		Command.Append("btstart");
	}
	else
	{
		Command.Append("btend");
	}

	return Command;
}

mm::Str32 GfGameUtil::MakeWeaponStateIdle(GfObjHandle InObjHandle, bool bInBattle)
{
	mm::Str32 State = "S_";

	State.Append(mm::Path::FindFileName(GfObjUtil::GetMotionResourceName(InObjHandle)));
	State.Append('_');

	if (bInBattle)
	{
		State.Append("btidle");
	}
	else
	{
		State.Append("idle");
	}

	return State;
}

mm::Str32 GfGameUtil::MakeWeaponStateIdle(uint32 InDriverId, bool bInBattle)
{
	mm::Str32 State = "S_";

	State.Append(mm::Path::FindFileName(GfDataDriver::GetMotionResourceName(InDriverId)));
	State.Append('_');

	if (bInBattle)
	{
		State.Append("btidle");
	}
	else
	{
		State.Append("idle");
	}

	return State;
}

mm::Str32 GfGameUtil::MakeWeaponCommandBattle(GfObjHandle InObjHandle, bool bInStart, bool bInMotion)
{
	mm::Str32 Command = "C_";

	if (bInMotion)
	{
		Command.Append(mm::Path::FindFileName(GfObjUtil::GetMotionResourceName(InObjHandle)));
	}
	else
	{
		Command.Append(mm::Path::FindFileName(GfObjUtil::GetModelResourceName(InObjHandle)));
	}

	Command.Append('_');

	if (bInStart)
	{
		Command.Append("btstart");
	}
	else
	{
		Command.Append("btend");
	}

	return Command;
}

mm::Str32 GfGameUtil::MakeWeaponCommandBattle(uint32 InDriverId, bool bInStart, bool bInMotion)
{
	mm::Str32 Command = "C_";

	if (bInMotion)
	{
		Command.Append(mm::Path::FindFileName(GfDataDriver::GetMotionResourceName(InDriverId)));
	}
	else
	{
		Command.Append(mm::Path::FindFileName(GfDataDriver::GetModelResourceName(InDriverId)));
	}

	Command.Append('_');

	if (bInStart)
	{
		Command.Append("btstart");
	}
	else
	{
		Command.Append("btend");
	}

	return Command;
}

bool GfGameUtil::ExecTurnCmd(GfObjHandle InObjHandle, float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration)
{
	GfObj* Obj = GfObjAcc(InObjHandle).GetObj();

	if (not Obj)
	{
		return false;
	}

	if (GfComBehaviorEvent* BehaviorEventComponent = Obj->GetBehaviorEventComponent())
	{
		BehaviorEventComponent->ExecTurnCmd(InYaw, InSpeed, InNoAnimThreshold, InNoAnimDuration);

		return true;
	}
	else if (GfComBehaviorEnemy* BehaviorEnemyComponent = Obj->GetBehaviorEnemyComponent())
	{
		BehaviorEnemyComponent->ExecTurnCmd(InYaw, InSpeed, InNoAnimThreshold, InNoAnimDuration);

		return true;
	}
	else if (GfComBehaviorNpc* BehaviorNpcComponent = Obj->GetBehaviorNpcComponent())
	{
		BehaviorNpcComponent->ExecTurnCmd(InYaw, InSpeed, InNoAnimThreshold, InNoAnimDuration);

		return true;
	}

	return false;
}

void GfGameUtil::DisposeTurnCmd(GfObjHandle InObjHandle)
{
	GfObj* Obj = GfObjAcc(InObjHandle).GetObj();

	if (not Obj)
	{
		return;
	}

	if (GfComBehaviorEvent* BehaviorEventComponent = Obj->GetBehaviorEventComponent())
	{
		BehaviorEventComponent->DisposeTurnCmd();
	}
	else if (GfComBehaviorEnemy* BehaviorEnemyComponent = Obj->GetBehaviorEnemyComponent())
	{
		BehaviorEnemyComponent->DisposeTurnCmd();
	}
	else if (GfComBehaviorNpc* BehaviorNpcComponent = Obj->GetBehaviorNpcComponent())
	{
		BehaviorNpcComponent->DisposeTurnCmd();
	}
}

bool GfGameUtil::IsTurnEnd(GfObjHandle InObjHandle)
{
	GfObj* Obj = GfObjAcc(InObjHandle).GetObj();

	if (not Obj)
	{
		return false;
	}

	if (GfComBehaviorEvent* BehaviorEventComponent = Obj->GetBehaviorEventComponent())
	{
		return BehaviorEventComponent->IsTurnEnd();
	}
	else if (GfComBehaviorEnemy* BehaviorEnemyComponent = Obj->GetBehaviorEnemyComponent())
	{
		return BehaviorEnemyComponent->IsTurnEnd();
	}
	else if (GfComBehaviorNpc* BehaviorNpcComponent = Obj->GetBehaviorNpcComponent())
	{
		return BehaviorNpcComponent->IsTurnEnd();
	}

	return false;
}

bool GfGameUtil::IsPlayVoice(GfObjHandle InObjHandle)
{
	return GfGameVoice::GetResult(InObjHandle) == GfGameVoiceResult_Play;
}

bool GfGameUtil::HasBelonging(GfObjHandle InObjHandle, uint8 InHand)
{
	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Belonging);

	if (not AppendHandles)
	{
		return false;
	}

	return AppendHandles->IsValid(InHand);
}

void GfGameUtil::ChangeAlphaBelonging(GfObjHandle InObjHandle, uint8 InHand, float InAlpha, float InDuration)
{
	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Belonging);

	if (not AppendHandles)
	{
		return;
	}

	if (GfObjHandle BelongingObjHandle = AppendHandles->GetObjHandle(InHand))
	{
		GfSmallComObjAlpha::Create(BelongingObjHandle, InDuration, InAlpha);
	}
}

void GfGameUtil::StartWire(GfObjHandle InDriverObjHandle, GfObjHandle InTargetObjHandle, float InShootDuration)
{
	if (GfAppendWire* AppendWire = GfGameScene::GetDriverAppendWire(InDriverObjHandle))
	{
		AppendWire->Start(InTargetObjHandle, InShootDuration, 0.0f, 0.0f);
	}
}

void GfGameUtil::StartWireWithPull(GfObjHandle InDriverObjHandle, GfObjHandle InTargetObjHandle, float InShootDuration, float InWaitDuration, float InPullDuration)
{
	if (GfAppendWire* AppendWire = GfGameScene::GetDriverAppendWire(InDriverObjHandle))
	{
		AppendWire->Start(InTargetObjHandle, InShootDuration, InWaitDuration, InPullDuration);
	}
}

void GfGameUtil::EndWire(GfObjHandle InDriverObjHandle, float InPullDuration)
{
	if (GfAppendWire* AppendWire = GfGameScene::GetDriverAppendWire(InDriverObjHandle))
	{
		AppendWire->End(InPullDuration);
	}
}

bool GfGameUtil::IsDummyBlade(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() != GfObjType_Blade)
	{
		return false;
	}

	return GfDataBlade::IsDummyBlade(DataAcc.GetId());
}

bool GfGameUtil::IsEnableBladeDlc(uint32 InBladeId)
{
	switch (InBladeId)
	{
		case GfBladeId_Hanabuster:
		{
			return GfDataAoc::IsInstalled(GfDataAocType_RareBladePack);
		}
		case GfBladeId_Shulk:
		case GfBladeId_Fiorung:
		{
			return GfGameManager::IsBattleChallengeInstalled();
		}
		case GfBladeId_Kamuya:
		{
			return GfItemUtil::GetBoxItemCount(GfPreciousItemId_KamuyaEnable) > 0;
		}
		case GfBladeId_Hibana:
		{
			return GfItemUtil::GetBoxItemCount(GfPreciousItemId_HibanaEnable) > 0;
		}
		case GfBladeId_Elma:
		{
			if (not GfDataAoc::IsInstalled(GfDataAocType_RareBladePack) or not GfGameManager::IsBattleChallengeInstalled())
			{
				return false;
			}

			if (GfItemUtil::GetBoxItemCount(GfPreciousItemId_BattleChallengeEnable2) == 0)
			{
				return false;
			}

			for (const GfArenaChallengeRecordData& RecordData : GfArenaUtil::GetArenaChallengeData(GfArenaChallengeId_ElmaEnable).Records)
			{
				if (RecordData.ClearTime != 0)
				{
					return true;
				}
			}

			return false;
		}
	}

	return true;
}

bool GfGameUtil::IsEnableIraBlade()
{
	return GfDataUtil::GetScenario() >= GF_SCENARIO(9, 18);
}

bool GfGameUtil::IsDriverEquipBlade(uint32 InDriverId, uint32 InBladeId)
{
	if (not InDriverId)
	{
		return false;
	}

	if (GfDataBlade::IsActivateUnuse(InBladeId))
	{
		return false;
	}

	if (uint32 SetDriverId = GfDataBlade::GetDriverId(InBladeId))
	{
		if (GfDataDriver::IsActivateUnuse(SetDriverId))
		{
			return false;
		}
	}

	uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(InBladeId);

	if (not CreatorDriverId)
	{
		return InDriverId == GfDriverId_Rex;
	}

	if (CreatorDriverId == InDriverId)
	{
		return true;
	}

	if (GfDataHana::IsValid(InBladeId))
	{
		return InDriverId == GfDriverId_Tora;
	}

	if (mm::OneOf(InDriverId, GfDriverId_Rex, GfDriverId_Rex_Helmet))
	{
		if (IsTrueRex())
		{
			return true;
		}
	}

	return false;
}

GfObjHandle GfGameUtil::GetWeaponOwner(GfObjHandle InObjHandle)
{
	GfObjHandle OwnerObjHandle = GfObjUtil::GetOwner(InObjHandle);

	if (GfAppendInfo* AppendInfo = GfObjUtil::GetAppendInfo(InObjHandle, GfObjMountSlot_Weapon))
	{
		if (GfObjSetupWeapon* ObjSetup = GfObjUtil::GetSetupWeapon(InObjHandle))
		{
			if (AppendInfo->GetAppendCount(true) and not ObjSetup->Params.Append.IsAlternate())
			{
				return GfMountManager::GetObjHandle(OwnerObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);
			}
		}
	}

	return OwnerObjHandle;
}

uint32 GfGameUtil::GetWeaponDamage(GfObjHandle InObjHandle)
{
	if (GfGameArena::IsBattleNow())
	{
		return GfGameArena::GetWeaponDamage(InObjHandle);
	}

	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.GetWeaponDamage();
}

GfObjHandle GfGameUtil::GetDriverWeaponRight(GfObjHandle InObjHandle)
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon))
	{
		if (GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(GF_HAND_RIGHT))
		{
			return WeaponObjHandle;
		}
	}

	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_TrinityWeapon))
	{
		if (GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(GF_HAND_RIGHT))
		{
			return WeaponObjHandle;
		}
	}

	return GfObjHandle();
}

GfObjHandle GfGameUtil::GetDriverWeaponLeft(GfObjHandle InObjHandle)
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon))
	{
		if (GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(GF_HAND_LEFT))
		{
			return WeaponObjHandle;
		}
	}

	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_TrinityWeapon))
	{
		if (GfObjHandle WeaponObjHandle = AppendHandles->GetObjHandle(GF_HAND_RIGHT))
		{
			return WeaponObjHandle;
		}
	}

	return GfObjHandle();
}

uint32 GfGameUtil::GetAttribute(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	return DataAcc.GetAttribute();
}

const char* GfGameUtil::GetFieldBgmPathByMapId(uint32 InMapId)
{
	if (not InMapId)
	{
		return nullptr;
	}

	uint32 BgmConditionId = FLD_maplist_bgm_cndID(InMapId);

	if (not BgmConditionId)
	{
		return nullptr;
	}

	for (uint32 i = 0; i < GF_BGM_TRACK_BRANCH_MAX; ++i)
	{
		if (uint32 ConditionId = RSC_BgmCondition_Condition(BgmConditionId, i))
		{
			if (GfGameCondition::IsCondition(ConditionId))
			{
				if (uint32 BgmId = RSC_BgmCondition_BgmID(BgmConditionId, i))
				{
					return RSC_BgmList_filename(BgmId);
				}
			}
		}
	}

	return nullptr;
}

bool GfGameUtil::IsNeedRetargetDriver(uint32 InDriverId, bool bInEvent, bool bInEventCutscene)
{
	if (InDriverId == GfDriverId_Melef)
	{
		return IsNeedRetargetDriverResource(GetDriverModel(InDriverId, bInEvent, bInEventCutscene));
	}

	return false;
}

bool GfGameUtil::IsNeedRetargetDriverResource(const char* InModelResourceName)
{
	return InModelResourceName and mm::String::Contains(InModelResourceName, "pc110601");
}

uint32 GfGameUtil::GetNeedRetargetDriverId(const char* InModelResourceName)
{
	if (IsNeedRetargetDriverResource(InModelResourceName))
	{
		return GfDriverId_Melef;
	}
	else
	{
		return 0;
	}
}

bool GfGameUtil::IsTrueRex()
{
	return IsCondDriverModel(GfDriverId_Rex);
}

bool GfGameUtil::IsDispRexCrystal()
{
	uint16 Scenario = GfDataUtil::GetScenario();

	return Scenario and not mm::Math::IsWithin(Scenario, GF_SCENARIO(1, 1), GF_SCENARIO(1, 30));
}

void GfGameUtil::DispRexCrystal(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjAcc ObjAcc(InObjHandle);
	uint32 PartIndex = ObjAcc.GetPartIndex("cc_rex");

	if (PartIndex != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex, bInEnable ? 1.0f : 0.0f);
	}
}

bool GfGameUtil::IsDispHomuraCrystal()
{
	return not mm::Math::IsWithin(GfDataUtil::GetScenario(), GF_SCENARIO(1, 1), GF_SCENARIO(1, 30));
}

void GfGameUtil::DispHomuraCrystal(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjAcc ObjAcc(InObjHandle);
	uint32 PartIndex1 = ObjAcc.GetPartIndex("cc_homu");

	if (PartIndex1 != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex1, bInEnable ? 1.0f : 0.0f);
	}

	uint32 PartIndex2 = ObjAcc.GetPartIndex("cc_zohar");

	if (PartIndex2 != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex2, bInEnable ? 0.0f : 1.0f);
	}
}

bool GfGameUtil::IsDispMetsuCrystal()
{
	return not GfGameCondition::IsCondition(2695);
}

void GfGameUtil::DispMetsuCrystal(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjAcc ObjAcc(InObjHandle);
	uint32 PartIndex = ObjAcc.GetPartIndex("Front_Armor");

	if (PartIndex != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex, bInEnable ? 1.0f : 0.0f);
	}
}

bool GfGameUtil::IsDispShinMask()
{
	return GfDataUtil::GetScenario() < GF_SCENARIO(5, 48);
}

void GfGameUtil::DispShinMask(GfObjHandle InObjHandle, bool bInEnable)
{
	if (GfObjUseIsEvent(GfObjUtil::GetSetup(InObjHandle)->Use))
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);
	uint32 PartIndex1 = ObjAcc.GetPartIndex("MASK2");

	if (PartIndex1 != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex1, bInEnable ? 1.0f : 0.0f);
	}

	uint32 PartIndex2 = ObjAcc.GetPartIndex("MAE_MASK");

	if (PartIndex2 != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex2, bInEnable ? 1.0f : 0.0f);
	}

	uint32 PartIndex3 = ObjAcc.GetPartIndex("MAE_OPEN");

	if (PartIndex3 != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(PartIndex3, bInEnable ? 0.0f : 1.0f);
	}
}

bool GfGameUtil::IsVandammeDead()
{
	return GfDataUtil::GetScenario() > GF_SCENARIO(3, 47);
}

void GfGameUtil::SetSaikaLensOff()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Blade))
	{
		if (GfObjUtil::GetId(ObjHandle) == GfBladeId_Saika)
		{
			SetSaikaLensOff(ObjHandle);
		}
	}

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetEnemyBladeObjList())
	{
		if (GfDataEnemy::GetBladeId(GfObjUtil::GetId(ObjHandle)) == GfBladeId_Saika)
		{
			SetSaikaLensOff(ObjHandle);
		}
	}

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Npc))
	{
		if (GfObjUtil::GetId(ObjHandle) == GfBladeId_Saika)
		{
			SetSaikaLensOff(ObjHandle);
		}
	}
}

void GfGameUtil::SetHpZero(GfObjHandle InObjHandle)
{
	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj)
	{
		return;
	}

	GfDataObjAcc DataAcc(InObjHandle);
	uint32 Hp = DataAcc.GetHp();

	if (Hp != 0)
	{
		GfMsgObjDamage DamageMsg;

		DamageMsg.Type = GfDamageType_Battle;
		DamageMsg.bEnterBattle = true;

		Obj->ReceiveMessage(DamageMsg);

		DamageMsg.HpDamage = Hp - (GfQuestUtil::IsReduceHpObj(InObjHandle) ? 1 : 0);
		DamageMsg.DisplayDamage = DamageMsg.HpDamage;
		DamageMsg.bDispUI = true;

		Obj->ReceiveMessage(DamageMsg);
	}
}

void GfGameUtil::ClearEnemyRepopCounter(uint32 InEnemyId)
{
	if (gmk::Manager* GmkManager = gmk::Manager::GetPtr())
	{
		GmkManager->TraverseObj<gmk::ObjEnemy>([InEnemyId](gmk::ObjEnemy* IterEnemyObj)
		{
			if (IterEnemyObj->HasArrangeId(InEnemyId, true))
			{
				IterEnemyObj->ClearRepopCounter();
			}

			return false;
		});

		GmkManager->TraverseObj<gmk::ObjRoutedEnemy>([InEnemyId](gmk::ObjRoutedEnemy* IterRoutedEnemyObj)
		{
			if (IterRoutedEnemyObj->HasArrangeId(InEnemyId, true))
			{
				IterRoutedEnemyObj->ClearRepopCounter();
			}

			return false;
		});
	}
}

void GfGameUtil::IncreaseEnemyDefeatCount(uint32 InArrangeId)
{
	if (GfGameArena::IsActive())
	{
		return;
	}

	if (GfDataEnemy::IncreaseDefeatCount(InArrangeId) and GfDataEnemy::IsNamed(InArrangeId) and GfDataEnemy::GetDefeatCount(InArrangeId) == 1)
	{
		GfDataEnemy::IncreaseNamedDefeatCount();
	}
}

void GfGameUtil::SetSaikaLensOff(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetBladeId() != GfBladeId_Saika)
	{
		return;
	}

	float Alpha = (GfDataUtil::GetScenario() > GF_SCENARIO(7, 24)) ? 0.0f : 1.0f;
	uint32 LeftPartIndex = ObjAcc.GetPartIndex("mt_lens_L");

	if (LeftPartIndex != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(LeftPartIndex, Alpha);
	}

	uint32 RightPartIndex = ObjAcc.GetPartIndex("mt_lens_R");

	if (RightPartIndex != NO_INDEX)
	{
		ObjAcc.SetPartAlpha(RightPartIndex, Alpha);
	}
}

void GfGameUtil::SetKosMosArts3EnableBothWeapon(GfObjHandle InObjHandle, bool bInEnable)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Blade and ObjAcc.GetBladeId() == GfBladeId_KOS_MOS)
	{
		if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon))
		{
			bool bPrevAlternate = AppendHandles->IsAlternate();

			AppendHandles->SetAlternate(false);

			GfObjAcc WeaponObjAcc(AppendHandles->GetObjHandle(GF_HAND_LEFT));

			WeaponObjAcc.SetDisp(GfObjDispFlag_KosMosDualWeapon, bInEnable);

			if (GfObj* WeaponObj = WeaponObjAcc.GetObj())
			{
				WeaponObj->SetUpdateComponents(bInEnable);
			}

			AppendHandles->SetAlternate(bPrevAlternate);
		}
	}
}

bool GfGameUtil::IsKagutsuchiEffect(GfObjHandle InObjHandle)
{
	return GfObjUtil::GetType(InObjHandle) == GfObjType_Blade and GfObjUtil::GetId(InObjHandle) == GfBladeId_Kagutsuchi;
}

void GfGameUtil::FlushProperty(GfObjHandle InObjHandle)
{
	GfObjProperty* ObjProperty = GfObjUtil::GetProperty(InObjHandle);

	if (not ObjProperty)
	{
		return;
	}

	GfObjAcc ObjAcc(InObjHandle);

	const fw::Transform& ObjTransform = ObjAcc.GetWorldTransform();

	if (not mm::Vec3::IsNearlyEqual(ObjProperty->WorldTransform.Position, ObjTransform.Position))
	{
		ObjProperty->WorldTransform.Position = ObjTransform.Position;
	}

	if (not mm::Quat::IsNearlyEqual(ObjProperty->WorldTransform.Rotation, ObjTransform.Rotation))
	{
		ObjProperty->WorldTransform.Rotation = ObjTransform.Rotation;
	}

	GfDataObjAcc DataAcc(InObjHandle);

	if (ObjProperty->Character)
	{
		ObjProperty->Character->Level = DataAcc.GetLevel();
	}
}

void GfGameUtil::AddDamage(GfObjHandle InObjHandle, const GfMsgObjNotifyDamage& InNotifyDamageMsg)
{
	GfGameScene::AddDamage(InObjHandle, InNotifyDamageMsg);

	if (GfObjUtil::GetType(InObjHandle) == GfObjType_Enemy and GfQuestTarget::GetIconType(InObjHandle) == GfQuestIconType_None)
	{
		return;
	}

	mm::InlineVector<GfQuestHandle, 128> ReduceHpQuestHandles;

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		if (QuestHandle and GfQuestTaskUtil::IsReduceHpObj(QuestHandle, InObjHandle))
		{
			ReduceHpQuestHandles.Add(QuestHandle);
		}
	}

	for (GfQuestHandle QuestHandle : ReduceHpQuestHandles)
	{
		GfQuestManager::CheckTask(QuestHandle);
	}
}

bool GfGameUtil::IsEnableTarget(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfGameInsideBattleLock::IsActive() and not GfGameInsideBattleLock::IsInside(InObjHandle))
		{
			return false;
		}

		if (Obj->TestAttributeFlag(GfObjAttributeFlag_Target))
		{
			return GfGameVisible::IsVisible(InObjHandle) or GfGameTarget::IsLockTarget();
		}
	}

	return false;
}

bool GfGameUtil::IsDisableTarget(GfObjHandle InObjHandle)
{
	if (GfGameObjManager::IsDestroyGameObj(InObjHandle))
	{
		return true;
	}

	return not IsEnableTarget(InObjHandle);
}

bool GfGameUtil::IsEnableTargetBattle(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfGameInsideBattleLock::IsActive() and not GfGameInsideBattleLock::IsInside(InObjHandle))
		{
			return false;
		}

		if (Obj->TestAttributeFlag(GfObjAttributeFlag_Target))
		{
			return true;
		}
	}

	return false;
}

bool GfGameUtil::IsDisableTargetBattle(GfObjHandle InObjHandle)
{
	if (GfGameTarget::IsLockTarget())
	{
		return false;
	}

	if (GfGameObjManager::IsDestroyGameObj(InObjHandle))
	{
		return true;
	}

	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (Obj->TestAttributeFlag(GfObjAttributeFlag_Target))
		{
			return false;
		}
	}

	return true;
}

bool GfGameUtil::IsPointSavable(const mm::Vec3& InPosition)
{
	return not gmk::Manager::Get().TraverseObj(gmk::Type_FieldVolume, [&InPosition](gmk::Obj* IterObj)
	{
		if (IterObj->IsValid() and IterObj->IsInsideShape(InPosition, 0.0f))
		{
			return true;
		}

		return false;
	});
}

bool GfGameUtil::IsPartyMemberGetFieldDamage(uint32 InPartyIndex)
{
	if (GfObjHandle MoverObjHandle = GfGameParty::GetHandleMover(InPartyIndex))
	{
		if (GfObj* Obj = GfObjUtil::GetObj(MoverObjHandle))
		{
			if (GfComPropertyPc* PropertyComponent = Obj->GetPropertyPcComponent())
			{
				if (GfEnvProperty* EnvProperty = PropertyComponent->GetEnvProperty())
				{
					if (EnvProperty->Flags.Test(GfEnvPropertyFlag_Water))
					{
						if (EnvProperty->Water.DamageId != NO_INDEX)
						{
							return true;
						}
					}
				}
			}

			return GfFieldGimmick::IsObjInsideDmgPhantom(MoverObjHandle);
		}
	}

	return false;
}

bool GfGameUtil::IsLandmarkFound(uint32 InId)
{
	return GfDataFlags::Get(GfFlag1_LandmarkFound_Start, InId);
}

bool GfGameUtil::IsEnableSkipTravel(uint32 InMapJumpId)
{
	mm::Str64 SheetName = mm::Str64::Format("%s_FLD_LandmarkPop", GfDataMap::GetMapResourceName(InMapJumpId));

	if (const bdat::Sheet* Sheet = fw::BdatManager::GetSheet(SheetName))
	{
		for (uint32 IterLandmarkId : Sheet)
		{
			if (FLD_LandmarkPop_MAPJUMPID(IterLandmarkId, Sheet) == InMapJumpId)
			{
				uint32 ConditionId = FLD_LandmarkPop_stoff_cndID(IterLandmarkId, Sheet);

				return not ConditionId or not GfGameCondition::IsCondition(ConditionId);
			}
		}
	}

	return true;
}

ui::Str GfGameUtil::GetActionWindowText(GfObjHandle InObjHandle)
{
	const bdat::Sheet* TextSheet = nullptr;
	uint32 TextId = 0;

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc)
	{
		if (not ObjAcc.IsDestroy() and not ObjAcc.TestFlag(GfObjFlag_Out))
		{
			TextSheet = fld_actionwindow;

			if (ObjAcc.GetType() == GfObjType_Npc)
			{
				if (ObjAcc.IsValidModel())
				{
					TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_TalkActionTextId);
				}
				else
				{
					TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_KizunaActionTextId);
				}
			}
			else if (ObjAcc.GetType() == GfObjType_Gimmick)
			{
				if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
				{
					switch (GmkObj->GetType())
					{
						case gmk::Type_MapGimmick:
						{
							TextId = FLD_MapGimmick_actionwindowID(GmkObj->GetId());

							break;
						}
						case gmk::Type_TreasureBox:
						{
							if (GmkObj->As<gmk::ObjTreasureBox>()->IsNeedDig())
							{
								TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_TreasureBoxDigActionTextId);
							}
							else
							{
								TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_TreasureBoxActionTextId);
							}

							break;
						}
						case gmk::Type_Npc:
						case gmk::Type_Blade:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_TalkActionTextId);

							break;
						}
						case gmk::Type_Collection:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_CollectActionTextId);

							break;
						}
						case gmk::Type_Salvage:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_SalvageActionTextId);

							break;
						}
						case gmk::Type_SalvageLocator:
						case gmk::Type_BattleChallengeReward:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_TreasureBoxActionTextId);

							break;
						}
						case gmk::Type_Grave:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_GraveActionTextId);

							break;
						}
						case gmk::Type_KizunaTalk:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_KizunaActionTextId);

							break;
						}
						case gmk::Type_Jump:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_JumpActionTextId);

							break;
						}
						case gmk::Type_Warp:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_WarpActionTextId);

							break;
						}
						case gmk::Type_Door:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_DoorActionTextId);

							break;
						}
						case gmk::Type_Elevator:
						{
							TextId = FLD_wildcardData_valueU2(GfFieldWildcardId_ElevatorActionTextId);

							break;
						}
					}
				}
			}
		}
	}

	return ui::Str(TextSheet, TextId);
}

ui::Str GfGameUtil::GetGmkName(GfObjHandle InObjHandle)
{
	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
	{
		switch (GmkObj->GetType())
		{
			case gmk::Type_TreasureBox:
			{
				if (GmkObj->As<gmk::ObjTreasureBox>()->IsNeedDig())
				{
					return ui::Str(fld_gmkname, FLD_wildcardData_valueU2(GfFieldWildcardId_TreasureBoxDigTextId));
				}
				else
				{
					return ui::Str(fld_gmkname, RSC_TboxList_MSG_ID(GfObjUtil::GetSetupGimmick(InObjHandle)->Id));
				}
			}
			case gmk::Type_Event:
			{
				return ui::Str(fld_gmkname, FLD_EventPop_Name(GmkObj->GetId(), GmkObj->GetSheet()));
			}
			case gmk::Type_Collection:
			{
				return ui::Str(fld_gmkname, FLD_wildcardData_valueU2(GfFieldWildcardId_CollectNameTextId));
			}
			case gmk::Type_Salvage:
			{
				return ui::Str(fld_gmkname, 113);
			}
			case gmk::Type_SalvageLocator:
			{
				if (GmkObj->As<gmk::ObjSalvageLocator>()->IsTreasure())
				{
					return ui::Str(fld_gmkname, 2);
				}

				break;
			}
			case gmk::Type_MapGimmick:
			{
				return ui::Str(fld_gmkname, FLD_MapGimmick_tgtMSG_ID(GmkObj->GetId()));
			}
			case gmk::Type_Jump:
			{
				return ui::Str(fld_gmkname, FLD_JumpGimmick_tgtMSG_ID(GmkObj->GetId()));
			}
			case gmk::Type_Warp:
			{
				return ui::Str(fld_gmkname, FLD_WarpGimmick_tgtMSG_ID(GmkObj->GetId()));
			}
			case gmk::Type_Door:
			{
				return ui::Str(fld_gmkname, FLD_DoorGimmick_tgtMSG_ID(GmkObj->GetId()));
			}
			case gmk::Type_Grave:
			{
				return ui::Str(fld_gmkname, FLD_wildcardData_valueU2(GfFieldWildcardId_GraveNameTextId));
			}
			case gmk::Type_KizunaTalk:
			{
				return ui::Str(fld_gmkname, 114);
			}
			case gmk::Type_Elevator:
			{
				if (GmkObj->As<gmk::ObjElevator>()->IsCallSwitch(InObjHandle))
				{
					return ui::Str(fld_gmkname, FLD_ElevatorGimmick_tgt_callswitchMSG_ID(GmkObj->GetId()));
				}
				else
				{
					return ui::Str(fld_gmkname, FLD_ElevatorGimmick_tgt_liftswitchMSG_ID(GmkObj->GetId()));
				}
			}
			case gmk::Type_BattleChallengeReward:
			{
				return ui::Str(fld_gmkname, FLD_wildcardData_valueU2(GfFieldWildcardId_BattleChallengeRewardNameTextId));
			}
		}
	}

	return ui::Str();
}

bool GfGameUtil::GetGmkTargetPointPos(mm::Vec3& OutPosition, uint32 InPointId)
{
	if (not InPointId)
	{
		return false;
	}

	if (gmk::Obj* GmkObj = gmk::Manager::Get().FindObjByIndex(gmk::Type_TargetPoint, InPointId - 1))
	{
		OutPosition = GmkObj->GetPosition();

		return true;
	}

	return false;
}

bool GfGameUtil::GetGmkTargetPointPos(mm::Vec3& OutPosition, GfObjHandle InObjHandle)
{
	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle);

	if (not GmkObj)
	{
		return false;
	}

	if (not mm::OneOf(GmkObj->GetType(), gmk::Type_Enemy, gmk::Type_RoutedEnemy))
	{
		return false;
	}

	return GetGmkTargetPointPos(OutPosition, FLD_EnemyPop_tagetpoint_name(GmkObj->GetId(), GmkObj->GetSheet()));
}

bool GfGameUtil::IsUIGameObjHandleValid(GfObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return false;
	}

	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return false;
	}

	if (ObjAcc.IsDestroy())
	{
		return false;
	}

	if (ObjAcc.TestFlag(GfObjFlag_Out))
	{
		return false;
	}

	return true;
}

uint32 GfGameUtil::GetNamedListIndex(uint32 InArrangeId)
{
	for (uint32 IterNamedId : BTL_NamedList)
	{
		if (BTL_NamedList_EnemyID(IterNamedId) == InArrangeId)
		{
			return IterNamedId;
		}
	}

	return 0;
}

bool GfGameUtil::IsDefeatNamed(uint32 InArrangeId, GfGameDifficulty InDifficulty)
{
	uint32 NamedIndex = GetNamedListIndex(InArrangeId);

	if (NamedIndex == 0)
	{
		return false;
	}

	return mm::Bit::Test(GfDataManager::GetGameData().NamedEnemyClears[NamedIndex].ClearDifficultyBitmap, InDifficulty);
}

uint32 GfGameUtil::GetClearNamedTime(uint32 InArrangeId, GfGameDifficulty InDifficulty)
{
	uint32 NamedIndex = GetNamedListIndex(InArrangeId);

	if (not NamedIndex)
	{
		return UINT32_MAX;
	}

	const GfNamedEnemyClearData& ClearData = GfDataManager::GetGameData().NamedEnemyClears[NamedIndex];

	switch (InDifficulty)
	{
		case GfGameDifficulty_Normal:
			return ClearData.ClearTimeNormal;
		case GfGameDifficulty_Easy:
			return ClearData.ClearTimeEasy;
		case GfGameDifficulty_Hard:
			return ClearData.ClearTimeHard;
		case GfGameDifficulty_Custom:
			return ClearData.ClearTimeCustom;
	}

	return UINT32_MAX;
}

void GfGameUtil::SetClearNamedTime(uint32 InArrangeId, uint32 InTime, GfGameDifficulty InDifficulty)
{
	if (not GfGameManager::IsEnableNamedRecord() or GfGameManager::IsBattleChallengeActive())
	{
		return;
	}

	uint32 NamedIndex = GetNamedListIndex(InArrangeId);

	if (NamedIndex == 0)
	{
		return;
	}

	if (IsDefeatNamed(InArrangeId, InDifficulty) and GetClearNamedTime(InArrangeId, InDifficulty) <= InTime)
	{
		return;
	}

	GfNamedEnemyClearData& ClearData = GfDataManager::GetGameData().NamedEnemyClears[NamedIndex];

	switch (InDifficulty)
	{
		case GfGameDifficulty_Normal:
			ClearData.ClearTimeNormal = InTime;
			break;
		case GfGameDifficulty_Easy:
			ClearData.ClearTimeEasy = InTime;
			break;
		case GfGameDifficulty_Hard:
			ClearData.ClearTimeHard = InTime;
			break;
		case GfGameDifficulty_Custom:
			ClearData.ClearTimeCustom = InTime;
			break;
	}

	mm::Bit::Set(ClearData.ClearDifficultyBitmap, InDifficulty);
}

uint32 GfGameUtil::GetObjCountByEnemyArrangeId(uint32 InArrangeId)
{
	return GfGameObjManager::GetObjCountByEnemyArrangeId(InArrangeId) + GfObjManager::GetSetupObjCountByEnemyArrangeId(InArrangeId);
}

bool GfGameUtil::IsUINameDistance(GfObjHandle InObjHandle)
{
	if (IsUIGameObjHandleValid(InObjHandle))
	{
		float NameRadius = GetUINameDistance(InObjHandle);

		if (NameRadius > 0.0f)
		{
			GfObjAcc ObjAcc(InObjHandle);
			gmk::DistCond Distance;

			gmk::Util::InitDistCond(Distance, NameRadius);

			return gmk::Util::CheckDistCond(Distance, ObjAcc.GetWorldTransform().Position);
		}
	}

	return false;
}

bool GfGameUtil::IsUIIconDistance(GfObjHandle InObjHandle)
{
	if (IsUIGameObjHandleValid(InObjHandle))
	{
		GfObjAcc ObjAcc(InObjHandle);

		switch (ObjAcc.GetType())
		{
			case GfObjType_Enemy:
			case GfObjType_Npc:
			case GfObjType_Gimmick:
			{
				float IconRadius;
				bool bUseNameDistance = false;

				if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
				{
					switch (GmkObj->GetType())
					{
						case gmk::Type_TreasureBox:
						case gmk::Type_Collection:
						case gmk::Type_MapGimmick:
						case gmk::Type_Grave:
						case gmk::Type_Door:
						case gmk::Type_Elevator:
						case gmk::Type_EnemyWave:
						case gmk::Type_BattleChallengeReward:
							bUseNameDistance = true;
							break;
					}
				}

				if (bUseNameDistance)
				{
					float NameRadius = GetUINameDistance(InObjHandle);

					if (NameRadius <= 0.0f)
					{
						return false;
					}

					IconRadius = NameRadius * FLD_wildcardData_valueF4(GfFieldWildcardId_IconNameDistanceFactor);
				}
				else
				{
					IconRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_IconDistance);
				}

				if (IconRadius > 0.0f)
				{
					gmk::DistCond Distance;

					gmk::Util::InitDistCond(Distance, IconRadius);

					return gmk::Util::CheckDistCond(Distance, ObjAcc.GetWorldTransform().Position);
				}

				break;
			}
		}
	}

	return false;
}

uint32 GfGameUtil::GetUIIconId(GfObjHandle InObjHandle)
{
	if (IsUIGameObjHandleValid(InObjHandle))
	{
		if (GfQuestIconType QuestIconType = GfQuestTarget::GetIconType(InObjHandle))
		{
			return GetQuestIconId(QuestIconType);
		}

		GfObjAcc ObjAcc(InObjHandle);

		switch (ObjAcc.GetType())
		{
			case GfObjType_Npc:
			{
				if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
				{
					switch (GmkObj->GetType())
					{
						case gmk::Type_Npc:
						case gmk::Type_RoutedNpc:
						case gmk::Type_BattleChallengePortal:
						{
							const bdat::Sheet* GmkSheet = GmkObj->GetSheet();
							uint32 GmkId = GmkObj->GetId();

							if (GfQuestHandle QuestHandle = GfQuestUtil::MakeHandle(FLD_NpcPop_QuestID(GmkId, GmkSheet)))
							{
								if (GfQuestIconType QuestIconType = GfQuestTarget::GetIconType(InObjHandle, QuestHandle))
								{
									return GetQuestIconId(QuestIconType);
								}

								if (not ObjAcc.TestAttribute(GfObjAttributeFlag_Access) and not ObjAcc.TestAttribute(GfObjAttributeFlag_Target))
								{
									return NO_INDEX;
								}
							}

							if (uint32 ShopId = FLD_NpcPop_ShopID(GmkId, GmkSheet))
							{
								return GfDataShop::GetIcon(ShopId);
							}

							if (GfObj* Obj = ObjAcc.GetObj())
							{
								if (GfComBehaviorNpc* BehaviorComponent = Obj->GetBehaviorNpcComponent())
								{
									if (BehaviorComponent->IsTalkBonus())
									{
										return FLD_wildcardData_valueU2(GfFieldWildcardId_TalkBonusIconId);
									}
								}
							}

							return FLD_wildcardData_valueU2(GfFieldWildcardId_TalkIconId);
						}
						case gmk::Type_Blade:
						{
							return FLD_wildcardData_valueU2(GfFieldWildcardId_TalkIconId);
						}
					}
				}

				break;
			}
			case GfObjType_Gimmick:
			{
				if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
				{
					switch (GmkObj->GetType())
					{
						case gmk::Type_TreasureBox:
						{
							if (gmk::Util::GetFieldSkillSettingId(GmkObj))
							{
								return FLD_wildcardData_valueU2(GfFieldWildcardId_FieldSkillIconId);
							}
							else
							{
								return GfIconId_Treasure;
							}
						}
						case gmk::Type_Event:
						{
							return GmkObj->As<gmk::ObjEvent>()->GetIconId();
						}
						case gmk::Type_SalvageLocator:
						{
							if (GmkObj->As<gmk::ObjSalvageLocator>()->IsTreasure())
							{
								return GfIconId_Treasure;
							}

							break;
						}
						case gmk::Type_MapGimmick:
						case gmk::Type_Jump:
						case gmk::Type_Warp:
						{
							if (gmk::Util::GetFieldSkillSettingId(GmkObj))
							{
								return FLD_wildcardData_valueU2(GfFieldWildcardId_FieldSkillIconId);
							}

							break;
						}
						case gmk::Type_EnemyWave:
						{
							if (GmkObj->As<gmk::ObjEnemyWave>()->IsAccessMode())
							{
								return GfIconId_Treasure;
							}
							else
							{
								return NO_INDEX;
							}
						}
						case gmk::Type_BattleChallengeReward:
						{
							return GfIconId_Treasure;
						}
					}
				}

				if (ObjAcc.TestAttribute(GfObjAttributeFlag_Access))
				{
					return GfIconId_Access;
				}

				break;
			}
		}
	}

	return NO_INDEX;
}

uint32 GfGameUtil::GetUIOffsetId(GfObjHandle InObjHandle)
{
	if (IsUIGameObjHandleValid(InObjHandle))
	{
		switch (GfObjUtil::GetType(InObjHandle))
		{
			case GfObjType_Enemy:
			{
				return RSC_En_offsetID(GfObjUtil::GetSetupEnemy(InObjHandle)->Id);
			}
			case GfObjType_Npc:
			{
				return GfDataNpc::GetMenuOffsetId(GfObjUtil::GetSetupNpc(InObjHandle)->Id);
			}
			case GfObjType_Mob:
			{
				return GfDataMob::GetMenuOffsetId(GfObjUtil::GetSetupMob(InObjHandle)->Id);
			}
			case GfObjType_Gimmick:
			{
				if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
				{
					switch (GmkObj->GetType())
					{
						case gmk::Type_TreasureBox:
						{
							if (GmkObj->As<gmk::ObjTreasureBox>()->IsNeedDig())
							{
								return FLD_wildcardData_valueU2(GfFieldWildcardId_TreasureBoxDigOffsetId);
							}
							else
							{
								return RSC_TboxList_offsetID(GfObjUtil::GetSetupGimmick(InObjHandle)->Id);
							}

							break;
						}
						case gmk::Type_Event:
						{
							return FLD_EventPop_UIOffset(GmkObj->GetId(), GmkObj->GetSheet());
						}
						case gmk::Type_Collection:
						{
							return FLD_wildcardData_valueU2(GfFieldWildcardId_CollectOffsetId);
						}
						case gmk::Type_Salvage:
						{
							return FLD_wildcardData_valueU2(GfFieldWildcardId_SalvageOffsetId);
						}
						case gmk::Type_SalvageLocator:
						{
							if (GmkObj->As<gmk::ObjSalvageLocator>()->IsTreasure())
							{
								return RSC_TboxList_offsetID(GfObjUtil::GetSetupGimmick(InObjHandle)->Id);
							}

							break;
						}
						case gmk::Type_MapGimmick:
						{
							return FLD_MapGimmick_offsetID(GmkObj->GetId());
						}
						case gmk::Type_Jump:
						{
							return FLD_JumpGimmick_offsetID(GmkObj->GetId());
						}
						case gmk::Type_Warp:
						{
							return FLD_WarpGimmick_offsetID(GmkObj->GetId());
						}
						case gmk::Type_Door:
						{
							return FLD_DoorGimmick_offsetID(GmkObj->GetId());
						}
						case gmk::Type_Grave:
						{
							return FLD_wildcardData_valueU2(GfFieldWildcardId_GraveOffsetId);
						}
						case gmk::Type_KizunaTalk:
						{
							return FLD_wildcardData_valueU2(GfFieldWildcardId_KizunaOffsetId);
						}
						case gmk::Type_Elevator:
						{
							if (GmkObj->As<gmk::ObjElevator>()->IsCallSwitch(InObjHandle))
							{
								return FLD_ElevatorGimmick_call_offsetID(GmkObj->GetId());
							}
							else
							{
								return FLD_ElevatorGimmick_lift_offsetID(GmkObj->GetId());
							}
						}
						case gmk::Type_BattleChallengeReward:
						{
							return FLD_wildcardData_valueU2(GfFieldWildcardId_BattleChallengeRewardOffsetId);
						}
					}
				}

				break;
			}
		}
	}

	return NO_INDEX;
}

float GfGameUtil::GetUINameDistance(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	switch (ObjAcc.GetType())
	{
		case GfObjType_Enemy:
		{
			return GfFieldManager::GetEnemyBalloonRadius();
		}
		case GfObjType_Npc:
		{
			return FLD_wildcardData_valueF4(GfFieldWildcardId_NameDistance);
		}
		case GfObjType_Gimmick:
		{
			if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle))
			{
				switch (GmkObj->GetType())
				{
					case gmk::Type_TreasureBox:
					{
						gmk::ObjTreasureBox* GmkTreasureBoxObj = GmkObj->As<gmk::ObjTreasureBox>();

						if (GmkTreasureBoxObj->IsNeedDig())
						{
							return GmkTreasureBoxObj->GetDigNameRadius();
						}
						else
						{
							return GmkTreasureBoxObj->GetNameRadius();
						}

						break;
					}
					case gmk::Type_Event:
					{
						return FLD_wildcardData_valueF4(GfFieldWildcardId_EventNameDistance);
					}
					case gmk::Type_Collection:
					{
						return GmkObj->As<gmk::ObjCollection>()->GetNameRadius();
					}
					case gmk::Type_Salvage:
					case gmk::Type_KizunaTalk:
					case gmk::Type_BattleChallengeReward:
					{
						return FLD_wildcardData_valueF4(GfFieldWildcardId_NameDistance);
					}
					case gmk::Type_SalvageLocator:
					{
						if (GmkObj->As<gmk::ObjSalvageLocator>()->IsTreasure())
						{
							return FLD_wildcardData_valueF4(GfFieldWildcardId_NameDistance);
						}

						break;
					}
					case gmk::Type_MapGimmick:
					{
						gmk::ObjMapGimmick* GmkMapGimmickObj = GmkObj->As<gmk::ObjMapGimmick>();

						if (GmkMapGimmickObj->IsNameDisplay())
						{
							return GmkMapGimmickObj->GetNameRadius();
						}

						break;
					}
					case gmk::Type_Grave:
					{
						return FLD_wildcardData_valueF4(GfFieldWildcardId_GraveNameDistance);
					}
					case gmk::Type_Jump:
					{
						return GmkObj->As<gmk::ObjJump>()->GetNameRadius();
					}
					case gmk::Type_Warp:
					{
						return GmkObj->As<gmk::ObjWarp>()->GetNameRadius();
					}
					case gmk::Type_Door:
					{
						if (ObjAcc.TestAttribute(GfObjAttributeFlag_Target))
						{
							return GmkObj->As<gmk::ObjDoor>()->GetNameRadius();
						}

						break;
					}
					case gmk::Type_Elevator:
					{
						if (ObjAcc.TestAttribute(GfObjAttributeFlag_Target))
						{
							gmk::ObjElevator* GmkElevatorObj = GmkObj->As<gmk::ObjElevator>();

							if (GmkElevatorObj->IsCallSwitch(InObjHandle))
							{
								return GmkElevatorObj->GetCallNameRadius();
							}
							else
							{
								return GmkElevatorObj->GetLiftNameRadius();
							}
						}

						break;
					}
				}
			}

			break;
		}
	}

	return -1.0f;
}

uint32 GfGameUtil::GetQuestIconId(GfQuestIconType InIconType)
{
	switch (InIconType)
	{
		case GfQuestIconType_Scenario:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_ScenarioIconId);
		case GfQuestIconType_Quest:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_QuestIconId);
		case GfQuestIconType_Objective:
			return FLD_wildcardData_valueU2(GfFieldWildcardId_ObjectiveIconId);
	}

	return NO_INDEX;
}

void GfGameUtil::UpdateOwnerBonus(GfOwnerBonus& InOwnerBonus)
{
	mm::Mem::Zero(InOwnerBonus.Values);

	mm::InlineVector<GfItem, 1024> Items;

	GfItemUtil::GetInfo(Items, GfItemType_Precious, false);

	for (const GfItem& Item : Items)
	{
		uint32 PreciousCategory = GfDataItem::GetCategory(Item.Id);

		if (PreciousCategory == GfItemCategory_PreciousOwnerBonus)
		{
			if (uint32 OwnerBonusId = GfDataItem::GetPreciousType(Item.Id))
			{
				uint32 OwnerBonusParamId = FLD_OwnerBonus_Type(OwnerBonusId);
				uint32 OwnerBonusValue = FLD_OwnerBonus_Value(OwnerBonusId);
				uint32 OwnerBonusValueMax = FLD_OwnerBonusParam_Max(OwnerBonusParamId);

				InOwnerBonus.Values[OwnerBonusParamId] = mm::Math::Min(InOwnerBonus.Values[OwnerBonusParamId] + OwnerBonusValue, OwnerBonusValueMax);
			}
		}
	}
}

uint32 GfGameUtil::AddCommonBlade(GfBladeData& InBladeData, uint32 InCrystalItemId)
{
	if (InCrystalItemId == GfCoreCrystalItemId_Initial)
	{
		InBladeData.Id = GfDataBlade::GetRexDefaultCommonBladeId();
	}
	else
	{
		InBladeData.Id = 0;
	}

	uint32 BladeId = GfDataBlade::AddCommonBlade(InBladeData);

	if (BladeId)
	{
		if (uint32 EventId = GfDataBlade::GetCreateEventId(BladeId))
		{
			SetWatchedEvent(EventId);
		}

		GfEventManager::CallBladeActivate(BladeId, GfActivateType_Unuse, GfActivateType_Reserve);
	}

	return BladeId;
}

uint32 GfGameUtil::AddRareBlade(GfBladeData& InBladeData)
{
	uint32 BladeId = GfDataBlade::AddRareBlade(InBladeData);

	if (BladeId)
	{
		GfActivateType PrevActivateType = GfDataBlade::GetActivateType(BladeId);

		if (BladeId == GfBladeId_Kubira)
		{
			GfDataBlade::SetCreatorDriverId(GfBladeId_Kubira_Powered, GfDataBlade::GetCreatorDriverId(GfBladeId_Kubira));
		}

		if (uint32 EventId = GfDataBlade::GetCreateEventId(BladeId))
		{
			SetWatchedEvent(EventId);
		}

		GfEventManager::CallBladeActivate(BladeId, PrevActivateType, GfActivateType_Reserve);
	}

	return BladeId;
}

void GfGameUtil::SetWatchedEvent(uint32 InEventId)
{
	if (not InEventId)
	{
		return;
	}

	GfDataEvent::SetWatchedEventFlag(InEventId);

	bool bSaveScenario = GfDataEvent::IsSaveScenarioEvent(InEventId);
	bool bBladeQuest = GfDataEvent::IsBladeQuestEvent(InEventId);
	bool bBladeCreate = GfDataEvent::IsBladeCreateEvent(InEventId);

	if (not bSaveScenario and not bBladeQuest and not bBladeCreate)
	{
		return;
	}

	GfGameData& GameData = GfDataManager::GetGameData();

	if (GfDataEvent::IsSavedEvent(InEventId, GameData))
	{
		return;
	}

	if (GameData.EventCount >= mm::CountOf(GameData.Events))
	{
		return;
	}

	GfEventData& EventData = GameData.Events[GameData.EventCount];

	EventData.EventId = InEventId;
	EventData.Time = GfFieldTime::GetGameTime();
	EventData.WeatherPreset = GfFieldWeather::GetCurrentWeatherPreset();
	EventData.WeatherType = GfFieldWeather::GetCurrentWeatherType();

	for (uint32 i = GfDriverId_Rex; i <= GfDriverId_Shin_Pc; ++i)
	{
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, i);

		EventData.WeaponItemIds[i - 1] = DriverDataAcc.GetWeaponItemId();
		EventData.BladeIds[i - 1] = DriverDataAcc.GetBladeId();
	}

	if (bBladeQuest)
	{
		EventData.DriverId = GfDataEvent::GetBladeQuestDriver(InEventId);
	}
	else if (bBladeCreate)
	{
		if (uint32 BladeId = GfGameEvent::GetPlayBladeId())
		{
			EventData.DriverId = GfDataBlade::GetCreatorDriverId(BladeId);
			EventData.BladeAttribute = GfDataBlade::GetAttribute(BladeId);

			for (uint32 i = 0; i < 4; ++i)
			{
				if (GfDataBlade::IsExtraPart(BladeId, i))
				{
					EventData.BladeExtraPartIndex = i;

					break;
				}
			}

			EventData.BladeId = BladeId;
			EventData.BladeVoId = GfDataBlade::GetVoiceId(BladeId);
		}
	}

	GameData.EventCount++;
}

bool GfGameUtil::CanGetNaviMoveVec(navi::Obj* InNaviObj)
{
	if (not InNaviObj)
	{
		return false;
	}

	if (not InNaviObj->IsActive())
	{
		return false;
	}

	if (InNaviObj->GetPathState() != navi::ObjPathState_ValidPath)
	{
		return false;
	}

	return true;
}

bool GfGameUtil::GetNaviMoveVec(mm::Vec3& OutMoveVec, navi::Obj* InNaviObj)
{
	if (not CanGetNaviMoveVec(InNaviObj))
	{
		return false;
	}

	OutMoveVec = InNaviObj->GetMoveVec();

	return true;
}

void GfGameUtil::SetHp(GfObjHandle InObjHandle, uint32 InHp)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		GfMsgObjHealHp HealHpMsg;

		HealHpMsg.Type = GfHealType_Rate;
		HealHpMsg.HpHeal = InHp;
		HealHpMsg.bRevive = true;

		Obj->ReceiveMessage(HealHpMsg);
	}
}

uint32 GfGameUtil::GetHp(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
		{
			if (GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty())
			{
				return StatusProperty->Hp;
			}
		}
	}

	return 0;
}

uint32 GfGameUtil::GetMaxHp(GfObjHandle InObjHandle)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComProperty* PropertyComponent = Obj->GetPropertyComponent())
		{
			if (GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty())
			{
				return StatusProperty->HpMax;
			}
		}
	}

	return 0;
}

bool GfGameUtil::GetHpForUI(GfObjHandle InObjHandle, uint32& OutHp)
{
	if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(InObjHandle))
	{
		OutHp = PropertyCharacter->Hp;

		return true;
	}

	return false;
}

bool GfGameUtil::GetMaxHpForUI(GfObjHandle InObjHandle, uint32& OutMaxHp)
{
	if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(InObjHandle))
	{
		OutMaxHp = PropertyCharacter->HpMax;

		return true;
	}

	return false;
}

void GfGameUtil::AddMoney(int32 InAmount)
{
	GfDataUtil::SetMoney(GfDataUtil::GetMoney() + InAmount);

	if (InAmount > 0)
	{
		GfSmallComAchievement::CreateTotal(GfStatsId_GoldGetTotal, InAmount);
		GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_GoldGet, InAmount);
		GfSmallComAchievement::CreatePartyBladeAll(GfStatsId_Gold, 1);
	}
}

void GfGameUtil::AddCoin(int32 InAmount)
{
	GfDataUtil::SetCoin(GfDataUtil::GetCoin() + InAmount);
}

void GfGameUtil::AddCrystal(int32 InAmount)
{
	GfDataHana::SetCrystal(GfDataHana::GetCrystal() + InAmount);
}

void GfGameUtil::AddExpInn(uint32 InDriverId, uint32 InAmount)
{
	if (InAmount == 0)
	{
		return;
	}

	if (InDriverId)
	{
		GfDataDriver::SetExp(InDriverId, GfDataDriver::GetExp(InDriverId) + InAmount);

		if (InDriverId == GfDriverId_Rex)
		{
			for (uint32 i = GfDriverId_Nia; i <= GfDriverId_Melef; ++i)
			{
				if (i != GfDriverId_Vandamme and GfDataDriver::IsAttachedParty(i) and GfDataDriver::IsActivateUnuse(i))
				{
					AddExpInn(i, InAmount);
				}
			}
		}
	}
	else
	{
		GfDriverIdList DriverIds;

		GfDataDriver::GetListPartyAll(DriverIds);

		for (uint32 i = GfDriverId_Rex; i <= GfDriverId_Melef; ++i)
		{
			if (DriverIds.Contains(i))
			{
				continue;
			}

			if (i == GfDriverId_Vandamme and GfGameUtil::IsVandammeDead())
			{
				continue;
			}

			DriverIds.Add(i);
		}

		for (uint16 DriverId : DriverIds)
		{
			AddExpInn(DriverId, InAmount);
		}
	}
}

void GfGameUtil::DecExpInn(uint32 InDriverId, uint32 InAmount)
{
	if (InDriverId)
	{
		uint32 Exp = GfDataDriver::GetExp(InDriverId);

		if (Exp > InAmount)
		{
			Exp -= InAmount;
		}
		else
		{
			Exp = 0;
		}

		GfDataDriver::SetExp(InDriverId, Exp);
	}
}

void GfGameUtil::AddExpBattle(uint32 InDriverId, uint32 InAmount)
{
	if (InAmount == 0)
	{
		return;
	}

	if (InDriverId)
	{
		if (GfDataDriver::IsScenarioMask(InDriverId))
		{
			return;
		}

		GfDataDriver::SetBattleExp(InDriverId, GfDataDriver::GetBattleExp(InDriverId) + InAmount);

		uint32 PrevLevel = GfDataDriver::GetLevel(InDriverId);
		uint32 Level = PrevLevel;
		uint32 BattleExp = GfDataDriver::GetBattleExp(InDriverId);

		while (Level < GF_DRIVER_LEVEL_MAX and Level >= BTL_Grow->GetFirstRowId() and Level < BTL_Grow->GetLastRowId())
		{
			uint32 NextLevelExp = BTL_Grow_LevelExp(Level + 1);

			if (BattleExp < NextLevelExp)
			{
				break;
			}

			BattleExp -= NextLevelExp;

			GfDataDriver::SetLevel(InDriverId, Level + 1);

			Level = GfDataDriver::GetLevel(InDriverId);
		}

		if (Level != PrevLevel)
		{
			GfDataDriver::SetBattleExp(InDriverId, BattleExp);
			GfSmallComFieldVoice::CreateLevelUp(GfObjIdent(GfObjType_Driver, InDriverId));

			if (GfObjHandle ObjHandle = GfGameParty::GetHandleDriverById(InDriverId))
			{
				GfSmallComMaximumHeal::Create(ObjHandle);
			}

			GfEventManager::CallDriverLevel(InDriverId, Level, PrevLevel);
			GfDataDriver::ReleaseArts(InDriverId, 0, true);
		}

		if (InDriverId == GfDriverId_Rex)
		{
			for (uint32 i = GfDriverId_Nia; i <= GfDriverId_Melef; ++i)
			{
				if (i != GfDriverId_Vandamme and GfDataDriver::IsAttachedParty(i) and GfDataDriver::IsActivateUnuse(i))
				{
					AddExpInn(i, InAmount);
				}
			}
		}
	}
	else
	{
		GfDriverIdList DriverIds;

		GfDataDriver::GetListReserve(DriverIds);
		GfDataDriver::GetListPartyForm(DriverIds);

		for (uint16 DriverId : DriverIds)
		{
			AddExpBattle(DriverId, InAmount);
		}
	}
}

void GfGameUtil::ExecLevelUp(uint32 InDriverId, uint32 InLevel)
{
	if (GfDataDriver::IsScenarioMask(InDriverId))
	{
		return;
	}

	uint32 PrevLevel = GfDataDriver::GetLevel(InDriverId);

	if (PrevLevel >= GF_DRIVER_LEVEL_MAX)
	{
		return;
	}

	uint32 Level = PrevLevel;
	uint32 TotalExp = GfDataDriver::GetBattleExp(InDriverId) + GfDataDriver::GetExp(InDriverId);

	while (Level < InLevel and Level < GF_DRIVER_LEVEL_MAX)
	{
		uint32 NextLevelExp = BTL_Grow_LevelExp(Level + 1);

		if (TotalExp < NextLevelExp)
		{
			break;
		}

		TotalExp -= NextLevelExp;
		Level++;
	}

	if (Level != PrevLevel)
	{
		GfDataDriver::SetLevel(InDriverId, Level);
		GfDataDriver::SetExp(InDriverId, TotalExp);
		GfDataDriver::SetBattleExp(InDriverId, 0);
		GfSmallComFieldVoice::CreateLevelUp(GfObjIdent(GfObjType_Driver, InDriverId));

		if (GfObjHandle ObjHandle = GfGameParty::GetHandleDriverById(InDriverId))
		{
			GfSmallComMaximumHeal::Create(ObjHandle);
		}

		GfEventManager::CallDriverLevel(InDriverId, Level, PrevLevel);
		GfDataDriver::ReleaseArts(InDriverId, 0, true);
	}
}

void GfGameUtil::ExecLevelDown(uint32 InDriverId, uint32 InLevel)
{
	uint32 Level = GfDataDriver::GetLevel(InDriverId);

	if (Level <= InLevel)
	{
		return;
	}

	uint32 Exp = GfDataDriver::GetExp(InDriverId) + GfDataDriver::GetBattleExp(InDriverId);

	for (uint32 i = InLevel; i < Level; ++i)
	{
		Exp += BTL_Grow_LevelExp(i + 1);
	}

	GfDataDriver::SetLevel(InDriverId, InLevel);
	GfDataDriver::SetExp(InDriverId, Exp);
	GfDataDriver::SetBattleExp(InDriverId, 0);
}

void GfGameUtil::AddSp(uint32 InDriverId, int32 InAmount)
{
	if (InDriverId)
	{
		if (GfDataDriver::IsScenarioMask(InDriverId))
		{
			return;
		}

		GfDataDriver::AddSkillPoint(InDriverId, InAmount);
	}
	else
	{
		GfDriverIdList DriverIds;

		GfDataDriver::GetListPartyAll(DriverIds);

		for (uint16 DriverId : DriverIds)
		{
			AddSp(DriverId, InAmount);
		}
	}
}

void GfGameUtil::AddIdea(uint32 InDriverId, GfIdea InIdea, int32 InAmount)
{
	if (InDriverId)
	{
		int32 Amount = InAmount + GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_IdeaPointGet];
		GfDriverIdeagramData& IdeagramData = GfDataDriver::GetIdeagramData(InDriverId);
		uint32 PrevLevel = GfDataIdea::GetLevel(IdeagramData, InIdea);

		GfDataIdea::SetPoint(IdeagramData, InIdea, IdeagramData.Ideas[InIdea].Point + Amount);

		uint32 Level = GfDataIdea::GetLevel(IdeagramData, InIdea);

		if (Level != PrevLevel)
		{
			GfSmallComPopup::CreateIdea(InDriverId, InIdea, Level);
		}
	}
	else
	{
		GfDriverIdList DriverIds;

		GfDataDriver::GetListPartyAll(DriverIds);

		for (uint16 DriverId : DriverIds)
		{
			AddIdea(DriverId, InIdea, InAmount);
		}
	}
}

void GfGameUtil::AddDevelopPoint(uint32 InZoneId, uint32 InAmount)
{
	if (InZoneId == GfZoneId_Acedia and GfDataMap::IsArcadiaDestroy())
	{
		InZoneId = GfZoneId_Liberalitas;
	}

	uint32 Amount = InAmount + GfGameManager::GetOwnerBonus().Values[GfOwnerBonusType_DevelopPointGet];

	if (not InZoneId)
	{
		InZoneId = GfZoneId_Avaritia;
	}

	GfDataDevelop::SetPoint(InZoneId, GfDataDevelop::GetPoint(InZoneId) + Amount);
	GfSmallComLevelUpDevelop::Create();
}

void GfGameUtil::ExecDevelopLevelUp()
{
	static constexpr uint32 DevelopMapIds[] =
	{
		GfMapId_Avaritia,
		GfMapId_Gula,
		GfMapId_Invidia,
		GfMapId_Superbia,
		GfMapId_Liberalitas,
		GfMapId_Arcadia,
		GfMapId_Luxuria,
		GfMapId_ElpisSpiritCave,
	};

	uint32 LevelPoints[GF_DEVELOP_LEVEL_MAX];

	for (uint32 i = 0; i < GF_DEVELOP_LEVEL_MAX; ++i)
	{
		LevelPoints[i] = FLD_DevelopmentLevel_Value(GfDevelopConfigId_Level1Point + i);
	}

	for (uint32 i = 0; i < mm::CountOf(DevelopMapIds); ++i)
	{
		uint32 ZoneId = i + 1;
		uint32 Level = GfDataDevelop::GetLevel(ZoneId);
		uint32 Point = GfDataDevelop::GetPoint(ZoneId);

		for (uint32 j = GF_DEVELOP_LEVEL_MAX; j-- > 0; )
		{
			if (Level < j + 1 and Point >= LevelPoints[j])
			{
				GfDataDevelop::SetLevel(ZoneId, j + 1);

				break;
			}
		}

		uint32 NewLevel = GfDataDevelop::GetLevel(ZoneId);

		if (NewLevel != Level)
		{
			GfSmallComPopup::CreateDevelop(DevelopMapIds[i], NewLevel);
		}
	}

	GfQuestManager::CheckTaskAll();
}

void GfGameUtil::SetMaxPartyGauge()
{
	btl::DataManager::SetPartyGauge(btl::PARTY_GAUGE_MAX);
}

void GfGameUtil::SetPartyChange10010()
{
	static uint32 RemoveBladeIds[] =
	{
		GfBladeId_Nia,
		GfBladeId_Kagutsuchi,
		GfBladeId_Byakko,
		GfBladeId_Saika,
		GfBladeId_HanaJS,
		GfBladeId_HanaJK,
		GfBladeId_HanaJD,
	};

	static uint32 RemoveDriverIds[] =
	{
		GfDriverId_Nia,
		GfDriverId_Tora,
		GfDriverId_Melef,
		GfDriverId_Sieg,
	};

	uint32 RexBladeCount = 0;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (uint32 BladeId = GfDataDriver::GetBladeId(GfDriverId_Rex, i))
		{
			if (not mm::OneOf(BladeId, GfBladeId_Homura, GfBladeId_Hikari, GfBladeId_Byakko, GfBladeId_Suzaku, GfBladeId_Kagutsuchi, GfBladeId_Saika, GfBladeId_Nia))
			{
				RexBladeCount++;
			}
		}
	}

	for (uint32 BladeId : RemoveBladeIds)
	{
		if (GfDataBlade::IsActivateMercenaryTeam(BladeId))
		{
			ExecEquipMercenariesBlade(0, BladeId, false);
		}

		if (not GfDataBlade::IsActivateUnuse(BladeId))
		{
			GfDataBlade::SetUnselect(BladeId, true);
		}

		if (GfDataBlade::GetDriverId(BladeId) == GfDriverId_Rex)
		{
			GfSmallComPartyChange::RemoveBlade(BladeId, false);
		}
	}

	GfSmallComPartyChange::RemoveBlade(GfBladeId_Homura, false);
	GfDataBlade::SetUnselect(GfBladeId_Homura, true);
	GfSmallComPartyChange::RemoveBlade(GfBladeId_Hikari, false);
	GfDataBlade::SetUnselect(GfBladeId_Hikari, true);
	GfSmallComPartyChange::RemoveBlade(GfBladeId_Pneuma, false);
	GfDataBlade::SetUnselect(GfBladeId_Pneuma, true);

	if (RexBladeCount < GF_DRIVER_BLADE_SLOT_MAX)
	{
		GfBladeIdList BladeIds;

		BladeIds.Add(GfBladeId_Suzaku);

		GfDataBlade::GetListRare(BladeIds);
		GfDataBlade::GetListDlcRare(BladeIds);
		GfDataBlade::GetListCommon(BladeIds);

		for (uint32 BladeId : BladeIds)
		{
			if (not GfDataBlade::IsActivateUnuse(BladeId)
				and not GfDataBlade::IsUnselect(BladeId)
				and not GfDataBlade::IsActivateMercenaryTeam(BladeId)
				and not GfDataBlade::GetDriverId(BladeId))
			{
				GfDataBlade::SetEnableEngageRex(BladeId, true);
				GfSmallComPartyChange::AddBlade(BladeId, GfDriverId_Rex, NO_INDEX);

				RexBladeCount++;

				if (RexBladeCount >= GF_DRIVER_BLADE_SLOT_MAX)
				{
					break;
				}
			}
		}
	}

	for (uint32 DriverId : RemoveDriverIds)
	{
		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

		for (uint32 i = 0; i < BladeSlotCount; ++i)
		{
			if (uint32 BladeId = GfDataDriver::GetBladeId(DriverId, i))
			{
				GfDataBlade::SetUnselect(BladeId, true);
			}
		}

		GfSmallComPartyChange::RemoveDriver(DriverId, false);
	}

	GfSmallComPartyChange::AddDriver(GfDriverId_Rex);
}

void GfGameUtil::SetPartyChange10020()
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		uint32 BladeId = GfDataBlade::GetBladeId(i);

		if (not BladeId or not GfDataBlade::IsUnselect(BladeId))
		{
			continue;
		}

		if (GfDataBlade::IsRegularBlade(BladeId) and GfDataBlade::IsActivateUnuse(BladeId))
		{
			GfDataBlade::SetActivateReserve(BladeId);
		}

		GfDataBlade::SetUnselect(BladeId, false);
	}

	GfSmallComPartyChange::AddBlade(GfBladeId_Hikari, GfDriverId_Rex, NO_INDEX);
	GfSmallComPartyChange::AddBlade(GfBladeId_Homura, GfDriverId_Rex, NO_INDEX);
	GfSmallComPartyChange::AddBlade(GfBladeId_Pneuma, GfDriverId_Rex, NO_INDEX);

	GfSmallComPartyChange::AddDriver(GfDriverId_Nia);
	GfSmallComPartyChange::AddDriver(GfDriverId_Tora);
	GfSmallComPartyChange::AddDriver(GfDriverId_Melef);
	GfSmallComPartyChange::AddDriver(GfDriverId_Sieg);
}

void GfGameUtil::ChangeKubira()
{
	if (GfDataBlade::IsActivateUnuse(GfBladeId_Kubira)
		or GfDataBlade::IsActivateMercenaryTeam(GfBladeId_Kubira)
		or not GfDataBlade::IsActivateUnuse(GfBladeId_Kubira_Powered))
	{
		return;
	}

	uint32 DriverId = GfDataBlade::GetDriverId(GfBladeId_Kubira);
	uint32 ActiveBladeId = 0;
	uint32 BladeSlot = NO_INDEX;

	if (DriverId)
	{
		ActiveBladeId = GfDataDriver::GetBladeId(DriverId, NO_INDEX);
		BladeSlot = GfDataBlade::GetBladeSlot(GfBladeId_Kubira);
	}

	for (uint32 i = 0; i < GfDataBlade::GetOrbSlotCount(GfBladeId_Kubira); ++i)
	{
		if (uint32 OrbItemId = GfDataBlade::GetOrbItemId(GfBladeId_Kubira, i))
		{
			GfEquipUtil::EquipOrb(GfBladeId_Kubira, i, 0);
			GfEquipUtil::EquipOrb(GfBladeId_Kubira_Powered, i, OrbItemId);
		}
	}

	GfDataBlade::SetWeaponItemId(GfBladeId_Kubira_Powered, GfDataBlade::GetWeaponItemId(GfBladeId_Kubira));
	GfDataBlade::SetFavorite(GfBladeId_Kubira_Powered, GfDataBlade::IsFavorite(GfBladeId_Kubira));
	GfDataBlade::SetEnableEngageRex(GfBladeId_Kubira_Powered, GfDataBlade::IsEnableEngageRex(GfBladeId_Kubira));
	GfDataBlade::SetCreatorDriverId(GfBladeId_Kubira_Powered, GfDataBlade::GetCreatorDriverId(GfBladeId_Kubira));
	GfDataDriver::UnsetBlade(GfBladeId_Kubira);

	if (DriverId)
	{
		GfDataBlade::SetActivateDriver(GfBladeId_Kubira_Powered, BladeSlot, DriverId, 0);
	}
	else
	{
		GfDataBlade::SetActivateReserve(GfBladeId_Kubira_Powered);
	}

	GfSmallComPartyChange::RemoveBlade(GfBladeId_Kubira, false);

	if (ActiveBladeId == GfBladeId_Kubira)
	{
		GfSmallComCurrentBlade::Create(GfBladeId_Kubira_Powered);
	}
}

void GfGameUtil::CalcQuestArtsCount(uint32 InDriverId, uint32 InArtsIndex)
{
	struct QuestArtsInfo
	{
		uint32 ArtsId;
		uint32 ArtsLevel;
		uint32 Count;
		uint32 QuestId;
	};

	static constexpr QuestArtsInfo QuestArtsInfos[] =
	{
		{ 199, 1, 1, 5358 },
		{ 167, 1, 1, 5358 },
		{ 213, 1, 1, 5359 },
		{ 150, 1, 1, 5359 },
		{ 200, 1, 1, 5359 },
		{ 206, 1, 1, 5360 },
		{ 174, 1, 1, 5360 },
		{ 162, 1, 1, 5360 },
	};

	GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

	for (uint32 i = 0; i < mm::CountOf(QuestArtsInfos); ++i)
	{
		const QuestArtsInfo& Info = QuestArtsInfos[i];

		if (DriverDataAcc.GetBladeArtsId(InArtsIndex) != Info.ArtsId or DriverDataAcc.GetBladeArtsLevel(InArtsIndex) < Info.ArtsLevel)
		{
			continue;
		}

		if (Info.QuestId != 0 and not GfQuestUtil::IsOrder(GfQuestUtil::MakeHandle(Info.QuestId)))
		{
			continue;
		}

		if (GfDataFlags::Get(GfFlag8_QuestArtsCount_Start, i + 1) < Info.Count)
		{
			GfDataFlags::Add(GfFlag8_QuestArtsCount_Start, i + 1, 1);

			if (GfDataFlags::Get(GfFlag8_QuestArtsCount_Start, i + 1) >= Info.Count)
			{
				GfDataFlags::Set(GfFlag1_Town_Start, 751 + i, true);
			}
		}
	}
}

void GfGameUtil::AddTrust(uint32 InBladeId, int32 InAmount)
{
	uint32 TrustPoints = mm::Math::Min((int32)GfDataBlade::GetTrustPoint(InBladeId) + InAmount, UINT16_MAX);

	GfDataBlade::SetTrustPoint(InBladeId, TrustPoints);

	if (GfDataBlade::IsAchievementComplete(InBladeId))
	{
		uint32 PrevTrustRank = GfDataBlade::GetTrustRank(InBladeId);
		uint32 NewTrustRank = PrevTrustRank;

		while (mm::Math::IsWithinExc(NewTrustRank, GfTrustRank_S, GfTrustRank_SS))
		{
			if (TrustPoints < FLD_IdeaTable_TrustPoint(NewTrustRank))
			{
				break;
			}

			NewTrustRank++;

			GfDataBlade::SetTrustRank(InBladeId, NewTrustRank);
		}

		if (NewTrustRank > PrevTrustRank)
		{
			uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

			if (not DriverId)
			{
				DriverId = GfDataBlade::GetCreatorDriverId(InBladeId);
			}

			if (DriverId)
			{
				GfSmallComPopup::CreateAffinity(InBladeId, DriverId, NewTrustRank);
			}
		}
	}

	GfQuestManager::CheckTaskAll();
}

void GfGameUtil::AddTrustPointByLastKizunaTalk()
{
	static const uint32 DriverIds[] =
	{
		GfDriverId_Rex,
		GfDriverId_Nia,
		GfDriverId_Melef,
		GfDriverId_Sieg,
	};

	static const uint32 ExtraBladeIds[] =
	{
		GfBladeId_Homura,
		GfBladeId_Hikari,
		GfBladeId_Nia,
		GfBladeId_HanaJS,
		GfBladeId_HanaJK,
		GfBladeId_HanaJD,
	};

	GfBladeIdList BladeIds;

	for (uint32 DriverId : DriverIds)
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			uint32 BladeId = GfDataDriver::GetBladeId(DriverId, i);

			if (BladeId and not GfDataBlade::IsDummyBlade(BladeId) and not BladeIds.Contains(BladeId))
			{
				BladeIds.Add(BladeId);
			}
		}
	}

	for (uint32 BladeId : ExtraBladeIds)
	{
		if (not BladeIds.Contains(BladeId))
		{
			BladeIds.Add(BladeId);
		}
	}

	for (uint32 BladeId : BladeIds)
	{
		AddTrust(BladeId, 300);
	}
}

void GfGameUtil::AddTrustRankForKizunaRing(uint32 InBladeId)
{
	uint32 TrustRank = GfDataBlade::GetTrustRank(InBladeId);

	if (TrustRank < GfTrustRank_S)
	{
		GfDataBlade::SetTrustRank(InBladeId, TrustRank + 1);

		uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

		if (not DriverId)
		{
			DriverId = GfDataBlade::GetCreatorDriverId(InBladeId);
		}

		if (DriverId)
		{
			GfSmallComPopup::CreateAffinity(InBladeId, DriverId, TrustRank + 1);
		}
	}
}

void GfGameUtil::AddWeaponPoint(uint32 InDriverId, uint32 InWeaponTypeId, int32 InAmount)
{
	if (not InDriverId)
	{
		InDriverId = GfObjUtil::GetId(GfGameManager::GetPartyLeader());

		if (not InDriverId)
		{
			return;
		}
	}

	if (GfDataDriver::IsScenarioMask(InDriverId))
	{
		return;
	}

	if (not InWeaponTypeId)
	{
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, InDriverId);

		if (uint32 BladeId = GfMomoManager::GetCurrentBladeId(DriverDataAcc.GetBladeId()))
		{
			InWeaponTypeId = GfDataBlade::GetWeaponTypeId(BladeId);
		}
	}

	GfDataDriver::AddWeaponPoint(InDriverId, InWeaponTypeId, InAmount);
}

uint32 GfGameUtil::GetFieldSkillLevelSum(uint32 InFieldSkillId)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListForFieldSkill(BladeIds);

	uint32 LevelSum = 0;

	for (uint32 BladeId : BladeIds)
	{
		if (BladeId == GfBladeId_Kubira_Powered and InFieldSkillId == GfFieldSkillId_Kubira)
		{
			LevelSum += 5;
		}
		else
		{
			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

			for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
			{
				if (BladeDataAcc.GetBladeFieldSkillId(i) == InFieldSkillId)
				{
					LevelSum += BladeDataAcc.GetBladeFieldSkillLevel(i);

					break;
				}
			}
		}
	}

	return LevelSum;
}

void GfGameUtil::FindBladeSkillList(mm::InlineVector<GfMenuFieldSkillBladeSkillInfo, 30>& OutBladeSkillInfos, uint32 InFieldSkillId, uint32 InRequiredLevel)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListForFieldSkill(BladeIds);

	uint32 SortBeginIndex = OutBladeSkillInfos.GetSize();

	for (uint32 BladeId : BladeIds)
	{
		if (BladeId == GfBladeId_Kubira_Powered and InFieldSkillId == GfFieldSkillId_Kubira)
		{
			GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = OutBladeSkillInfos.Add();

			BladeSkillInfo.BladeId = BladeId;
			BladeSkillInfo.FieldSkillId = InFieldSkillId;
			BladeSkillInfo.FieldSkillLevel = 5;
		}
		else
		{
			GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);

			for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
			{
				if (BladeDataAcc.GetBladeFieldSkillId(i) == InFieldSkillId)
				{
					if (uint8 FieldSkillLevel = BladeDataAcc.GetBladeFieldSkillLevel(i))
					{
						GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = OutBladeSkillInfos.Add();

						BladeSkillInfo.BladeId = BladeId;
						BladeSkillInfo.FieldSkillId = InFieldSkillId;
						BladeSkillInfo.FieldSkillLevel = FieldSkillLevel;

						break;
					}
				}
			}
		}
	}

	uint32 SortEndIndex = OutBladeSkillInfos.GetSize();

	mm::Algo::Sort(OutBladeSkillInfos.GetData() + SortBeginIndex, OutBladeSkillInfos.GetData() + SortEndIndex, [](const GfMenuFieldSkillBladeSkillInfo& IterBladeSkillInfo1, const GfMenuFieldSkillBladeSkillInfo& IterBladeSkillInfo2)
	{
		return IterBladeSkillInfo1.FieldSkillLevel > IterBladeSkillInfo2.FieldSkillLevel;
	});

	if (InRequiredLevel)
	{
		uint32 CurLevel = 0;

		for (uint32 i = SortBeginIndex; i < SortEndIndex; ++i)
		{
			if (CurLevel >= InRequiredLevel)
			{
				OutBladeSkillInfos.RemoveAt(i);

				i--;
				SortEndIndex--;
			}
			else
			{
				CurLevel += OutBladeSkillInfos[i].FieldSkillLevel;
			}
		}
	}
}

bool GfGameUtil::EvalFieldSkillSum(uint32 InFieldSkillSettingId)
{
	uint32 FieldSkillId1 = FLD_FieldSkillSetting_FieldSkillID1(InFieldSkillSettingId);
	uint32 FieldSkillLevel1 = FLD_FieldSkillSetting_FieldSkillLevel1(InFieldSkillSettingId);
	uint32 FieldSkillId2 = FLD_FieldSkillSetting_FieldSkillID2(InFieldSkillSettingId);
	uint32 FieldSkillLevel2 = FLD_FieldSkillSetting_FieldSkillLevel2(InFieldSkillSettingId);

	bool bPass = true;

	if (FieldSkillId1 and GetFieldSkillLevelSum(FieldSkillId1) < FieldSkillLevel1)
	{
		bPass = false;
	}
	else if (FieldSkillId2 and GetFieldSkillLevelSum(FieldSkillId2) < FieldSkillLevel2)
	{
		bPass = false;
	}

	GfDataFieldSkill::SetSettingAccessed(InFieldSkillSettingId);

	if (bPass)
	{
		GfDataFieldSkill::SetSettingComplete(InFieldSkillSettingId);
	}

	GfMenuFieldSkillParams FieldSkillParams;

	FieldSkillParams.bTotal = true;
	FieldSkillParams.bFailed = not bPass;

	if (FieldSkillId1)
	{
		FindBladeSkillList(FieldSkillParams.BladeSkills, FieldSkillId1, FieldSkillLevel1);
	}

	if (FieldSkillId2)
	{
		FindBladeSkillList(FieldSkillParams.BladeSkills, FieldSkillId2, FieldSkillLevel2);
	}

	FieldSkillParams.FieldSkillSettingId = InFieldSkillSettingId;

	if (FieldSkillId1)
	{
		GfMenuFieldSkillSkillInfo& SkillInfo = FieldSkillParams.RequiredSkills.Add();

		SkillInfo.FieldSkillId = FieldSkillId1;
		SkillInfo.FieldSkillLevel = FieldSkillLevel1;
	}

	if (FieldSkillId2)
	{
		GfMenuFieldSkillSkillInfo& SkillInfo = FieldSkillParams.RequiredSkills.Add();

		SkillInfo.FieldSkillId = FieldSkillId2;
		SkillInfo.FieldSkillLevel = FieldSkillLevel2;
	}

	GfMenuFieldSkill::Start(FieldSkillParams);

	if (bPass)
	{
		GfSmallComFieldSkill::Create(FieldSkillId1);
		GfSmallComFieldSkill::Create(FieldSkillId2);
	}

	return bPass;
}

bool GfGameUtil::IsBladeInVillage(uint32 InBladeId)
{
	if (mm::OneOf(InBladeId, GfBladeId_Homura, GfBladeId_Hikari, GfBladeId_Pneuma))
	{
		return false;
	}

	if (GfDataHana::IsValid(InBladeId))
	{
		return false;
	}

	if (GfDataBlade::IsActivateUnuse(InBladeId))
	{
		return false;
	}

	if (GfDataBlade::IsUnselect(InBladeId))
	{
		return false;
	}

	if (GfDataBlade::GetDriverId(InBladeId))
	{
		return false;
	}

	if (GfMomoManager::IsMomo(InBladeId))
	{
		if (GfDataBlade::IsActivateParty(GfBladeId_Momo) or GfDataBlade::IsActivateParty(GfBladeId_MomoImaginary))
		{
			return false;
		}

		if (GfDataBlade::IsDisableMomo(InBladeId))
		{
			return false;
		}
	}

	return true;
}

bool GfGameUtil::ExecBladeReleaseAddRewardItem(mm::InlineVector<uint32, 32>& OutItemIds, uint32 InBladeId)
{
	if (InBladeId == GfBladeId_Satahiko)
	{
		return false;
	}

	uint32 Rank = GfDataBlade::GetRank(InBladeId);
	uint32 RewardIndex = 0;

	if (GfDataBlade::IsAchievementComplete(InBladeId))
	{
		RewardIndex = GF_BLADE_ACHIEV_LEVEL_MAX + 1;
	}
	else if (GfDataBlade::GetKizunaRingCompleteCount(InBladeId) != 0)
	{
		RewardIndex = GfDataBlade::GetAchievementReleaseLevel(InBladeId, GfBladeAchievementLine_Key);
	}

	uint32 Reward = BLD_ReleaceReward_Releace(Rank, RewardIndex);

	if (Reward == GfPreciousItemId_BladeOwnerChange)
	{
		OutItemIds.Add(GfPreciousItemId_BladeOwnerChange);
	}
	else
	{
		uint32 IdeaBoosterCount = (Reward + 1) / 2;
		uint32 RandomBoosterCount = Reward - IdeaBoosterCount;
		GfIdea Idea = GfDataIdea::GetAttributeIdea(GfDataBlade::GetAttribute(InBladeId));
		uint32 IdeaBoosterId = 0;

		for (uint32 IterBoosterId : ITM_BoosterList)
		{
			if (ITM_BoosterList_Category(IterBoosterId) == Idea)
			{
				IdeaBoosterId = IterBoosterId;

				break;
			}
		}

		for (uint32 i = 0; i < IdeaBoosterCount; ++i)
		{
			OutItemIds.Add(IdeaBoosterId);
		}

		for (uint32 i = 0; i < RandomBoosterCount; ++i)
		{
			GfIdea RandomIdea = (GfIdea)mm::ThreadRand::Int(GfIdea_Bravery, GfIdea_Justice);

			for (uint32 IterBoosterId : ITM_BoosterList)
			{
				if (ITM_BoosterList_Category(IterBoosterId) == RandomIdea)
				{
					OutItemIds.Add(IterBoosterId);

					break;
				}
			}
		}
	}

	uint32 Money = 0;

	for (uint32 i = 0; i < OutItemIds.GetSize(); ++i)
	{
		uint32 ItemId = OutItemIds[i];

		if (GfItemUtil::IsEnableAddItemBox(ItemId, 1))
		{
			GfItemUtil::AddItemBox(ItemId, 1);
		}
		else
		{
			Money += GfItemUtil::GetPrice(ItemId, 0).Sell;

			OutItemIds.RemoveAt(i);

			i--;
		}
	}

	if (Money != 0)
	{
		GfSmallComAddMoney::Create(Money);
	}

	return not OutItemIds.IsEmpty();
}

void GfGameUtil::SetBladeAchievementReleaseLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	InLevel = mm::Math::Min(InLevel, GF_BLADE_ACHIEV_LEVEL_MAX);

	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	if (GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex))
	{
		if (GfDataBlade::SetAchievementReleaseLevel(InBladeId, InLine, InLevel))
		{
			if (uint32 AchievementId = GfDataBlade::GetAchievementId(InBladeId, InLine, InLevel))
			{
				GfIdea Idea = (GfIdea)FLD_AchievementList_IdeaCategory(AchievementId);
				uint32 Amount = FLD_AchievementList_IdeaValue(AchievementId);

				GfSmallComAddIdea::Create(Idea, Amount);
			}
		}
	}
}

bool GfGameUtil::SetupSaveAchievementPopup(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	if (not GfDataBlade::IsActivateUnuse(InBladeId) and not GfDataBlade::IsUnselect(InBladeId))
	{
		uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

		if (not DriverId or not GfDataDriver::IsActivateUnuse(DriverId))
		{
			return false;
		}
	}

	GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.SaveAchievementPopupCount; ++i)
	{
		const GfSaveAchievementPopupData& PopupData = GameData.SaveAchievementPopups[i];

		if (PopupData.BladeId == InBladeId and PopupData.Line == InLine and PopupData.Level == InLevel)
		{
			return true;
		}
	}

	if (GameData.SaveAchievementPopupCount < mm::CountOf(GameData.SaveAchievementPopups))
	{
		GfSaveAchievementPopupData& PopupData = GameData.SaveAchievementPopups[GameData.SaveAchievementPopupCount];

		PopupData.BladeId = InBladeId;
		PopupData.Line = InLine;
		PopupData.Level = InLevel;

		GameData.SaveAchievementPopupCount++;
	}

	return true;
}

void GfGameUtil::ExecSaveAchievementPopup(uint32 InBladeId)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GameData.SaveAchievementPopupCount; ++i)
	{
		GfSaveAchievementPopupData PopupData = GameData.SaveAchievementPopups[i];

		if (PopupData.BladeId != InBladeId)
		{
			continue;
		}

		if (not GfSmallComPopup::CreateAchievement(InBladeId, PopupData.Line, PopupData.Level))
		{
			continue;
		}

		GameData.SaveAchievementPopups[i] = GameData.SaveAchievementPopups[GameData.SaveAchievementPopupCount - 1];
		GameData.SaveAchievementPopupCount--;

		i--;
	}
}

void GfGameUtil::ExecDriverArtsLevelUp(uint32 InDriverId, uint32 InArtsId, uint32 InLevel)
{
	if (GfDataDriver::IsScenarioMask(InDriverId))
	{
		return;
	}

	uint32 WeaponTypeId = GfDataDriverArts::GetWeaponTypeId(InArtsId);
	uint32 CurLevel = GfDataDriver::GetArtsLevel(InDriverId, InArtsId);

	while (CurLevel < InLevel and CurLevel < GF_DRIVER_ARTS_LEVEL_MAX)
	{
		uint32 WeaponPoint = GfDataDriver::GetWeaponPoint(InDriverId, WeaponTypeId);
		uint32 NeedWeaponPoint = GfDataDriverArts::GetLevelupWeaponPoint(InArtsId, CurLevel);

		if (WeaponPoint < NeedWeaponPoint)
		{
			break;
		}

		GfDataDriver::SetArtsLevel(InDriverId, InArtsId, CurLevel + 1);
		GfDataDriver::AddWeaponPoint(InDriverId, WeaponTypeId, mm::Math::Neg(NeedWeaponPoint));

		CurLevel = GfDataDriver::GetArtsLevel(InDriverId, InArtsId);
	}
}

void GfGameUtil::ExecDriverSkillLevelUp(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	uint32 CurLevel = GfDataDriver::GetKizunaRingLevel(InDriverId, InLine, InRound);

	if (CurLevel >= GF_DRIVER_SKILL_LEVEL_MAX)
	{
		return;
	}

	if (InLevel != CurLevel + 1)
	{
		return;
	}

	if (not GfDataDriver::IsKizunaRingLevelUnlock(InDriverId, InLevel, InRound))
	{
		return;
	}

	uint32 SkillPoint = GfDataDriver::GetSkillPoint(InDriverId);
	uint32 SkillPointCost = GfDataDriverSkill::GetSkillPointCost(InDriverId, InLine, InLevel, InRound);

	if (SkillPoint < SkillPointCost)
	{
		return;
	}

	GfDataDriver::AddSkillPoint(InDriverId, mm::Math::Neg(SkillPointCost));
	GfDataDriver::SetKizunaRingLevel(InDriverId, InLine, InLevel, InRound);
}

const char* GfGameUtil::GetAttributeName(GfAttribute InAttribute)
{
	switch (InAttribute)
	{
		case GfAttribute_None:
			return "none";
		case GfAttribute_Fire:
			return "fire";
		case GfAttribute_Water:
			return "water";
		case GfAttribute_Wind:
			return "wind";
		case GfAttribute_Earth:
			return "earth";
		case GfAttribute_Volt:
			return "volt";
		case GfAttribute_Ice:
			return "ice";
		case GfAttribute_Light:
			return "light";
		case GfAttribute_Dark:
			return "dark";
	}

	return nullptr;
}

uint32 GfGameUtil::GetTrustRank(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 1;
	}

	uint32 TrustRank = GfDataBlade::GetTrustRank(InBladeId);
	uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(InBladeId);
	uint32 DriverId = GfDataBlade::GetDriverId(InBladeId);

	if (not DriverId)
	{
		DriverId = CreatorDriverId;
	}

	if (TrustRank > GfTrustRank_S and TrustRank < GfTrustRank_SS)
	{
		TrustRank = GfTrustRank_S;
	}

	if (not CreatorDriverId or CreatorDriverId != DriverId)
	{
		if (TrustRank > 1)
		{
			TrustRank--;
		}
	}

	return TrustRank;
}

uint32 GfGameUtil::GetKizunaLinkId(uint32 InBladeId)
{
	uint32 SetId = GfDataBlade::GetBladeData(InBladeId).KizunaLinkSetId;
	uint32 ChangeType = BTL_Bl_KizunaLinkSet_LinkChType(SetId);
	uint32 ChangeValue = BTL_Bl_KizunaLinkSet_LinkChNum(SetId);

	if (ChangeType == 0)
	{
		return BTL_Bl_KizunaLinkSet_KizunaLink1(SetId);
	}
	else if (ChangeType == 1)
	{
		if (GfGameUtil::GetTrustRank(InBladeId) < ChangeValue)
		{
			return BTL_Bl_KizunaLinkSet_KizunaLink1(SetId);
		}
		else
		{
			return BTL_Bl_KizunaLinkSet_KizunaLink2(SetId);
		}
	}
	else if (ChangeType == 2)
	{
		if (not GfGameCondition::IsCondition(ChangeValue))
		{
			return BTL_Bl_KizunaLinkSet_KizunaLink1(SetId);
		}
		else
		{
			return BTL_Bl_KizunaLinkSet_KizunaLink2(SetId);
		}
	}

	return 0;
}

bool GfGameUtil::IsTutorialFlag(uint32 InTutorialId)
{
	return GfDataFlags::Get(GfFlag1_TutorialSeen, InTutorialId - MNU_Tutorial->GetFirstRowId());
}

void GfGameUtil::SetTutorialFlag(uint32 InTutorialId, bool bInEnable)
{
	GfDataFlags::Set(GfFlag1_TutorialSeen, InTutorialId - MNU_Tutorial->GetFirstRowId(), bInEnable);
}

void GfGameUtil::ApplyClearTimeForArena(uint32 InClearTime)
{
	GfGameArena::GetBattle().SetupClearTime(InClearTime);
}

uint32 GfGameUtil::GetActiveAntiBladeAreaId()
{
	return GfFieldGimmick::GetActiveAntiBladeAreaId();
}

bool GfGameUtil::EnterPlayerBattle(bool bInIdle, GfObjHandle InTargetObjHandle, bool bInAutoTarget)
{
	GfObjHandle ControlMoverObjHandle = GfGameManager::GetControlMover();

	if (not ControlMoverObjHandle)
	{
		return false;
	}

	GfObjAcc ControlMoverObjAcc(ControlMoverObjHandle);

	if (ControlMoverObjAcc.IsBattle())
	{
		return true;
	}

	GfObjHandle TargetObjHandle = InTargetObjHandle;

	if (not TargetObjHandle)
	{
		GfObjAcc TargetObjAcc(ControlMoverObjAcc.GetTarget());

		if (TargetObjAcc.GetType() != GfObjType_Enemy)
		{
			if (not bInAutoTarget)
			{
				return false;
			}

			GfObjAcc LeaderObjAcc(GfGameParty::GetLeader());

			if (not LeaderObjAcc)
			{
				return false;
			}

			float BestDistanceSqr = 10000.0f;

			for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
			{
				GfObjAcc EnemyObjAcc(ObjHandle);

				if (not EnemyObjAcc)
				{
					continue;
				}

				const mm::Vec3& LeaderPosition = LeaderObjAcc.GetWorldTransform().Position;
				const mm::Vec3& EnemyPosition = EnemyObjAcc.GetWorldTransform().Position;
				float DistanceSqr = mm::Vec3::DistanceSqrXZ(LeaderPosition, EnemyPosition);

				if (DistanceSqr <= BestDistanceSqr and LeaderPosition.Y - EnemyPosition.Y <= 2.0f)
				{
					TargetObjHandle = ObjHandle;
					BestDistanceSqr = DistanceSqr;
				}
			}

			if (not TargetObjHandle)
			{
				return false;
			}
		}
	}

	if (TargetObjHandle)
	{
		GfMsgGameChangeTarget ChangeTargetMsg;

		ChangeTargetMsg.ObjHandle = TargetObjHandle;

		ControlMoverObjAcc.GetObj()->ReceiveMessage(ChangeTargetMsg);
	}

	GfMsgPcBattleStart BattleStartMsg;

	BattleStartMsg.Condition = bInIdle ? GfPcBattleStartCondition_Idle : GfPcBattleStartCondition_DrawWeapon;

	ControlMoverObjAcc.GetObj()->ReceiveMessage(BattleStartMsg);

	GfGameScene::SetForceBattleTime(3.0f);

	return true;
}

void GfGameUtil::LevelupEnemy(GfObjHandle InObjHandle, uint32 InLevel)
{
	GfDataObjAcc DataAcc(InObjHandle);
	GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle);

	if (not ObjSetup)
	{
		return;
	}

	uint32 Level = mm::Math::Min(DataAcc.GetLevel() + InLevel, CHR_EnParamTable->GetLastRowId());

	GfDataEnemy::SetupGameParamForLevel(*ObjSetup->EnemyData, Level);

	GfMsgObjMaxHp MaxHpMsg;

	MaxHpMsg.HpMax = DataAcc.GetHpMax();

	GfObjUtil::GetObj(InObjHandle)->ReceiveMessage(MaxHpMsg);

	uint32 HpMax = DataAcc.GetHpMax();
	uint32 Hp = DataAcc.GetHp();

	if (HpMax > Hp)
	{
		GfMsgObjHealHp HealHpMsg;

		HealHpMsg.Type = GfHealType_Auto;
		HealHpMsg.HpHeal = HpMax - Hp;

		GfObjUtil::GetObj(InObjHandle)->ReceiveMessage(HealHpMsg);
	}

	RefreshEnemyHp(InObjHandle);
}

void GfGameUtil::RefreshEnemyHp(GfObjHandle InObjHandle)
{
	GfDataObjAcc DataAcc(InObjHandle);

	if (DataAcc.GetType() != GfObjType_Enemy)
	{
		return;
	}

	GfObjSetupEnemy* ObjSetup = mm::RTTI::Cast<GfObjSetupEnemy>(GfObjManager::GetObjInfo(InObjHandle)->Setup);
	GfEnemyData* EnemyData = ObjSetup->EnemyData;
	float NewHpMax = CHR_EnParamTable_HpMaxBase(DataAcc.GetLevel());

	NewHpMax *= GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_EnemyHpMax) / 100.0f;
	NewHpMax *= EnemyData->HpMaxRev / 1000.0f;

	EnemyData->HpMax = mm::Math::Ceil(NewHpMax);

	GfObj* Obj = GfObjUtil::GetObj(InObjHandle);

	if (not Obj)
	{
		return;
	}

	GfComProperty* PropertyComponent = Obj->GetPropertyComponent();

	if (not PropertyComponent)
	{
		return;
	}

	GfStatusProperty* StatusProperty = PropertyComponent->GetStatusProperty();

	if (not StatusProperty)
	{
		return;
	}

	uint32 HpMax = DataAcc.GetHpMax();
	uint32 Hp = HpMax;
	uint32 PrevHpMax = StatusProperty->HpMax;
	uint32 PrevHp = StatusProperty->Hp;
	float PrevHpRate;

	if (PrevHpMax > 0)
	{
		PrevHpRate = mm::Math::FDiv(PrevHp, PrevHpMax);
	}
	else
	{
		PrevHpRate = 1.0f;
	}

	if (PrevHp != PrevHpMax)
	{
		Hp = mm::Math::Min(mm::Math::Ceil(PrevHpRate * HpMax), HpMax);

		if (Hp == 0 and PrevHp != 0)
		{
			Hp = 1;
		}
	}

	StatusProperty->InitialHpMax = HpMax;
	StatusProperty->HpMax = HpMax;
	StatusProperty->Hp = Hp;

	if (GfObjSetupEnemy* EnemyObjSetup = GfObjUtil::GetSetupEnemy(InObjHandle))
	{
		if (EnemyObjSetup->SavedHp)
		{
			float SavedHp = EnemyObjSetup->SavedHp;

			if (GfGameManager::GetBattleDifficulty() == GfGameDifficulty_Easy)
			{
				SavedHp *= mm::Math::FDiv(HpMax, PrevHpMax);
			}

			EnemyObjSetup->SavedHp = mm::Math::Clamp(mm::Math::Ceil(SavedHp), 1, StatusProperty->HpMax);
		}
	}
}

bool GfGameUtil::CheckNanakooriCompleteMission(uint32 InMissionId, GfMercenariesMissionState InState)
{
	if (InState != GfMercenariesMissionState_Complete or GfDataNanakoori::IsMissionComplete(InMissionId))
	{
		return false;
	}

	GfDataNanakoori::SetMissionComplete(InMissionId);

	return true;
}

bool GfGameUtil::CalcNanakooriLevelAndFan()
{
	GfDataNanakoori::SetVocalLevel(GfDataNanakoori::GetLevelForNanakoori(GfItemUtil::GetBoxItemCount(GfDataNanakoori::GetItemForVocalLevelUp())));
	GfDataNanakoori::SetVisualLevel(GfDataNanakoori::GetLevelForNanakoori(GfItemUtil::GetBoxItemCount(GfDataNanakoori::GetItemForVisualLevelUp())));
	GfDataNanakoori::SetSoulLevel(GfDataNanakoori::GetLevelForNanakoori(GfItemUtil::GetBoxItemCount(GfDataNanakoori::GetItemForSoulLevelUp())));

	uint32 Level = GfDataNanakoori::GetSoulLevel() + GfDataNanakoori::GetVisualLevel() + GfDataNanakoori::GetVocalLevel();
	uint32 MissionScore = (GfDataNanakoori::GetClearMissionForLive() * 12) + (GfDataNanakoori::GetClearMissionForSpecial() * 16) + (GfDataNanakoori::GetClearMissionForLesson() * 3);

	return GfDataNanakoori::SetFan(MissionScore * Level);
}
