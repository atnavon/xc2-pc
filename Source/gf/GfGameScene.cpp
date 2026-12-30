#include "GfGameScene.h"

#include "GfAppendHandles.h"
#include "GfAppendWire.h"
#include "GfArenaUtil.h"
#include "GfArtsMovie.h"
#include "GfAssetManager.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_ITM_CrystalList.h"
#include "GfBdat_ITM_Outfit.h"
#include "GfBdat_MNU_Tutorial.h"
#include "GfChainAttack.h"
#include "GfComAsm.h"
#include "GfComCollider.h"
#include "GfComPropertyPc.h"
#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataDevelop.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataFlags.h"
#include "GfDataItem.h"
#include "GfDataMercenaries.h"
#include "GfDataNanakoori.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataQuest.h"
#include "GfDataShop.h"
#include "GfDataUtil.h"
#include "GfEquipUtil.h"
#include "GfEventManager.h"
#include "GfFieldBgm.h"
#include "GfFieldMapSe.h"
#include "GfFlags.h"
#include "GfGameArena.h"
#include "GfGameCondition.h"
#include "GfGameEvent.h"
#include "GfGameInsideBattleLock.h"
#include "GfGameLayerPause.h"
#include "GfGameManager.h"
#include "GfGameObjManager.h"
#include "GfGameParty.h"
#include "GfGameRide.h"
#include "GfGameSave.h"
#include "GfGameState.h"
#include "GfGameTarget.h"
#include "GfGameUtil.h"
#include "GfGameUtilPouch.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfMapManager.h"
#include "GfMenuCommon.h"
#include "GfMenuFullscreen.h"
#include "GfMenuObjExpGet.h"
#include "GfMessage.h"
#include "GfMomoManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjManager.h"
#include "GfObjPropertyPc.h"
#include "GfObjSetup.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfPlayComEventFade.h"
#include "GfPlayComGimmickTutorial.h"
#include "GfPlayComMenuPrecious.h"
#include "GfPlayComQuestComplete.h"
#include "GfPlayComResetBlade.h"
#include "GfPlayComWaitBattleEnd.h"
#include "GfPlayFactory.h"
#include "GfQuestManager.h"
#include "GfQuestTarget.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSequentialPlay.h"
#include "GfSlowAttack.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComBladeChangeParticle.h"
#include "GfSmallComCurrentBlade.h"
#include "GfSmallComDestroyPartyObj.h"
#include "GfSmallComFieldVoice.h"
#include "GfSmallComObjAlpha.h"
#include "GfSmallComObjWarp.h"
#include "GfSmallComPartyChange.h"
#include "GfSmallComPneumaParts.h"
#include "GfSmallComPopup.h"
#include "GfSmallComZone.h"
#include "GfSoundManager.h"
#include "GfTrinityAttack.h"
#include "GfVoiceUtil.h"

#include "bdat/Sheet.h"

#include "btl/Utility.h"

#include "fw/CameraManager.h"
#include "fw/ColiObj.h"
#include "fw/ColiQuery.h"
#include "fw/EffectManager.h"
#include "fw/SoundManager.h"
#include "fw/Transform.h"

void GfGameScene::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdatePartyBattle();
	UpdateMaskMainMenu();
	UpdateGameStarting();
	This->UpdatePlayerStop(This->EventPlayerStop);
	This->UpdatePlayerStop(This->ResetBladePlayerStop);
	This->UpdatePlayerStop(This->ArenaPlayerStop);
	UpdateAfterEvent(InUpdateInfo);
	UpdateControlFreeEvent(InUpdateInfo);
	UpdateParty();

	if (GfTrinityAttack* TrinityAttack = GfTrinityAttack::GetPtr())
	{
		TrinityAttack->Update(InUpdateInfo);
	}

	GfSlowAttack::Update(InUpdateInfo);

	UpdateBladeChangeForRide();
	UpdateBladeChangeForBattle();
	UpdateBladeChangeForField(InUpdateInfo);
	UpdateBladeCondModel();
	UpdateColiPrio();
	UpdateAutoHeal(InUpdateInfo);
	UpdateHpOverMax();
	UpdatePouch(InUpdateInfo);
	UpdateListeningPoint();
	UpdateQuestTaskLog();
	UpdateForceBattle(InUpdateInfo);
	UpdateMoveAchievement(InUpdateInfo);
	UpdateForceEventBgm(InUpdateInfo);
	UpdateAutoFlag();
	UpdateHikariLv4Room();
	UpdateBattlePneuma();
	UpdatePartyObjExecUpdate();
	UpdateStopEnemyAttack(InUpdateInfo);
	UpdatePlayerStop();
	UpdateCoreCrystalPopup();
	UpdateEnableSavePos();
	UpdateExtraControlForHanaJS();
	UpdatePartyMover();
	UpdateRideRequest();
	UpdateSepia();
	UpdateEnemySavedHp();
	UpdateQuestFollow();
	UpdatePortalFade();
	UpdateShinChallengeSpeedRate();
	UpdateCollectKizunaRingWithCondition();
}

void GfGameScene::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateDriverAppendWire(InUpdateInfo);
	UpdateFullscreenMenuAfter(InUpdateInfo);
}

void GfGameScene::Clear()
{
	for (uint32 i = 0; i < mm::CountOf(This->OwnerBonus.Values); ++i)
	{
		This->OwnerBonus.Values[i] = 0;
	}

	This->bUpdateOwnerBonus = false;
	This->TaskLogQuestHandle = GfQuestHandle();
	This->DeadType = GfDeadType_None;
	This->bForceBossBattleBgm = false;
	This->ForceEventBgmRemaining = 0.0f;
	This->bForcePlayerTalk = false;
	This->bGimmickCameraPause = false;
	This->ControlFreeElapsed = 0.0f;
	This->AfterEventElapsed = 0.0f;
	This->bGameStarting = true;
	This->bHikariSpAttackRoomClear = false;
	This->bBattlePneuma = false;
	This->bStopMainMenuOpenForGmk = false;
	This->bMaskMainMenu = false;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PartyBattleFrameCounter[i] = 0;
	}

	This->bEnableCollisionVelocity = true;
	This->ListeningPoint = mm::Vec3::Zero;
	This->ListeningPointOverride = mm::Vec3::Zero;
	This->bPlayEvent = false;
	This->bRideRequest = false;
	This->PreciousMenuClearFrameCounter = 0;

	This->bBattleEventForBgm = false;
	This->bRexCrystalDisp = false;
	This->bHomuraCrystalDisp = false;
	This->bDisableJumpForRide = false;
	This->bControlFree = false;
	This->OrderQuestFollowIndex = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PartyMoverObjHandles[i] = GfObjHandle();
	}

	DestroySepiaFilter();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PlayerStateInfos[i] = GfGameScenePlayerStateInfo();
		This->bPartyMemberBattle[i] = false;
	}
}

void GfGameScene::SetupGame()
{
	This->bUpdateOwnerBonus = true;
	This->bForceBossBattleBgm = false;
	This->ForceEventBgmRemaining = 0.0f;
	This->bForcePlayerTalk = false;
	This->bGimmickCameraPause = false;
	This->bCheckNanakooriQuest = true;
	This->bStopMainMenuOpenForGmk = false;
	This->bMaskMainMenu = false;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PartyBattleFrameCounter[i] = 0;
	}

	This->bEnableCollisionVelocity = true;
	This->ListeningPoint = mm::Vec3::Zero;
	This->ListeningPointOverride = mm::Vec3::Zero;
	This->bListeningPointOverride = false;
	This->bRideRequest = false;
	This->bDisableJumpForRide = false;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PartyMoverObjHandles[i] = GfObjHandle();
	}

	DestroySepiaFilter();

	This->bPlayEvent = false;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PlayerStateInfos[i] = GfGameScenePlayerStateInfo();
		This->bPartyMemberBattle[i] = false;
	}

	This->PlayerStopBitmap = GfGameScenePlayerStopBitmap();

	GfDataEnemy::SetupNamedDefeatCount();
}

void GfGameScene::UpdateParams()
{
	UpdateOwnerBonus();
	UpdateMaxHp();
	UpdatePlayerState();
}

void GfGameScene::Event_OpenMainMenu()
{
	if (GfDataFlags::Get(GfFlag16_Scenario) >= GF_SCENARIO(8, 3) and not GfDataFlags::Get(GfFlag1_LandmarkFound_Start, 1801))
	{
		GfDataFlags::Set(GfFlag1_LandmarkFound_Start, 1801, true);
	}
}

void GfGameScene::Event_OpenPortal()
{
	if (This->bPortalOpen)
	{
		return;
	}

	This->bPortalOpen = true;

	uint32 LeaderDriverId = GfGameParty::GetDriverId(0);

	if (not LeaderDriverId)
	{
		return;
	}

	GfObjHandle LeaderObjHandle;
	GfObjHandle LeaderEventObjHandle;
	GfObjHandle RexEventObjHandle;

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Driver))
	{
		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(ObjHandle))
		{
			uint32 DriverId = GfObjUtil::GetId(ObjHandle);
			bool bEvent = GfObjUseIsEvent(ObjSetup->Use);

			if (DriverId == LeaderDriverId)
			{
				if (bEvent)
				{
					LeaderEventObjHandle = ObjHandle;
				}
				else
				{
					LeaderObjHandle = ObjHandle;
				}
			}
			else if (bEvent and DriverId == GfDriverId_Rex)
			{
				RexEventObjHandle = ObjHandle;
			}
		}
	}

	GfObjHandle PortalObjHandle = LeaderEventObjHandle ? LeaderEventObjHandle : LeaderObjHandle;

	if (RexEventObjHandle)
	{
		PortalObjHandle = RexEventObjHandle;
	}

	if (PortalObjHandle)
	{
		GfSmallComBladeChangeParticle::CreatePortalEvent(PortalObjHandle, 2.0f);
		GfSmallComObjAlpha::CreateEventPause(PortalObjHandle, 2.5f, 0.0f);
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (i > 0)
		{
			if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
			{
				GfSmallComBladeChangeParticle::CreatePortalEvent(DriverObjHandle, 2.0f);
				GfSmallComObjAlpha::CreateEventPause(DriverObjHandle, 2.5f, 0.0f);
			}
		}

		if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i))
		{
			GfSmallComBladeChangeParticle::CreatePortalEvent(BladeObjHandle, 2.0f);
			GfSmallComObjAlpha::CreateEventPause(BladeObjHandle, 2.5f, 0.0f);
		}
	}
}

void GfGameScene::Event_ChangeGameDifficulty()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfGameUtil::RefreshEnemyHp(ObjHandle);
	}
}

void GfGameScene::Event_Buy(uint32 InItemId, uint32 InCount, uint32 InShopId)
{
	if (InShopId == GfShopId_TutorialDeeds and not GfDataFlags::Get(GfFlag1_TutorialDeedsAvailable))
	{
		if (GfDataShop::GetPrivilegeItem(InShopId))
		{
			GfDataFlags::Set(GfFlag1_TutorialDeedsAvailable, true);
		}
	}
}

void GfGameScene::Event_HikariCurrent(bool bInEnable)
{
	if (GfDataBlade::GetDriverId(GfBladeId_Homura) != GfDriverId_Rex)
	{
		return;
	}

	if (GfDataBlade::GetDriverId(GfBladeId_Hikari) != GfDriverId_Rex)
	{
		return;
	}

	uint32 FromBladeId;
	uint32 ToBladeId;

	if (GfDataBlade::IsHikariCurrent())
	{
		FromBladeId = GfBladeId_Homura;
		ToBladeId = GfBladeId_Hikari;
	}
	else
	{
		FromBladeId = GfBladeId_Hikari;
		ToBladeId = GfBladeId_Homura;
	}

	if (GfDataDriver::GetBladeId(GfDriverId_Rex, NO_INDEX) != FromBladeId)
	{
		return;
	}

	uint32 BladeSlot = GfDataDriver::GetBladeSlot(GfDriverId_Rex, ToBladeId);
	GfObjHandle RexObjHandle = GfGameParty::GetHandleDriverById(GfDriverId_Rex);

	if (GfObjUtil::IsValid(RexObjHandle))
	{
		GfGameUtil::SetActiveBladeSlot(RexObjHandle, BladeSlot);

		GfPartySetupParams PartySetupParams;

		PartySetupParams.PartyInfo = GfGameParty::GetCurrentPartyInfo();

		GfReqCommand::ReqChangeParty(PartySetupParams);
	}
	else
	{
		GfDataObjAcc RexDataAcc(GfObjType_Driver, GfDriverId_Rex);

		RexDataAcc.SetActiveBladeSlot(BladeSlot);
	}
}

void GfGameScene::Event_ItemAdd(uint32 InItemId, int32 InCount)
{
	if (GfItemUtil::IsPrecious(InItemId))
	{
		UpdateOwnerBonus();
	}

	This->bCheckNanakooriQuest = true;

	uint32 CoreCrystalCount = 0;

	for (uint32 IterCoreCrystalItemId : ITM_CrystalList)
	{
		CoreCrystalCount += GfItemUtil::GetBoxItemCount(IterCoreCrystalItemId);
	}

	GfDataFlags::Set(GfFlag8_CrystalCount, mm::Math::Min(CoreCrystalCount, UINT8_MAX));

	if (InCount > 0)
	{
		uint32 StatsId = 0;

		if (GfDataItem::IsHomuraCookItem(InItemId))
		{
			StatsId = GfStatsId_CookHomura;
		}
		else if (GfDataItem::IsYuuouCookItem(InItemId))
		{
			StatsId = GfStatsId_CookYuuou;
		}
		else if (GfDataItem::IsMusubiCookItem(InItemId))
		{
			StatsId = GfStatsId_CookMusubi;
		}
		else if (GfDataItem::IsMeiCookItem(InItemId))
		{
			StatsId = GfStatsId_CookMei;
		}
		else if (GfDataItem::IsTsukiCookItem(InItemId))
		{
			StatsId = GfStatsId_CookTsuki;
		}

		if (StatsId)
		{
			for (int32 i = 0; i < InCount; ++i)
			{
				GfSmallComAchievement::CreateTotal(StatsId, 1);
			}
		}

		if (ITM_Outfit->IsValidRowId(InItemId) and not GfGameUtil::IsTutorialFlag(GfTutorialId_Outfit))
		{
			if (GfPlayFactory::CreateTutorialScript(MNU_Tutorial_script_file(GfTutorialId_Outfit), MNU_Tutorial_start_id(GfTutorialId_Outfit)))
			{
				GfGameUtil::SetTutorialFlag(GfTutorialId_Outfit, true);
			}
		}
	}

	for (uint32 i = 0; i < GfQuestManager::GetOrderQuestCount(); ++i)
	{
		GfQuestHandle QuestHandle = GfQuestManager::GetOrderQuest(i);

		if (GfDataQuest::GetQuestCategory(QuestHandle) == GfQuestCategory_Blade)
		{
			GfQuestUtil::ApplyNeedFollowQuestTask(QuestHandle);
		}
	}
}

static void ProcessModelChange(GfObjHandle InObjHandle, const char* InResourceName)
{
	if (not GfGameManager::IsFullscreenMenu()
		or GfManager::IsExecModeTitle()
		or GfManager::IsExecModeTheater()
		or not GfMapManager::GetMapId())
	{
		return;
	}

	GfAssetHandle AssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);
	mm::Str64 ResourceFileName = mm::Str64::Format("%s.wimdo", InResourceName);

	if (not GfAssetManager::IsExistResourceName(AssetHandle, ResourceFileName))
	{
		GfPartySetupParams SetupParams;

		SetupParams.PartyInfo = GfGameParty::GetCurrentPartyInfo();
		SetupParams.PositionInfo = GfGameParty::GetCurrentPartyPosition();

		GfReqCommand::ReqChangeParty(SetupParams);
	}
}

void GfGameScene::Event_EquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex)
{
	GfObjHandle ObjHandle = GfGameParty::GetHandleDriverById(InDriverId);
	const char* ResourceName = GfGameUtil::GetDriverModel(InDriverId, false, false);

	ProcessModelChange(ObjHandle, ResourceName);
}

void GfGameScene::Event_EquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex)
{
	GfObjHandle ObjHandle = GfGameParty::GetHandleBladeById(InBladeId);
	const char* ResourceName = GfGameUtil::GetBladeModel(InBladeId, false);

	ProcessModelChange(ObjHandle, ResourceName);
}

void GfGameScene::Event_EquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx)
{
	GfObjHandle ObjHandle = GfGameParty::GetHandleBladeById(InBladeId);
	const char* ResourceName = GfGameUtil::GetBladeModel(InBladeId, false);

	ProcessModelChange(ObjHandle, ResourceName);
}

void GfGameScene::Event_EquipDriverOutfit(uint32 InDriverId)
{
	GfObjHandle ObjHandle = GfGameParty::GetHandleDriverById(InDriverId);
	const char* ResourceName = GfGameUtil::GetDriverModel(InDriverId, false, false);

	ProcessModelChange(ObjHandle, ResourceName);
}

void GfGameScene::Event_EquipBladeOutfit(uint32 InBladeId)
{
	GfObjHandle ObjHandle = GfGameParty::GetHandleBladeById(InBladeId);
	const char* ResourceName = GfGameUtil::GetBladeModel(InBladeId, false);

	ProcessModelChange(ObjHandle, ResourceName);
}

void GfGameScene::Event_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
{
	if (GfGameUtil::CheckNanakooriCompleteMission(InMissionId, InState))
	{
		This->bCheckNanakooriQuest = true;
	}
}

void GfGameScene::Event_DriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel)
{
	if (GfObjHandle ObjHandle = GfGameParty::GetHandleDriverById(InDriverId))
	{
		if (not GfGameManager::IsGameStarting())
		{
			GfMenuObjExpGetOpenParams Params;

			Params.Type = GfMenuObjExpGetType_Levelup;
			Params.Value = InLevel;
			Params.ObjHandle = ObjHandle;

			GfMenuObjExpGet::Open(Params);
		}
	}
}

void GfGameScene::Event_DriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType)
{
	if (InPrevType != GfActivateType_Unuse and InType == GfActivateType_Unuse)
	{
		if (InDriverId == GfDriverId_Shin_Challenge)
		{
			uint32 AccessoryItemId = GfDataDriver::GetAccessoryItemId(InDriverId, 0);

			GfGameUtil::ExecDriverDead(InDriverId);

			if (AccessoryItemId)
			{
				GfItemUtil::DecItemBox(AccessoryItemId, 1);
			}

			GfDataDriver::SetEquipDefaultAccessory(InDriverId, false);
		}
		else if (InDriverId == GfDriverId_Vandamme)
		{
			if (GfGameUtil::IsVandammeDead())
			{
				GfGameUtil::ExecDriverDead(InDriverId);
			}
		}
	}
	else if (InPrevType == GfActivateType_Unuse and InType != GfActivateType_Unuse)
	{
		GfGameUtil::ExecDriverEquipDefaultAccessory(InDriverId);
	}
}

void GfGameScene::Event_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType)
{
	if (InBladeId == GfBladeId_Suzaku
		and InPrevType != GfActivateType_Unuse
		and InType == GfActivateType_Unuse
		and GfDataUtil::GetScenario() == GF_SCENARIO(3, 48))
	{
		uint32 OrbSlotCount = GfDataBlade::GetOrbSlotCount(InBladeId);

		for (uint32 i = 0; i < OrbSlotCount; ++i)
		{
			GfEquipUtil::EquipOrb(InBladeId, i, 0);
		}
	}

	if (InPrevType == GfActivateType_Unuse and InType != GfActivateType_Unuse and not GfDataBlade::IsUnselect(InBladeId))
	{
		GfGameUtil::ExecSaveAchievementPopup(InBladeId);
	}
}

void GfGameScene::Event_BladeUnselect(uint32 InBladeId, bool bInEnable)
{
	if (not bInEnable and not GfDataBlade::IsActivateUnuse(InBladeId))
	{
		GfGameUtil::ExecSaveAchievementPopup(InBladeId);
	}
}

void GfGameScene::Event_GameObjEnter(GfObjHandle InObjHandle)
{
	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Blade:
		{
			EnterExtraControlForHanaJS(InObjHandle);

			uint32 BladeId = GfObjAcc(InObjHandle).GetBladeId();
			GfActivateType ActivateType = GfDataBlade::GetActivateType(BladeId);

			GfEventManager::CallBladeActivate(BladeId, ActivateType, ActivateType);

			break;
		}
		case GfObjType_Npc:
		{
			EnterExtraControlForHanaJS(InObjHandle);

			break;
		}
		case GfObjType_Belonging:
		{
			CreateDriverAppendWire(InObjHandle);

			break;
		}
	}
}

void GfGameScene::Event_GameObjLeave(GfObjHandle InObjHandle)
{
	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
		{
			if (GfObjSetupDriver* ObjSetup = GfObjUtil::GetSetupDriver(InObjHandle))
			{
				if (ObjSetup->PartyIndex != NO_INDEX)
				{
					This->PartyBattleFrameCounter[ObjSetup->PartyIndex] = 0;
				}
			}

			break;
		}
		case GfObjType_Blade:
		case GfObjType_Npc:
		{
			LeaveExtraControlForHanaJS(InObjHandle);

			break;
		}
		case GfObjType_Belonging:
		{
			DestroyDriverAppendWire(InObjHandle);

			break;
		}
	}
}

void GfGameScene::Event_PartyChange()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfGameParty::ResetBattleStartBladeSlot(i);
	}
}

void GfGameScene::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventClear:
		{
			if (not GfManager::IsExecModeTheater())
			{
				GfGameUtil::SetWatchedEvent(InEventId);
			}

			break;
		}
		case GfEventType_EventPlayStart:
			OnPlayEventPlayStart(InEventId);
			break;
		case GfEventType_EventPlayEnd:
			OnPlayEventPlayEnd(InEventId);
			break;
		case GfEventType_EventSequenceStart:
			OnPlayEventSequenceStart(InEventId);
			break;
		case GfEventType_EventSequenceEnd:
			OnPlayEventSequenceEnd(InEventId);
			break;
		case GfEventType_EventStartFrame:
			OnPlayEventStartFrame(InEventId);
			break;
	}
}

void GfGameScene::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpStart:
		{
			for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
			{
				GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

				if (GfObj* DriverObj = GfObjUtil::GetObj(DriverObjHandle))
				{
					GfMsgObjHealHp HealHpMsg;

					HealHpMsg.Type = GfHealType_Full;

					DriverObj->ReceiveMessage(HealHpMsg);
				}
			}

			This->SavePosInfoQueue.Clear();

			break;
		}
		case GfEventType_MapJumpBeforeCreate:
		{
			This->bForceStopBattle = false;

			if (InParams.MapId and InParams.MapId != InParams.PrevMapId)
			{
				This->bForceBossBattleBgm = false;
				This->ForceEventBgmRemaining = 0.0f;
			}

			break;
		}
		case GfEventType_MapJumpEnd:
		{
			GfSmallComZone::Create(InParams.MapId);

			GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Weather, 1.0f, 1.0f);
			GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Bgm, 1.0f, 1.0f);
			GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_EventBgm, 1.0f, 1.0f);
			GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Field, 1.0f, 1.0f);
			GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Gimmick, 1.0f, 1.0f);
			GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Env, 1.0f, 1.0f);

			if (This->bPortalOpen)
			{
				This->bPortalOpen = false;
				This->bPortalFade = true;
			}

			break;
		}
	}
}

void GfGameScene::Event_BattleStart()
{
	GfDataAchievement::ClearTotalCount(GfStatsId_DamageMaxTotal);

	if (This->bForceBossBattleBgm and not GfGameManager::IsExistBossEnemy() and not GfFieldBgm::IsBossBgmCopy())
	{
		This->bForceBossBattleBgm = false;
	}

	This->ForceEventBgmRemaining = 0.0f;
}

void GfGameScene::Event_BattleEnd()
{
	if (not GfGameManager::IsPlayerDeadSequence())
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);
			GfDataObjAcc DriverDataAcc(DriverObjHandle);

			if (DriverDataAcc.GetHp() > 0)
			{
				continue;
			}

			if (GfObj* Obj = GfObjUtil::GetObj(DriverObjHandle))
			{
				GfMsgObjHealHp HealHpMsg;

				HealHpMsg.Type = GfHealType_Auto;
				HealHpMsg.HpHeal = 1;

				Obj->ReceiveMessage(HealHpMsg);
			}
		}
	}

	if (This->BattleDamageCount > 0)
	{
		GfSmallComAchievement::CreateBattle();
	}

	GfDataAchievement::ClearTotalCount(GfStatsId_DamageMaxTotal);

	This->BattleDamageCount = 0;
	This->bForceBossBattleBgm = This->bBattleEventForBgm;
}

void GfGameScene::Event_ScenarioFlagChange(uint32 InValue, uint32 InPrevValue)
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(GfGameParty::GetHandleDriverById(GfDriverId_Rex), GfObjMountSlot_Extra))
	{
		AppendHandles->SetAlpha(GfGameManager::IsMetJiji() ? 1.0f : 0.0f);
	}

	bool bPrevRexCrystalDisp = This->bRexCrystalDisp;

	This->bRexCrystalDisp = InValue != 0 and not GfGameUtil::IsDispRexCrystal();

	if (This->bRexCrystalDisp != bPrevRexCrystalDisp)
	{
		GfGameUtil::DispRexCrystal(GfGameParty::GetHandleDriverById(GfDriverId_Rex), This->bRexCrystalDisp);
	}

	bool bPrevHomuraCrystalDisp = This->bHomuraCrystalDisp;

	This->bHomuraCrystalDisp = InValue != 0 and not GfGameUtil::IsDispHomuraCrystal();

	if (This->bHomuraCrystalDisp != bPrevHomuraCrystalDisp)
	{
		GfGameUtil::DispHomuraCrystal(GfGameParty::GetHandleBladeById(GfBladeId_Homura), This->bHomuraCrystalDisp);
	}

	if (mm::OneOf(InValue, GF_SCENARIO(2, 5), GF_SCENARIO(2, 42)))
	{
		if (InValue == GF_SCENARIO(2, 5))
		{
			GfDataBlade::SetActivateDriver(GfBladeId_Byakko, NO_INDEX, GfDriverId_Nia, 0);
		}

		GfDataObjAcc(GfObjType_Driver, GfDriverId_Nia).SetActiveBladeSlot(GfDataDriver::GetBladeSlot(GfDriverId_Nia, GfBladeId_Byakko));
	}

	if ((InValue > GF_SCENARIO(7, 24)) != (InPrevValue > GF_SCENARIO(7, 24)))
	{
		GfGameUtil::SetSaikaLensOff();
	}

	if (InValue == GF_SCENARIO(8, 37))
	{
		GfDataDevelop::SetPoint(GfZoneId_Liberalitas, GfDataDevelop::GetPoint(GfZoneId_Liberalitas) + GfDataDevelop::GetPoint(GfZoneId_Acedia));
	}
	else if (InValue == GF_SCENARIO(4, 9))
	{
		if (GfDataMercenaries::GetLevel() == 0)
		{
			GfDataMercenaries::SetLevel(1);
		}
	}
	else if (InValue == GF_SCENARIO(1, 1) and InPrevValue == 0)
	{
		GfGameSave::MakeNewGameSaveData();
	}
}

void GfGameScene::Event_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType)
{
	if (GfGameManager::IsControlFree())
	{
		if (InPrevWeatherType == GfWeatherType_None
			and mm::OneOf(InWeatherType, GfWeatherType_Rain, GfWeatherType_Thunderstorm, GfWeatherType_Storm))
		{
			GfSmallComFieldVoice::CreateBadWeather();
		}
	}
}

void GfGameScene::Event_TimeRangeChange(GfTimeRange InTimeRange)
{
	if (GfGameManager::IsControlFree())
	{
		if (InTimeRange == GfTimeRange_Morning)
		{
			GfSmallComFieldVoice::CreateTime(GfFieldVoiceType_Morning);
		}
		else if (InTimeRange == GfTimeRange_Evening)
		{
			GfSmallComFieldVoice::CreateTime(GfFieldVoiceType_Evening);
		}
	}
}

void GfGameScene::QuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState)
{
	This->bCheckNanakooriQuest = true;
}

void GfGameScene::OnPlayEventPlayStart(uint32 InEventId)
{
	for (GfObjHandle ObjHandle : This->EraseQuestEnemyObjHandles)
	{
		GfObjUtil::Destroy(ObjHandle);
	}

	This->EraseQuestEnemyObjHandles.Clear();
	This->bPlayEvent = true;
}

void GfGameScene::OnPlayEventPlayEnd(uint32 InEventId)
{
	This->bPlayEvent = false;

	if (InEventId != 30173)
	{
		GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_Character, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_CharacterNoSlow, 0.0f, 0.0f);
	}

	static const uint32 EnvMuteEventIds[] =
	{
		10032, 10081, 10130, 10190, 10241, 10305, 10366, 10417, 10455, 10503,
	};

	if (mm::Algo::Any(EnvMuteEventIds, InEventId))
	{
		GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Weather, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Bgm, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_EventBgm, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Field, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Gimmick, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->EnvCategoryHandle, fw::SoundCategory_Env, 0.0f, 0.0f);
	}

	if (InEventId == 10150)
	{
		GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Env, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Gimmick, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Weather, 0.0f, 0.0f);
		GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Bgm, 0.0f, 0.0f);
	}

	GfQuestManager::RequestOrderQuestForce();

	if (InEventId == 10744)
	{
		if (GfManager::IsExecModeGame())
		{
			GfFieldMapSe::DestroyMapSe();
		}
	}

	if (InEventId == 19002)
	{
		if (This->Event19002WeaponItemId)
		{
			GfDataBlade::SetWeaponItemId(GfBladeId_Suzaku, This->Event19002WeaponItemId);
		}
	}
}

void GfGameScene::OnPlayEventSequenceStart(uint32 InEventId)
{
	switch (InEventId)
	{
		case 10037:
		{
			GfSmallComPartyChange::AddBlade(GfBladeId_Byakko, GfDriverId_Nia, NO_INDEX);

			break;
		}
		case 10090:
		{
			GfDataBlade::SetActivateDriver(GfBladeId_Suzaku, NO_INDEX, GfDriverId_Vandamme, 0);
			GfDataObjAcc(GfObjType_Driver, GfDriverId_Vandamme).SetActiveBladeSlot(GfDataDriver::GetBladeSlot(GfDriverId_Vandamme, GfBladeId_Suzaku));
			GfDataBlade::SetUnselect(GfBladeId_Suzaku, true);

			break;
		}
		case 10091:
		{
			GfDataBlade::SetUnselect(GfBladeId_Suzaku, false);
			GfDataBlade::SetActivateUnuse(GfBladeId_Suzaku);

			break;
		}
		case 10439:
		{
			GfDataDriver::UnsetBlade(GfBladeId_RexDummy);
			GfDataDriver::SetBlade(GfDriverId_Shin, GfBladeId_ShinDummy, NO_INDEX);

			break;
		}
		case 19002:
		{
			This->Event19002WeaponItemId = GfDataBlade::GetWeaponItemId(GfBladeId_Suzaku);

			break;
		}
		case 41007:
		{
			GfDataFlags::Set(GfFlag16_Generic_Start, 2, mm::Math::Min(GfDataUtil::GetMoney(), UINT16_MAX));

			break;
		}
	}

	This->bMaskMainMenu = true;
	This->SavePosInfoQueue.Clear();

	GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_Character, 0.0f, 0.5f);
	GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_CharacterNoSlow, 0.0f, 0.5f);
}

void GfGameScene::OnPlayEventSequenceEnd(uint32 InEventId)
{
	if (InEventId == 30053)
	{
		GfGameUtil::AddTrustPointByLastKizunaTalk();
	}

	This->bPlayEvent = false;

	GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_Character, 1.0f, 0.2f);
	GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_CharacterNoSlow, 1.0f, 0.2f);
	GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Env, 1.0f, 0.2f);
	GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Gimmick, 1.0f, 0.2f);
	GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Weather, 1.0f, 0.2f);
	GfSoundManager::SetCategoryVolume(This->Event10150CategoryHandle, fw::SoundCategory_Bgm, 1.0f, 0.2f);

	if (not GfManager::IsExecModeTheater())
	{
		GfGameUtil::SetWatchedEvent(InEventId);
	}

	GfSmallComAchievement::CreateKizunaTalk();

	if (GfGameEvent::GetPlayEventId() == 21671)
	{
		This->bPortalFade = false;
	}

	GfGameManager::SetFallbackControlMoverPosition(mm::Vec3::Zero);
}

void GfGameScene::OnPlayEventStartFrame(uint32 InEventId)
{
	static const uint32 DestroyPartyEventIds[] =
	{
		10652,
		10657,
		10674,
		10677,
		10678,
		10679,
		10688,
		10696,
		10697,
	};

	if (GfManager::IsExecModeGame() and mm::Algo::Any(DestroyPartyEventIds, InEventId))
	{
		GfGameManager::SetFallbackControlMoverPosition(GfGameManager::GetControlMoverPosition());
		GfSmallComDestroyPartyObj::Create();
	}

	if (This->bBattleEventForBgm)
	{
		This->bBattleEventForBgm = false;
		This->bForceBossBattleBgm = false;
	}

	GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_Character, 1.0f, 0.0f);
	GfSoundManager::SetCategoryVolume(This->CharacterSeCategoryHandle, fw::SoundCategory_CharacterNoSlow, 1.0f, 0.0f);

	if (GfManager::IsExecModeTheater())
	{
		This->bGameStarting = false;
	}

	if (GfGameManager::IsFadeOut())
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(i));

			if (DriverObjAcc)
			{
				GfSmallComObjWarp::Create(DriverObjAcc.GetHandle(), DriverObjAcc.GetWorldTransform(), true);
			}
		}
	}

	if (InEventId == 21647)
	{
		This->bPortalOpen = false;
		This->bPortalFade = false;
	}
	else if (InEventId == 10705 and GfManager::IsExecModeGame())
	{
		GfSmallComObjWarp::Create(GfGameManager::GetControlMover(), mm::Vec3(41.62f, 1.34f, 35.02f), mm::Vec3::Zero, true);
	}

	if (GfGameManager::IsEventTutorial(InEventId))
	{
		GfObjHandle ObjHandle = GfGameManager::GetPartyLeader();
		GfDataObjAcc DataAcc(ObjHandle);

		if (DataAcc.IsValid() and DataAcc.GetHp() == 0)
		{
			GfObjAcc MoverObjAcc(ObjHandle);

			if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
			{
				GfMsgObjHealHp HealHpMsg;

				HealHpMsg.Type = GfHealType_Full;
				HealHpMsg.bRevive = true;

				Obj->ReceiveMessage(HealHpMsg);

				if (GfComPropertyPc* PropertyComponent = Obj->GetPropertyPcComponent())
				{
					PropertyComponent->SetDead(false);
				}
			}

			GfObjUtil::SetWarpTransform(ObjHandle, MoverObjAcc.GetWorldTransform(), true);
		}
	}
}

void GfGameScene::SetGameStarting()
{
	This->bGameStarting = true;
}

void GfGameScene::UpdatePartyBattle()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(i));

		if (DriverObjAcc.IsBattle())
		{
			if (This->PartyBattleFrameCounter[i] < 3)
			{
				This->PartyBattleFrameCounter[i]++;

				GfGameParty::SetupBattleStartBladeSlot(i);
				GfObjUtil::SetDisableAutoHeal(DriverObjAcc.GetHandle(), false);
			}
		}
	}
}

void GfGameScene::EnterBattle(bool bInEnable)
{
	if (This->Flags.Test(GfGameSceneFlag_Battle) != bInEnable)
	{
		if (bInEnable)
		{
			This->Flags.Set(GfGameSceneFlag_Battle);

			GfEventManager::CallBattleStart();
		}
		else
		{
			This->Flags.Clear(GfGameSceneFlag_Battle);

			GfEventManager::CallBattleEnd();
		}
	}

	This->bBattlePneuma = false;

	if (bInEnable)
	{
		uint32 PartyIndex = GfGameParty::GetPartyIndex(GfObjType_Driver, GfDriverId_Rex);

		if (PartyIndex != NO_INDEX)
		{
			GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex);
			GfDataObjAcc BladeDataAcc(BladeObjHandle);

			This->bBattlePneuma = BladeDataAcc.GetId() == GfBladeId_Pneuma;
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjUtil::SetDisableAutoHeal(GfGameParty::GetHandleDriver(i), false);
	}
}

void GfGameScene::SetForceStopBattle(bool bInEnable)
{
	This->bForceStopBattle = bInEnable;
}

void GfGameScene::SetForceBattleTime(float InTime)
{
	This->ForceBattleRemaining = InTime;
}

bool GfGameScene::IsBattle()
{
	return This->Flags.Test(GfGameSceneFlag_Battle);
}

bool GfGameScene::IsPlayerWalkAndRun()
{
	GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GfGameManager::GetControlMover());

	return PropertyPc and PropertyPc->State == GfPropertyPcState_Land;
}

bool GfGameScene::IsBattleStop()
{
	if (GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		return false;
	}

	if (not GfGameManager::IsInvalidBattleStop() and not GfGameTarget::IsActive())
	{
		return true;
	}

	if (GfChainAttack::GetPtr() or GfArtsMovie::GetPtr())
	{
		return false;
	}

	if (This->bForceStopBattle)
	{
		return true;
	}

	bool bForceBattle = false;

	if (GfGameState::GetState() == GfGameStateType_Event)
	{
		bForceBattle = true;
	}
	else if (GfGameState::GetStateReserve() == GfGameStateType_Event)
	{
		bForceBattle = true;
	}
	else if (not GfGameManager::IsControlFree() and not GfGameManager::IsInvalidBattleStop())
	{
		bForceBattle = true;
	}

	if (bForceBattle and not GfGameManager::IsBladeChange())
	{
		if (This->ForceBattleRemaining <= 0.0f)
		{
			return true;
		}
	}

	return false;
}

void GfGameScene::UpdateForceBattle(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		return;
	}

	if (This->ForceBattleRemaining > 0.0f)
	{
		This->ForceBattleRemaining = mm::Math::Max(This->ForceBattleRemaining - InUpdateInfo.ElapsedGameTime, 0.0f);
	}

	if (GfPlayComMenuPrecious::IsActive())
	{
		This->PreciousMenuClearFrameCounter = 0;
	}
	else
	{
		This->PreciousMenuClearFrameCounter++;
	}
}

void GfGameScene::SetPlayerCameraPause(bool bInPause)
{
	This->Flags.Set(GfGameSceneFlag_PlayerCameraPause, bInPause);
}

void GfGameScene::SetCameraActivateOneTime()
{
	This->Flags.Set(GfGameSceneFlag_CameraActivateOneTime);
}

void GfGameScene::SetForcePlayerTalk(bool bInEnable)
{
	This->bForcePlayerTalk = bInEnable;
}

bool GfGameScene::IsForcePlayerTalk()
{
	return This->bForcePlayerTalk or This->bGimmickCameraPause;
}

void GfGameScene::SetForceBossBattleBgm(bool bInEnable)
{
	This->bForceBossBattleBgm = bInEnable;
}

bool GfGameScene::IsForceBossBattleBgm()
{
	return This->bForceBossBattleBgm;
}

void GfGameScene::SetBattleEventForBgm(bool bInEnable)
{
	This->bBattleEventForBgm = bInEnable;
}

bool GfGameScene::IsBattleEventForBgm()
{
	return This->bBattleEventForBgm;
}

void GfGameScene::SetForceEventBgm(float InDuration)
{
	This->ForceEventBgmRemaining = InDuration;
}

void GfGameScene::UpdateForceEventBgm(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->ForceEventBgmRemaining > 0.0f)
	{
		if (GfGameManager::IsBattle())
		{
			This->ForceEventBgmRemaining = 0.0f;
		}
		else if (GfGameManager::IsControlFree())
		{
			This->ForceEventBgmRemaining = mm::Math::Max(This->ForceEventBgmRemaining - InUpdateInfo.ElapsedGameTime, 0.0f);
		}
	}
}

bool GfGameScene::IsForceEventBgm()
{
	return This->ForceEventBgmRemaining > 0.0f;
}

void GfGameScene::UpdateAutoFlag()
{
	if (This->bCheckNanakooriQuest)
	{
		This->bCheckNanakooriQuest = false;

		if (GfGameUtil::CalcNanakooriLevelAndFan())
		{
			GfQuestManager::CheckTaskAll();
		}
	}

	uint32 Money = mm::Math::Min(GfDataUtil::GetMoney() / 100, UINT16_MAX);
	uint32 MoneyFlag = GfDataFlags::Get(GfFlag16_MoneyHundreds);

	if (MoneyFlag < Money or (MoneyFlag > Money and GfGameManager::IsControlFree()))
	{
		GfDataFlags::Set(GfFlag16_MoneyHundreds, Money);
	}
}

void GfGameScene::UpdateHikariLv4Room()
{
	This->bHikariSpAttackRoomClear = false;

	if (GfGameManager::IsMapJump())
	{
		return;
	}

	uint32 PartyIndex = GfGameParty::GetPartyIndex(GfObjType_Driver, GfDriverId_Rex);

	if (PartyIndex == NO_INDEX)
	{
		return;
	}

	GfDataObjAcc BladeDataAcc(GfGameParty::GetHandleBlade(PartyIndex));

	if (BladeDataAcc.GetId() != GfBladeId_Hikari)
	{
		return;
	}

	if (GfGameManager::IsRoom())
	{
		return;
	}

	GfObjAcc LeaderObjAcc(GfGameParty::GetHandleDriver(0));
	mm::Vec3 TestStartPos = LeaderObjAcc.GetWorldTransform().Position + mm::Vec3(0.0f, 1.0f, 0.0f);
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_ResultOne;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

	if (not fw::ColiQuery::TestLine(QueryResult, TestStartPos, TestStartPos + mm::Vec3(0.0f, 100.0f, 0.0f), QueryParams))
	{
		This->bHikariSpAttackRoomClear = true;
	}
}

bool GfGameScene::IsEnableRoomForHikariSpAttack()
{
	return This->bHikariSpAttackRoomClear;
}

void GfGameScene::UpdateBattlePneuma()
{
	if (This->bBattlePneuma or GfGameManager::IsMapJump())
	{
		return;
	}

	uint32 PartyIndex = GfGameParty::GetPartyIndex(GfObjType_Driver, GfDriverId_Rex);

	if (PartyIndex == NO_INDEX)
	{
		return;
	}

	GfDataObjAcc BladeDataAcc(GfGameParty::GetHandleBlade(PartyIndex));

	if (BladeDataAcc.GetId() == GfBladeId_Pneuma)
	{
		return;
	}

	if (GfDataBlade::GetDriverId(GfBladeId_Pneuma) != GfDriverId_Rex)
	{
		return;
	}

	bool bForcePneuma = false;

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfObjAcc EnemyObjAcc(ObjHandle);

		if (EnemyObjAcc.IsBattle() and CHR_EnArrange_Homuri(EnemyObjAcc.GetId()))
		{
			bForcePneuma = true;

			break;
		}
	}

	if (not bForcePneuma)
	{
		return;
	}

	if (GfGameManager::IsControlFree())
	{
		This->bBattlePneuma = true;

		GfReqCommand::ReqChangeBladeSlot(PartyIndex, GF_DRIVER_BLADE_SLOT_PNEUMA, false);
	}
}

void GfGameScene::UpdateStopEnemyAttack(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->StopEnemyAttackRemaining > 0.0f)
	{
		This->StopEnemyAttackRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	}

	if (GfGameManager::IsEvent(false) or GfGameManager::IsTalking())
	{
		This->StopEnemyAttackRemaining = 30.0f;
	}
}

bool GfGameScene::IsStopEnemyAttack()
{
	return This->StopEnemyAttackRemaining > 0.0f;
}

void GfGameScene::UpdateCoreCrystalPopup()
{
	struct CoreCrystalPopupInfo
	{
		GfFlag1 Flag;
		uint32 ItemId;
		uint32 SystemId;
	};

	static constexpr CoreCrystalPopupInfo PopupInfos[] =
	{
		{ GfFlag1_CoreCrystalReadyWadatsumi, GfCoreCrystalItemId_Wadatsumi, GfMenuSystemPopupId_WadatsumiCoreCrystalReady },
		{ GfFlag1_CoreCrystalReadyMikumari, GfCoreCrystalItemId_Mikumari, GfMenuSystemPopupId_MikumariCoreCrystalReady },
		{ GfFlag1_CoreCrystalReadySeori, GfCoreCrystalItemId_Seori, GfMenuSystemPopupId_SeoriCoreCrystalReady },
		{ GfFlag1_CoreCrystalReadyMusubi, GfCoreCrystalItemId_Musubi, GfMenuSystemPopupId_MusubiCoreCrystalReady },
	};

	for (uint32 i = 0; i < mm::CountOf(PopupInfos); ++i)
	{
		const CoreCrystalPopupInfo& PopupInfo = PopupInfos[i];

		if (not GfDataFlags::Get(PopupInfo.Flag))
		{
			uint32 ConditionId = ITM_CrystalList_Condition(PopupInfo.ItemId);

			if (ConditionId != 0 and GfGameCondition::IsCondition(ConditionId))
			{
				GfSmallComPopup::CreateSystem(PopupInfo.SystemId);
				GfDataFlags::Set(PopupInfo.Flag, true);
			}
		}
	}
}

void GfGameScene::UpdateEnableSavePos()
{
	if (This->SavePosInfoQueue.IsFull())
	{
		This->SavePosInfoQueue.PopBack();
	}

	GfGameSceneEnableSavePos& SavePosInfo = This->SavePosInfoQueue.PushFront();

	SavePosInfo.Pos = GfGameManager::GetControlMoverPosition();
	SavePosInfo.bValid = GfGameManager::IsEnableOpenMainMenu()
		and not GfPauseManager::IsPause(GfPauseFlag_Play)
		and not GfSequentialPlay::IsPlay()
		and not GfGameUtil::IsPartyMemberGetFieldDamage(0);
}

mm::Vec3 GfGameScene::GetEnableSavePos()
{
	for (const GfGameSceneEnableSavePos& SavePosInfo : This->SavePosInfoQueue)
	{
		if (SavePosInfo.bValid)
		{
			return SavePosInfo.Pos;
		}
	}

	return GfGameManager::GetControlMoverPosition();
}

void GfGameScene::UpdateMoveAchievement(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjHandle ControlObjHandle = GfGameManager::GetControlMover();
	GfObjAcc ControlObjAcc(ControlObjHandle);

	if (not ControlObjAcc.IsValidTransform())
	{
		return;
	}

	GfObjPropertyPc* ControlPropertyPc = GfObjUtil::GetPropertyPc(ControlObjHandle);

	if (not ControlPropertyPc)
	{
		return;
	}

	mm::Vec3 ControlPos = ControlObjAcc.GetWorldTransform().Position;

	if (not GfPauseManager::IsPause(GfPauseFlag_Play) and GfGameManager::IsControlFree())
	{
		float Distance = mm::Vec3::Distance(ControlPos, This->MoveAchievementPos);

		if (Distance >= 0.01f * ml::TimeToFrame(InUpdateInfo.ElapsedRealTime) and Distance < 5.0f)
		{
			if (ControlPropertyPc->State == GfPropertyPcState_Land)
			{
				float WalkDistance = GfDataUtil::GetWalkDistance() + Distance;

				if (uint32 WalkDistanceInt = mm::Math::Trunc(WalkDistance))
				{
					GfSmallComAchievement::CreateTotal(GfStatsId_WalkTotal, WalkDistanceInt);
					GfSmallComAchievement::CreateCurrentBlade(GfGameManager::GetPartyLeader(), GfStatsId_Walk, WalkDistanceInt);

					WalkDistance -= WalkDistanceInt;
				}

				GfDataUtil::SetWalkDistance(WalkDistance);
			}
			else if (ControlPropertyPc->State == GfPropertyPcState_Water)
			{
				float SwimDistance = GfDataUtil::GetSwimDistance() + Distance;

				if (uint32 SwimDistanceInt = mm::Math::Trunc(SwimDistance))
				{
					GfSmallComAchievement::CreateTotal(GfStatsId_SwimTotal, SwimDistanceInt);
					GfSmallComAchievement::CreateCurrentBlade(GfGameManager::GetPartyLeader(), GfStatsId_Swim, SwimDistanceInt);

					SwimDistance -= SwimDistanceInt;
				}

				GfDataUtil::SetSwimDistance(SwimDistance);
			}
		}
	}

	This->MoveAchievementPos = ControlPos;
}

void GfGameScene::SetEventPlayerStop(bool bInEnable)
{
	This->SetPlayerStop(This->EventPlayerStop, bInEnable);
}

void GfGameScene::SetResetBladePlayerStop(bool bInEnable)
{
	This->SetPlayerStop(This->ResetBladePlayerStop, bInEnable);
}

void GfGameScene::SetArenaPlayerStop(bool bInEnable)
{
	This->SetPlayerStop(This->ArenaPlayerStop, bInEnable);
}

void GfGameScene::SetPlayerStop(GfGameScenePlayerStopType InType, bool bInEnable)
{
	if (bInEnable)
	{
		This->PlayerStopQueue.PushBack(InType | GfGameScenePlayerStopType_EnableFlag);
	}
	else
	{
		This->PlayerStopQueue.PushBack(InType);
	}
}

bool GfGameScene::IsPlayerStop(GfGameScenePlayerStopType InType)
{
	return This->PlayerStopBitmap.Test(InType);
}

void GfGameScene::UpdatePlayerStop()
{
	while (not This->PlayerStopQueue.IsEmpty())
	{
		GfGameScenePlayerStopType StopType = This->PlayerStopQueue.PopFront();

		if (StopType & GfGameScenePlayerStopType_EnableFlag)
		{
			This->PlayerStopBitmap.Set(StopType & ~GfGameScenePlayerStopType_EnableFlag);
		}
		else
		{
			This->PlayerStopBitmap.Clear(StopType);
		}
	}
}

void GfGameScene::SetDeadType(GfDeadType InType)
{
	This->DeadType = InType;
}

GfDeadType GfGameScene::GetDeadType()
{
	return This->DeadType;
}

uint32 GfGameScene::CreatePlayerPause()
{
	uint32 Index;

	if (not mm::Bit::FindNextFree(&This->PlayerPauseBitmap, 32, Index))
	{
		return NO_INDEX;
	}

	mm::Bit::Set(&This->PlayerPauseBitmap, Index);

	return Index;
}

void GfGameScene::DestroyPlayerPause(uint32 InHandle)
{
	mm::Bit::Clear(&This->PlayerPauseBitmap, InHandle);
}

bool GfGameScene::IsPlayerPause()
{
	return GfGameState::GetState() != GfGameStateType_Control or This->PlayerPauseBitmap != 0;
}

bool GfGameScene::IsPlayerPauseForBattle()
{
	return not mm::OneOf(GfGameState::GetState(), GfGameStateType_Control, GfGameStateType_ResetBlade) or This->PlayerPauseBitmap != 0;
}

bool GfGameScene::IsPlayerCameraPause()
{
	if (This->Flags.Test(GfGameSceneFlag_PlayerCameraPause))
	{
		return true;
	}

	if (This->Flags.Test(GfGameSceneFlag_CameraActivateOneTime))
	{
		This->Flags.Clear(GfGameSceneFlag_CameraActivateOneTime);

		return false;
	}

	return GfPauseManager::IsPause(GfPauseFlag_Play);
}

void GfGameScene::UpdateListeningPoint()
{
	mm::Mat44 ListenerMatrix;

	if (This->bListeningPointOverride)
	{
		ListenerMatrix = mm::Mat44::Translation(This->ListeningPointOverride);

		This->bListeningPointOverride = false;
	}
	else
	{
		ListenerMatrix = fw::CameraManager::Get().GetLayer(0).GetInvViewMatrix();
	}

	fw::SoundManager::Get().SetListenerTransform(ListenerMatrix);

	This->ListeningPoint = mm::Mat44::GetTranslation(ListenerMatrix);
}

mm::Vec3 GfGameScene::GetListeningPoint()
{
	return This->ListeningPoint;
}

void GfGameScene::UpdateQuestTaskLog()
{
	GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest();

	if (not This->TaskLogQuestHandle)
	{
		if (CurrentQuestHandle)
		{
			This->TaskLogQuestHandle = CurrentQuestHandle;
		}
	}
	else if (This->TaskLogQuestHandle != CurrentQuestHandle)
	{
		if (GfGameManager::IsFadeOut()
			or GfGameManager::IsFullscreenMenu()
			or (GfGameManager::IsControlFree() and not GfGameManager::IsTalking() and not GfGameManager::IsEvent(false)))
		{
			This->TaskLogQuestHandle = CurrentQuestHandle;
		}
	}
}

GfQuestHandle GfGameScene::GetTaskLogQuestHandle()
{
	return This->TaskLogQuestHandle;
}

void GfGameScene::UpdateControlFreeEvent(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfManager::IsExecModeTheater())
	{
		if (GfGameArena::IsBusy()
			or GfPlayComQuestComplete::IsActive()
			or (not GfPlayComGimmickTutorial::IsActive() and (not GfGameManager::IsBladeChange() or GfGameManager::IsSalvage()) and not GfGameManager::IsControlFree()))
		{
			if (This->ControlFreeElapsed > 0.0f)
			{
				This->ControlFreeElapsed = mm::Math::Max(This->ControlFreeElapsed - ml::TimeToFrame(InUpdateInfo.ElapsedRealTime), 0.0f);

				if (This->ControlFreeElapsed == 0.0f and This->bControlFree)
				{
					This->bControlFree = false;

					GfEventManager::CallPlayerControl(GfEventType_PlayerControlOff);
				}
			}
		}
		else if (not GfManager::IsExecModeTitle())
		{
			if (This->ControlFreeElapsed < 10.0f)
			{
				This->ControlFreeElapsed = mm::Math::Min(This->ControlFreeElapsed + ml::TimeToFrame(InUpdateInfo.ElapsedRealTime), 10.0f);

				if (This->ControlFreeElapsed == 10.0f and not This->bControlFree)
				{
					This->bControlFree = true;

					GfEventManager::CallPlayerControl(GfEventType_PlayerControlOn);
				}
			}
		}
	}
}

bool GfGameScene::IsControlFree()
{
	return GfGameState::GetState() == GfGameStateType_Control and not IsPlayerPause() and GfGameState::GetStateReserve() == GfGameStateType_Control;
}

void GfGameScene::UpdateParty()
{
	if (GfGameManager::IsBattle())
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (GfGameObjManager::IsValidGameObj(GfGameParty::GetHandleDriver(i), true))
			{
				This->bPartyMemberBattle[i] = true;
			}
			else
			{
				This->bPartyMemberBattle[i] = false;
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);
			GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i);

			if (not GfGameObjManager::IsValidGameObj(DriverObjHandle, true))
			{
				This->bPartyMemberBattle[i] = false;
			}
			else if (GfObjAcc(DriverObjHandle).IsBattle() or GfObjAcc(BladeObjHandle).IsBattle())
			{
				This->bPartyMemberBattle[i] = true;
			}
			else
			{
				uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(i);

				if (BattleStartBladeSlot == NO_INDEX or BattleStartBladeSlot == GfDataObjAcc(DriverObjHandle).GetCurrentBladeSlot())
				{
					if (This->bPartyMemberBattle[i] and not GfPlayComResetBlade::IsPlaying(i) and IsEnableRideCondition(i))
					{
						This->bPartyMemberBattle[i] = false;

						GfEventManager::CallPartyReturnFieldState(i);
					}
				}
				else
				{
					This->bPartyMemberBattle[i] = true;
				}
			}
		}
	}
}

void GfGameScene::UpdateBladeChangeForField(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfGameManager::IsControlFree()
		or GfGameManager::IsBattle()
		or GfManager::IsDestroyNow()
		or not btl::Utility::IsEnableFieldBladeChange())
	{
		This->FieldBladeChangeElapsed = 0.0f;

		return;
	}

	GfObjAcc DriverObjAcc(GfGameManager::GetPartyLeader());

	if (DriverObjAcc.IsBattle() or not GfGameObjManager::IsValidGameObj(DriverObjAcc.GetHandle(), false))
	{
		This->FieldBladeChangeElapsed = 0.0f;

		return;
	}

	GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(GfGameParty::GetPartyIndex(DriverObjAcc.GetHandle()));

	if (not GfGameObjManager::IsValidGameObj(BladeObjHandle, false))
	{
		This->FieldBladeChangeElapsed = 0.0f;

		return;
	}

	This->FieldBladeChangeElapsed += InUpdateInfo.ElapsedGameTime;
}

void GfGameScene::UpdateBladeChangeForRide()
{
	This->bDisableJumpForRide = false;

	if (GfGameInsideBattleLock::IsActive()
		or GfManager::IsDestroyNow()
		or GfGameManager::IsGameOver()
		or GfGameManager::IsPlayerDeadSequence()
		or GfGameRide::TestRideOn())
	{
		return;
	}

	uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(0);

	if (BattleStartBladeSlot != NO_INDEX)
	{
		uint32 DriverId = GfGameParty::GetDriverId(0);

		if (GfDataParty::IsRideChar(DriverId))
		{
			This->bDisableJumpForRide = GfDataParty::IsRideChar(GfDataDriver::GetBladeId(DriverId, BattleStartBladeSlot));
		}
	}
}

void GfGameScene::UpdateBladeChangeForBattle()
{
	if (GfManager::IsDestroyNow())
	{
		return;
	}

	if (GfGameManager::IsBattle())
	{
		return;
	}

	if (GfGameManager::IsGameOver())
	{
		return;
	}

	if (GfGameManager::IsPlayerDeadSequence())
	{
		return;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(i));

		if (not DriverObjAcc.IsBattle())
		{
			GfDataObjAcc DriverDataAcc(DriverObjAcc.GetHandle());

			if (DriverDataAcc.GetHp() > 0)
			{
				uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(i);

				bool bReset = false;

				if (BattleStartBladeSlot != NO_INDEX)
				{
					bReset = BattleStartBladeSlot != DriverDataAcc.GetCurrentBladeSlot();

					for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
					{
						GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i, j, false);

						if (j != BattleStartBladeSlot and GfMomoManager::GetCurrentObjHandle(BladeObjHandle) != BladeObjHandle)
						{
							bReset = true;
						}
					}
				}

				if (bReset)
				{
					if (IsEnableRideCondition(i))
					{
						GfPlayFactory::CreateResetBladeForBattleEnd(i, BattleStartBladeSlot, false);
					}
				}
				else
				{
					This->PartyBattleFrameCounter[i] = 0;
				}
			}
		}
	}
}

static void UpdateCharColiPrio(GfObjHandle InObjHandle, bool bInDead, bool bInAir)
{
	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		uint32 DefaultPriority = Obj->GetInfo()->DefaultColiPriority;

		if (DefaultPriority != NO_INDEX)
		{
			if (GfComAsm* AsmComponent = Obj->GetAsmComponent())
			{
				if (GfComCollider* ColliderComponent = Obj->GetColliderComponent())
				{
					if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
					{
						uint32 Priority = ColiObj->GetPriority();

						if (bInDead and not bInAir and Priority == DefaultPriority)
						{
							if (const char* AsmState = AsmComponent->GetState())
							{
								bool bDeadColi = false;

								if (mm::String::Equals(AsmState, "S_waterdead_00") or mm::String::Equals(AsmState, "S_waterdead_01"))
								{
									bDeadColi = true;
								}
								else if (AsmComponent->IsEnd() or AsmComponent->IsLoop())
								{
									if (mm::String::Equals(AsmState, "S_dead") or mm::String::Equals(AsmState, "S_downpose"))
									{
										bDeadColi = true;
									}
								}

								if (bDeadColi)
								{
									ColiObj->SetPriority(GfColiPrio_PartyDead);
									ColiObj->SetState(fw::ColiObjState_CollisionChar, false);
								}
							}
						}
						else if (not bInDead and Priority != DefaultPriority)
						{
							ColiObj->SetPriority(DefaultPriority);
							ColiObj->SetState(fw::ColiObjState_CollisionChar, true);
						}
					}
				}
			}
		}
	}
}

void GfGameScene::UpdateBladeCondModel()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
		{
			GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(i, j));

			if (BladeObjAcc)
			{
				if (GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(BladeObjAcc.GetHandle()))
				{
					bool bCondBladeModel = GfGameUtil::IsCondBladeModel(BladeObjAcc.GetBladeId());

					if (bCondBladeModel == ObjSetup->bCondModel)
					{
						continue;
					}

					if (BladeObjAcc.GetHandle() == GfGameParty::GetHandleBlade(i) and (not GfGameManager::IsEnableHoodHomuraScenes() or IsNeedFieldBladeChange(i)))
					{
						continue;
					}

					ObjSetup->bCondModel = bCondBladeModel;

					GfObjUtil::Rebuild(BladeObjAcc.GetHandle());

					ObjSetup->Alpha = 1.0f;
					ObjSetup->bFadeIn = true;
					ObjSetup->VolumeFadeType = GfObjVolumeFadeType_INVALID;
				}
			}
		}
	}
}

void GfGameScene::UpdateColiPrio()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		const GfGameScenePlayerStateInfo& PlayerInfo = This->PlayerStateInfos[i];
		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);
		GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i);
		GfDataObjAcc DriverDataAcc(DriverObjHandle);
		bool bDead = not DriverDataAcc.GetHp();
		bool bAir = PlayerInfo.State == GfGameScenePlayerState_Air;

		UpdateCharColiPrio(DriverObjHandle, bDead, bAir);
		UpdateCharColiPrio(BladeObjHandle, bDead, bAir);
	}
}

void GfGameScene::AddDamage(GfObjHandle InObjHandle, const GfMsgObjNotifyDamage& InNotifyDamageMsg)
{
	const GfMsgObjDamage& DamageMsg = InNotifyDamageMsg.SrcMsg->As<GfMsgObjDamage>();
	GfObjType ObjType = GfObjUtil::GetType(InObjHandle);

	if (ObjType == GfObjType_Driver)
	{
		GfSmallComAchievement::CreateDamageGet(InObjHandle, DamageMsg.HpDamage);

		if (DamageMsg.bCritical)
		{
			GfSmallComAchievement::CreateCriticalGet(InObjHandle);
		}

		This->BattleDamageCount++;
	}
	else if (ObjType == GfObjType_Enemy)
	{
		uint32 PartyIndex = GfObjUtil::GetPartyIndex(InNotifyDamageMsg.SrcObjHandle);

		if (PartyIndex != NO_INDEX)
		{
			if (GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(PartyIndex))
			{
				GfSmallComAchievement::CreateDamageMax(BladeObjHandle, DamageMsg.HpDamage);
			}
		}

		GfSmallComAchievement::CreateDamageAdd(InNotifyDamageMsg.SrcObjHandle, DamageMsg.HpDamage);

		if (DamageMsg.bCritical)
		{
			GfSmallComAchievement::CreateCriticalHit(InNotifyDamageMsg.SrcObjHandle);
		}

		This->BattleDamageCount++;
	}

	for (GfGameSceneAutoHealInfo& DamageInfo : This->CharacterAutoHealInfos)
	{
		if (DamageInfo.ObjHandle == InObjHandle)
		{
			DamageInfo.Elapsed = 0.0f;

			break;
		}
	}

	if (ObjType == GfObjType_Enemy and GfManager::IsExecModeGame())
	{
		GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle);

		if (not GfObjUseIsEvent(ObjSetup->Use))
		{
			GfDataObjAcc EnemyDataAcc(InObjHandle);

			if (uint32 Hp = EnemyDataAcc.GetHp())
			{
				GfDataEnemy::SetSavedHp(EnemyDataAcc.GetId(), Hp);
			}
		}
	}
}

void GfGameScene::SetEraseQuestEnemyForEventStart(GfQuestHandle InQuestHandle)
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfDataObjAcc EnemyDataAcc(ObjHandle);

		if (EnemyDataAcc.GetHp() > 0)
		{
			if (not InQuestHandle or GfQuestTarget::GetIconType(ObjHandle, InQuestHandle) == GfQuestIconType_None)
			{
				continue;
			}
		}

		if (not This->EraseQuestEnemyObjHandles.IsFull())
		{
			This->EraseQuestEnemyObjHandles.Add(ObjHandle);
		}
	}

	This->bForceBossBattleBgm = true;
}

void GfGameScene::SetEnemyDead(GfObjHandle InObjHandle)
{
	if (GfObj* WeaponObj = GfObjUtil::GetObj(GfMountManager::GetObjHandle(InObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade)))
	{
		if (GfComCollider* ColliderComponent = WeaponObj->GetColliderComponent())
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				ColiObj->SetState(fw::ColiObjState_CollisionChar, false);
			}
		}
	}

	if (GfGameManager::IsBattleChallengeInstalled()
		and not GfGameArena::IsActive()
		and not GfManager::IsExecModeTheater())
	{
		GfArenaUtil::CreatePopupForKillEnemy(GfObjUtil::GetId(InObjHandle));
	}
}

void GfGameScene::UpdateAutoHeal(const fw::UpdateInfo& InUpdateInfo)
{
	if (not GfGameManager::IsControlFree()
		or (GfGameManager::IsBattle() and not btl::Utility::IsBattleAutoHeal())
		or GfGameUtil::IsPartyMemberGetFieldDamage(0))
	{
		for (GfGameSceneAutoHealInfo& AutoHealInfo : This->CharacterAutoHealInfos)
		{
			AutoHealInfo.Elapsed = 0.0f;
		}

		return;
	}

	if (GfSequentialPlay::IsInnerState(GfGameStateType_PlayerDead))
	{
		return;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfGameSceneAutoHealInfo& AutoHealInfo = This->CharacterAutoHealInfos[i];
		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

		AutoHealInfo.ObjHandle = DriverObjHandle;

		if (not DriverObjHandle)
		{
			continue;
		}

		if (This->PlayerStateInfos[i].bDamage)
		{
			AutoHealInfo.Elapsed = 0.0f;
		}

		GfDataObjAcc DriverDataAcc(DriverObjHandle);
		uint32 Hp = DriverDataAcc.GetHp();
		uint32 HpMax = DriverDataAcc.GetHpMax();

		if (Hp == HpMax)
		{
			AutoHealInfo.Elapsed = 0.0f;

			continue;
		}

		AutoHealInfo.Elapsed += InUpdateInfo.ElapsedGameTime;

		if (AutoHealInfo.Elapsed < 1.0f)
		{
			continue;
		}

		AutoHealInfo.Elapsed = 0.0f;

		if (btl::Utility::IsCharacterAutoHeal(DriverObjHandle))
		{
			if (GfObj* Obj = GfObjUtil::GetObj(DriverObjHandle))
			{
				uint32 HealHp = mm::Math::Floor(((HpMax * 10.0f) / 100.0f) + 0.000001f);

				if (HealHp + Hp > HpMax)
				{
					HealHp = HpMax - Hp;
				}

				GfMsgObjHealHp HealHpMsg;

				HealHpMsg.Type = GfHealType_Auto;
				HealHpMsg.HpHeal = HealHp;

				Obj->ReceiveMessage(HealHpMsg);
			}
		}
	}
}

void GfGameScene::UpdateHpOverMax()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

		if (GfObj* Obj = GfObjUtil::GetObj(DriverObjHandle))
		{
			GfDataObjAcc DriverDataAcc(DriverObjHandle);

			if (DriverDataAcc.GetHp() > DriverDataAcc.GetHpMax())
			{
				GfMsgObjHealHp HealHpMsg;

				HealHpMsg.Type = GfHealType_Full;

				Obj->ReceiveMessage(HealHpMsg);
			}
		}
	}
}

void GfGameScene::UpdatePouch(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsEvent(false) or GfGameManager::IsTalking() or GfGameManager::IsMapJump() or GfGameManager::IsGameStarting())
	{
		return;
	}

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			for (uint32 j = 0; j < GF_DRIVER_POUCH_MAX; ++j)
			{
				GfGameUtilPouch::Update(DriverId, j, InUpdateInfo);
			}
		}
	}
}

void GfGameScene::UpdateMaskMainMenu()
{
	if (not GfGameManager::IsEvent(false) and GfGameManager::IsFadeClear())
	{
		This->bMaskMainMenu = false;
	}
}

bool GfGameScene::IsMaskMainMenu()
{
	return This->bMaskMainMenu;
}

void GfGameScene::UpdateGameStarting()
{
	if (This->bGameStarting and GfGameManager::IsControlFree() and not GfGameManager::IsFadeOut() and This->bControlFree)
	{
		This->bGameStarting = false;
	}
}

bool GfGameScene::IsGameStarting()
{
	return This->bGameStarting;
}

void GfGameScene::UpdatePartyObjExecUpdate()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Driver))
	{
		GfObjUtil::ApplyExecUpdate(ObjHandle);
	}

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Blade))
	{
		GfObjUtil::ApplyExecUpdate(ObjHandle);
	}

	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_DriverWeapon))
	{
		GfObjUtil::ApplyExecUpdate(ObjHandle);
	}
}

void GfGameScene::UpdateOwnerBonus()
{
	if (This->bUpdateOwnerBonus)
	{
		This->bUpdateOwnerBonus = false;

		GfGameUtil::UpdateOwnerBonus(This->OwnerBonus);
	}
}

const GfOwnerBonus& GfGameScene::GetOwnerBonus()
{
	return This->OwnerBonus;
}

void GfGameScene::UpdateMaxHp()
{
	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GfDataParty::GetDriverId(i))
		{
			if (GfObj* Obj = GfObjUtil::GetObj(GfGameParty::GetHandleDriverById(DriverId)))
			{
				GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
				GfMsgObjMaxHp MaxHpMsg;

				MaxHpMsg.HpMax = DriverDataAcc.GetHpMax();

				Obj->ReceiveMessage(MaxHpMsg);
			}
		}
	}
}

void GfGameScene::UpdatePlayerState()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfGameScenePlayerStateInfo& PlayerStateInfo = This->PlayerStateInfos[i];

		PlayerStateInfo.State = GfGameScenePlayerState_None;
		PlayerStateInfo.bSlide = false;

		if (GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GfGameParty::GetHandleMover(i)))
		{
			if (PropertyPc->AttachParentObjHandle)
			{
				PlayerStateInfo.State = GfGameScenePlayerState_NoControl;
			}
			else if (PropertyPc->bDiving)
			{
				PlayerStateInfo.State = GfGameScenePlayerState_Dive;
			}
			else if (PropertyPc->State == GfPropertyPcState_SpecialAction)
			{
				PlayerStateInfo.State = GfGameScenePlayerState_NoControl;
			}
			else if (PropertyPc->State == GfPropertyPcState_Wall)
			{
				PlayerStateInfo.State = GfGameScenePlayerState_Wall;
			}
			else if (PropertyPc->State == GfPropertyPcState_Air)
			{
				PlayerStateInfo.State = GfGameScenePlayerState_Air;
			}
			else
			{
				PlayerStateInfo.State = GfGameScenePlayerState_Landing;
			}

			if (PropertyPc->SlideSpeed != 0.0f)
			{
				PlayerStateInfo.bSlide = true;
			}
		}

		if (PlayerStateInfo.State == GfGameScenePlayerState_Landing and not GfGameManager::IsControlFree())
		{
			PlayerStateInfo.State = GfGameScenePlayerState_NoControl;
		}

		PlayerStateInfo.bDamage = GfGameUtil::IsPartyMemberGetFieldDamage(i);

		GfObjAcc ObjAcc(GfGameParty::GetHandleMover(i));

		if (ObjAcc.IsBattle())
		{
			PlayerStateInfo.FieldFrameCounter = 0;
		}
		else
		{
			PlayerStateInfo.FieldFrameCounter++;
		}
	}
}

const GfGameScenePlayerStateInfo& GfGameScene::GetPlayerStateInfo(uint32 InPartyIndex)
{
	return This->PlayerStateInfos[InPartyIndex];
}

void GfGameScene::CreateSepiaFilter()
{
	fw::EffectManager* EffectManager = fw::EffectManager::GetPtr();

	if (not EffectManager)
	{
		return;
	}

	if (IsSepiaFilter())
	{
		if (EffectManager->IsAlive(This->SepiaEffectHandle))
		{
			return;
		}

		This->SepiaEffectHandle = fw::EffectHandle();
	}

	GfGameEvent::SetColorFilter(true, 5000, 5000, 0.0f);

	This->SepiaEffectHandle = EffectManager->Create("cmn_205_000");

	EffectManager->SetViewIndex(This->SepiaEffectHandle, 0);
	EffectManager->SetSpeed(This->SepiaEffectHandle, 1.0f);
}

void GfGameScene::DestroySepiaFilter()
{
	if (IsSepiaFilter())
	{
		if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
		{
			EffectManager->Kill(This->SepiaEffectHandle);
		}

		This->SepiaEffectHandle = fw::EffectHandle();

		GfGameEvent::SetColorFilter(false, NO_INDEX, NO_INDEX, 0.0f);
	}
}

void GfGameScene::UpdateSepia()
{
	bool bPrevSepia = false;

	if (IsSepiaFilter())
	{
		if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
		{
			bPrevSepia = EffectManager->IsAlive(This->SepiaEffectHandle);
		}
	}

	bool bSepiaMap = false;
	bool bSepiaScenario = false;

	if (not GfGameManager::IsPlayEvent())
	{
		switch (GfGameManager::GetMapId())
		{
			case GfMapId_GulaFlashback:
			case GfMapId_CliffOfMorsFlashback:
			case GfMapId_LandOfMorsFlashback:
				bSepiaMap = true;
				break;
		}

		switch (GfDataUtil::GetScenario())
		{
			case GF_SCENARIO(10, 12):
			case GF_SCENARIO(10, 14):
			case GF_SCENARIO(10, 17):
				bSepiaScenario = true;
				break;
		}
	}

	bool bNewSepia = bSepiaMap and bSepiaScenario;

	if (bPrevSepia == bNewSepia)
	{
		return;
	}

	if (bNewSepia)
	{
		CreateSepiaFilter();
	}
	else
	{
		DestroySepiaFilter();
	}
}

bool GfGameScene::IsSepiaFilter()
{
	return This->SepiaEffectHandle != fw::EffectHandle();
}

void GfGameScene::UpdateEnemySavedHp()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(ObjHandle);

		if (not ObjSetup or ObjSetup->SavedHp == 0)
		{
			continue;
		}

		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.IsBattle())
		{
			GfMsgObjSetHp SetHpMsg;

			SetHpMsg.Hp = ObjSetup->SavedHp;

			ObjAcc.GetObj()->ReceiveMessage(SetHpMsg);

			ObjSetup->SavedHp = 0;
		}
	}
}

void GfGameScene::UpdateQuestFollow()
{
	if (not GfGameManager::IsControlFree() or GfReqManager::IsExistCommand())
	{
		return;
	}

	uint32 OrderQuestCount = GfQuestManager::GetOrderQuestCount();

	if (This->OrderQuestFollowIndex >= OrderQuestCount)
	{
		This->OrderQuestFollowIndex = 0;
	}

	if (OrderQuestCount == 0)
	{
		return;
	}

	GfQuestUtil::ApplyNeedFollowQuestTask(GfQuestManager::GetOrderQuest(This->OrderQuestFollowIndex));
	GfQuestUtil::ApplyNeedFollowQuestState();

	This->OrderQuestFollowIndex++;
}

void GfGameScene::UpdatePortalFade()
{
	if (not This->bPortalFade or not GfGameManager::IsControlFree() or This->FullscreenAfterElapsed < 0.2f)
	{
		return;
	}

	This->bPortalFade = false;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle ObjHandles[] =
		{
			GfGameParty::GetHandleDriver(i),
			GfGameParty::GetHandleBlade(i),
		};

		for (GfObjHandle ObjHandle : ObjHandles)
		{
			GfSmallComObjAlpha::Create(ObjHandle, 0.0f, 0.2f);
			GfSmallComObjAlpha::Create(ObjHandle, 2.0f, 1.0f);
			GfSmallComBladeChangeParticle::CreatePortal(ObjHandle, 2.0f);
		}
	}

	switch (GfGameManager::GetMapId())
	{
		case GfMapId_LandOfChallenge:
		{
			GfSoundManager::PlaySe("se_fld_ma49c_03", fw::SoundCategory_Field);

			break;
		}
		case GfMapId_Invidia:
		case GfMapId_Avaritia:
		{
			GfSoundManager::PlaySe("se_fld_ma07a_17", fw::SoundCategory_Field);

			break;
		}
	}
}

void GfGameScene::UpdateShinChallengeSpeedRate()
{
	This->OwnerBonus.SpeedRate = 1.0f;

	if (GfGameArena::IsActive()
		and GfGameArena::IsBattleNow()
		and GfGameArena::GetMenuInfo().ChallengeId == GfArenaChallengeId_ShinChallenge
		and GfGameParty::GetDriverId(0) == GfDriverId_Shin_Challenge)
	{
		This->OwnerBonus.SpeedRate = mm::Math::Clamp(FLD_wildcardData_valueU2(GfFieldWildcardId_ShinChallengeSpeedRate) / 100.0f + 1.0f, 1.0f, 1.5f);
	}
}

void GfGameScene::UpdateRideRequest()
{
	if (This->bRideRequest)
	{
		if (not GfGameRide::TestRideOn() and IsRide(0))
		{
			if (IsEnableRideCondition(0))
			{
				This->bRideRequest = false;

				GfGameRide::SetRideOn(true);
			}
		}
		else
		{
			This->bRideRequest = false;
		}
	}
}

void GfGameScene::UpdateCollectKizunaRingWithCondition()
{
	struct KizunaRingQuestInfo
	{
		uint32 BladeId;
		uint32 QuestId;
	};

	static constexpr KizunaRingQuestInfo QuestInfos[] =
	{
		{ GfBladeId_Elma, 13093 },
		{ GfBladeId_Elma, 13095 },
		{ GfBladeId_Elma, 13097 },
		{ GfBladeId_Elma, 13099 },
		{ GfBladeId_Elma, 13101 },
		{ GfBladeId_Kamuya, 12901 },
		{ GfBladeId_Kamuya, 12907 },
		{ GfBladeId_Kamuya, 12913 },
		{ GfBladeId_Kamuya, 12929 },
		{ GfBladeId_Kamuya, 12931 },
		{ GfBladeId_Kamuya, 12933 },
		{ GfBladeId_Kamuya, 12935 },
		{ GfBladeId_Kamuya, 12937 },
	};

	for (uint32 i = 0; i < mm::CountOf(QuestInfos); ++i)
	{
		const KizunaRingQuestInfo& QuestInfo = QuestInfos[i];

		if (GfDataBlade::IsActivateUnuse(QuestInfo.BladeId) or GfDataFlags::Get(GfFlag1_KizunaRingQuestEnabled_Start, i))
		{
			continue;
		}

		GfQuestHandle QuestHandle;

		for (uint32 j = 0; j < GfBladeAchievementLine_COUNT; ++j)
		{
			const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(QuestInfo.BladeId, j);

			if (AchievementData.SetId == 0)
			{
				continue;
			}

			for (const GfBladeAchievementQuestData& QuestData : AchievementData.Quests)
			{
				if (QuestData.QuestHandle.Id == QuestInfo.QuestId)
				{
					QuestHandle = QuestData.QuestHandle;

					break;
				}
			}

			if (QuestHandle)
			{
				break;
			}
		}

		if (not QuestHandle)
		{
			continue;
		}

		GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfDataQuest::GetNextQuestA(QuestHandle), 0);

		if (GfQuestTaskUtil::IsEnableCondition(TaskInfo))
		{
			if (GfQuestUtil::IsOrder(QuestHandle))
			{
				GfQuestTaskUtil::SetupOrderTask(QuestHandle);
			}

			GfDataFlags::Set(GfFlag1_KizunaRingQuestEnabled_Start, i, true);
		}
	}
}

void GfGameScene::SetRideOn(uint32 InPartyIndex)
{
	if (InPartyIndex == NO_INDEX)
	{
		return;
	}

	if (not IsRide(InPartyIndex))
	{
		return;
	}

	This->bRideRequest = not GfGameRide::TestRideOn();
}

bool GfGameScene::IsRide(uint32 InPartyIndex)
{
	if (InPartyIndex == NO_INDEX)
	{
		return false;
	}

	if (not IsRideParty(InPartyIndex))
	{
		return false;
	}

	GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(InPartyIndex));

	if (DriverObjAcc.IsBattle())
	{
		return false;
	}

	return true;
}

bool GfGameScene::IsRideObj(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetPartyIndex() == NO_INDEX)
	{
		return false;
	}

	return GfDataParty::IsRideChar(ObjAcc.GetId());
}

bool GfGameScene::IsRideParty(uint32 InPartyIndex)
{
	if (InPartyIndex != 0)
	{
		return false;
	}

	if (not GfDataParty::IsRideChar(GfDataParty::GetDriverId(InPartyIndex)))
	{
		return false;
	}

	GfDataObjAcc DriverDataAcc(GfObjType_Driver, GfDriverId_Nia);

	if (not GfDataParty::IsRideChar(DriverDataAcc.GetBladeId()))
	{
		return false;
	}

	return true;
}

bool GfGameScene::IsEnableRideCondition(uint32 InPartyIndex)
{
	if (InPartyIndex != 0)
	{
		return true;
	}

	if (GfGameRide::TestRideOn())
	{
		return false;
	}

	if (GfGameManager::IsPlayerDeadSequence())
	{
		return false;
	}

	GfObjAcc LeaderObjAcc(GfGameManager::GetPartyLeader());

	if (LeaderObjAcc.IsBattle())
	{
		return false;
	}

	if (LeaderObjAcc.GetPartyIndex())
	{
		return true;
	}

	if (not GfDataParty::IsRideChar(LeaderObjAcc.GetId()))
	{
		return true;
	}

	if (This->PlayerStateInfos[0].FieldFrameCounter < 3)
	{
		return false;
	}

	if (GfGameLayerPause::IsLayerPause(GfObjLayer_Game1))
	{
		return false;
	}

	return This->PlayerStateInfos[0].State != GfGameScenePlayerState_Air;
}

bool GfGameScene::IsDisableJumpForRide()
{
	if (IsFullscreenMenuAfter())
	{
		return true;
	}

	if (This->bDisableJumpForRide)
	{
		GfObjAcc LeaderObjAcc(GfGameParty::GetHandleDriver(0));

		if (not This->Flags.Test(GfGameSceneFlag_Battle) or LeaderObjAcc.IsBattle() or This->PlayerStateInfos[0].State == GfGameScenePlayerState_Air)
		{
			return true;
		}
	}

	return false;
}

bool GfGameScene::IsNeedFieldBladeChange(uint32 InPartyIndex)
{
	if (GfGameInsideBattleLock::IsActive())
	{
		return false;
	}

	if (GfManager::IsDestroyNow())
	{
		return false;
	}

	if (not GfPlayComWaitBattleEnd::IsActive() and GfGameManager::IsEvent(false))
	{
		return false;
	}

	GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(InPartyIndex));

	if (DriverObjAcc.IsBattle())
	{
		return false;
	}

	uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(InPartyIndex);

	if (BattleStartBladeSlot == NO_INDEX)
	{
		return false;
	}

	GfDataObjAcc DriverDataAcc(DriverObjAcc.GetHandle());

	return BattleStartBladeSlot != DriverDataAcc.GetCurrentBladeSlot();
}

void GfGameScene::UpdateFullscreenMenuAfter(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfPauseManager::IsPause(GfPauseFlag_Play) or GfPlayComEventFade::IsDisp())
	{
		This->FullscreenAfterElapsed = 0.0f;
	}
	else
	{
		This->FullscreenAfterElapsed += InUpdateInfo.ElapsedRealTime;
	}
}

bool GfGameScene::IsFullscreenMenuAfter()
{
	return This->FullscreenAfterElapsed < ml::FrameToTime(FS_FADE_DURATION * 2);
}

bool GfGameScene::IsOpenPreciousMenu()
{
	return This->PreciousMenuClearFrameCounter < 2;
}

bool GfGameScene::IsPlayEvent()
{
	return This->bPlayEvent;
}

void GfGameScene::RequestFieldBladeChange()
{
	if (not IsEnableFieldBladeChange())
	{
		return;
	}

	GfObjHandle DriverObjHandle = GfGameManager::GetPartyLeader();
	uint32 PartyIndex = GfGameParty::GetPartyIndex(DriverObjHandle);

	if (PartyIndex >= GF_PARTY_ACTIVE_MAX)
	{
		return;
	}

	GfDataObjAcc DriverDataAcc(DriverObjHandle);
	uint32 BladeSlot = DriverDataAcc.GetActiveBladeSlot();
	mm::InlineVector<uint32, GF_DRIVER_BLADE_SLOT_MAX> BladeIds;

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		uint32 BladeId = DriverDataAcc.GetBladeId(i);

		if (BladeId == GfBladeId_Homura and GfDataBlade::IsHikariCurrent() and GfDataBlade::IsActivateParty(GfBladeId_Hikari))
		{
			if (DriverDataAcc.GetActiveBladeSlot() == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				BladeSlot = i;
			}

			BladeId = GfBladeId_Hikari;
		}

		BladeIds.Add(BladeId);
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		BladeSlot = (BladeSlot + 1) % GF_DRIVER_BLADE_SLOT_MAX;

		uint32 BladeId = BladeIds[BladeSlot];

		if (BladeId and BladeId != GfBladeId_Pneuma and not GfDataBlade::IsDisableHomuraHikari(BladeId) and not GfDataBlade::IsDummyBlade(BladeId))
		{
			uint32 NewBladeSlot = GfDataDriver::GetBladeSlot(DriverDataAcc.GetId(), BladeId);

			GfPlayFactory::CreateResetBladeForBladeSwitch(PartyIndex, NewBladeSlot);

			break;
		}
	}
}

bool GfGameScene::IsEnableFieldBladeChange()
{
	return This->FieldBladeChangeElapsed >= 0.5f and GfGameManager::IsEnableOpenMainMenu() and GfGameManager::IsControlFree();
}

void GfGameScene::SetEnableCollisionVelocity(bool bInEnable)
{
	This->bEnableCollisionVelocity = bInEnable;
}

bool GfGameScene::IsEnableCollisionVelocity()
{
	return This->bEnableCollisionVelocity;
}

void GfGameScene::SetStopMainMenuOpenForGmk(bool bInEnable)
{
	This->bStopMainMenuOpenForGmk = bInEnable;
}

bool GfGameScene::IsStopMainMenuOpenForGmk()
{
	return This->bStopMainMenuOpenForGmk;
}

void GfGameScene::SetPneumaWeaponExtraMesh(bool bInEnable, float InFadeDuration)
{
	if (not GfGameManager::IsClearGame())
	{
		return;
	}

	uint32 PartyIndex = GfGameParty::GetPartyIndex(GfObjType_Driver, GfDriverId_Rex);

	if (PartyIndex == NO_INDEX)
	{
		return;
	}

	GfDataObjAcc BladeDataAcc(GfGameParty::GetHandleBlade(PartyIndex));

	if (BladeDataAcc.GetBladeId() != GfBladeId_Pneuma)
	{
		return;
	}

	GfSmallComPneumaParts::Create(PartyIndex, bInEnable, InFadeDuration);
}

void GfGameScene::UpdateAfterEvent(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsPlaySequenceClear())
	{
		This->AfterEventElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);
	}
	else
	{
		This->AfterEventElapsed = 0.0f;
	}
}

bool GfGameScene::IsAfterEvent()
{
	return This->AfterEventElapsed < 60.0f;
}

void GfGameScene::UpdatePartyMover()
{
	GfObjHandle MoverObjHandles[GF_PARTY_ACTIVE_MAX];

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		MoverObjHandles[i] = GfGameParty::GetHandleMover(i);
	}

	for (GfObjHandle MoverObjHandle : MoverObjHandles)
	{
		if (MoverObjHandle and not mm::Algo::Any(This->PartyMoverObjHandles, MoverObjHandle))
		{
			GfEventManager::CallPartyMover(MoverObjHandle, true);
		}
	}

	for (GfObjHandle PrevObjHandle : This->PartyMoverObjHandles)
	{
		if (PrevObjHandle and not mm::Algo::Any(MoverObjHandles, PrevObjHandle))
		{
			GfEventManager::CallPartyMover(PrevObjHandle, false);
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		This->PartyMoverObjHandles[i] = MoverObjHandles[i];
	}
}

void GfGameScene::EnterExtraControlForHanaJS(GfObjHandle InObjHandle)
{
	if (This->ExtraControlHanaJSHandles.IsFull())
	{
		return;
	}

	if (GfObjUtil::GetId(InObjHandle) != GfBladeId_HanaJS)
	{
		return;
	}

	if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle))
	{
		if (not GfObjUseIsEvent(ObjSetup->Use))
		{
			This->ExtraControlHanaJSHandles.Add(InObjHandle);
		}
	}
}

void GfGameScene::LeaveExtraControlForHanaJS(GfObjHandle InObjHandle)
{
	This->ExtraControlHanaJSHandles.Remove(InObjHandle);
}

void GfGameScene::UpdateExtraControlForHanaJS()
{
	for (GfObjHandle ObjHandle : This->ExtraControlHanaJSHandles)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.GetId() == GfBladeId_HanaJS)
		{
			uint32 EtcParamIndex = ObjAcc.GetEtcParamIndex("skin_line");

			if (EtcParamIndex != NO_INDEX and GfDataUtil::GetScenario() <= GF_SCENARIO(2, 33))
			{
				ObjAcc.ResetEtcParam(EtcParamIndex, 0.0f);
			}
		}
	}
}

void GfGameScene::CreateDriverAppendWire(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc.IsValidModel())
	{
		return;
	}

	GfObjHandle MountObjHandle = GfMountManager::GetObjHandle(InObjHandle, GfObjMountSlot_Belonging, GfObjMountType_In);

	if (GfObjUtil::GetType(MountObjHandle) != GfObjType_Driver)
	{
		return;
	}

	GfAppendWire* AppendWire = mm::New<GfAppendWire>(MM_TAG_ALLOC(GfMem_Program), MountObjHandle, InObjHandle);

	This->DriverAppendWires.Add(AppendWire);
}

void GfGameScene::DestroyDriverAppendWire(GfObjHandle InObjHandle)
{
	for (auto Iter = This->DriverAppendWires.Iter(); Iter; ++Iter)
	{
		GfAppendWire* AppendWire = *Iter;

		if (AppendWire->GetDriverObjHandle() == InObjHandle or AppendWire->GetWireObjHandle() == InObjHandle)
		{
			Iter.RemoveCurrent();

			mm::Delete(GfMem_Program, AppendWire);

			break;
		}
	}
}

void GfGameScene::UpdateDriverAppendWire(const fw::UpdateInfo& InUpdateInfo)
{
	for (GfAppendWire* AppendWire : This->DriverAppendWires)
	{
		AppendWire->Update(InUpdateInfo);
	}

	for (auto Iter = This->DriverAppendWires.Iter(); Iter; ++Iter)
	{
		GfAppendWire* AppendWire = *Iter;

		if (not GfObjUtil::IsValid(AppendWire->GetWireObjHandle()))
		{
			Iter.RemoveCurrent();

			mm::Delete(GfMem_Program, AppendWire);

			break;
		}
	}
}

GfAppendWire* GfGameScene::GetDriverAppendWire(GfObjHandle InObjHandle)
{
	for (GfAppendWire* AppendWire : This->DriverAppendWires)
	{
		if (AppendWire->GetDriverObjHandle() == InObjHandle or AppendWire->GetWireObjHandle() == InObjHandle)
		{
			return AppendWire;
		}
	}

	return nullptr;
}

bool GfGameScene::IsNeedResetBladeForBattleEnd()
{
	if (IsNeedResetBladeForMenuOpen())
	{
		return true;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfGameParty::GetDriverId(i) == GfDriverId_Rex and GfGameParty::GetBladeId(i) == GfBladeId_Pneuma)
		{
			return true;
		}
	}

	return false;
}

bool GfGameScene::IsNeedResetBladeForMenuOpen()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		uint32 BattleStartBladeSlot = GfGameParty::GetBattleStartBladeSlot(i);

		if (BattleStartBladeSlot != NO_INDEX)
		{
			GfDataObjAcc DriverDataAcc(GfGameParty::GetHandleDriver(i));

			if (BattleStartBladeSlot != DriverDataAcc.GetCurrentBladeSlot())
			{
				return true;
			}
		}
	}

	if (not GfGameManager::IsChangeNormalHomuraForce(GfBladeId_Homura))
	{
		GfObjAcc BladeObjAcc(GfGameParty::GetHandleBladeById(GfBladeId_Homura));

		if (BladeObjAcc.IsRebuild())
		{
			return true;
		}

		if (GfGameCondition::IsCondition(GfDataBlade::GetConditionId(GfBladeId_Homura)) and not GfGameUtil::IsCondBladeModel(GfBladeId_Homura))
		{
			return true;
		}
	}

	return false;
}

bool GfGameScene::IsResetBladePlay()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfPlayComResetBlade::IsPlaying(i))
		{
			return true;
		}
	}

	return false;
}

GfGameScene::GfGameScene()
{
	bUpdateOwnerBonus = true;

	GfSlowAttack::Build();

	CharacterSeCategoryHandle = GfSoundManager::CreateCategoryHandle();
	EnvCategoryHandle = GfSoundManager::CreateCategoryHandle();
	Event10150CategoryHandle = GfSoundManager::CreateCategoryHandle();

	EventPlayerStop.Type = GfGameScenePlayerStopType_Event;
	ResetBladePlayerStop.Type = GfGameScenePlayerStopType_ResetBlade;
	ArenaPlayerStop.Type = GfGameScenePlayerStopType_Arena;
}

GfGameScene::~GfGameScene()
{
	GfSoundManager::ReleaseCategoryHandle(CharacterSeCategoryHandle);
	GfSoundManager::ReleaseCategoryHandle(EnvCategoryHandle);
	GfSoundManager::ReleaseCategoryHandle(Event10150CategoryHandle);

	GfSlowAttack::Destroy();
}

void GfGameScene::StartPlayerStop(GFGameScenePlayerStopInfo& InStopInfo)
{
	if (InStopInfo.State != GFGameScenePlayerStopState_Wait)
	{
		SetPlayerStop(InStopInfo.Type, true);

		InStopInfo.State = GFGameScenePlayerStopState_Wait;
	}
}

void GfGameScene::EndPlayerStop(GFGameScenePlayerStopInfo& InStopInfo)
{
	if (PlayerStopBitmap.Test(InStopInfo.Type))
	{
		SetPlayerStop(InStopInfo.Type, false);

		GfGameManager::SetGmkTutorialMoverOk(false);
	}

	InStopInfo.State = GFGameScenePlayerStopState_None;
}

void GfGameScene::SetPlayerStop(GFGameScenePlayerStopInfo& InStopInfo, bool bInEnable)
{
	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	if (bInEnable)
	{
		StartPlayerStop(InStopInfo);
	}
	else
	{
		EndPlayerStop(InStopInfo);
	}
}

void GfGameScene::UpdatePlayerStop(GFGameScenePlayerStopInfo& InStopInfo)
{
	if (InStopInfo.State == GFGameScenePlayerStopState_Wait and GfGameManager::IsGmkTutorialMoverOk())
	{
		InStopInfo.State = GFGameScenePlayerStopState_Ok;
	}
}
