#include "GfGameManager.h"

#include "GfAssetManager.h"
#include "GfAutoTalkManager.h"
#include "GfBdat_CHR_DriverParam.h"
#include "GfDataAoc.h"
#include "GfDataBlade.h"
#include "GfDataDifficulty.h"
#include "GfDataDriver.h"
#include "GfDataEnemy.h"
#include "GfDataEvent.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataObjAcc.h"
#include "GfDataUtil.h"
#include "GfEventManager.h"
#include "GfFieldGimmick.h"
#include "GfFieldParts.h"
#include "GfFieldTime.h"
#include "GfFieldWeather.h"
#include "GfGameAchievement.h"
#include "GfGameArena.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameDepopMeterManager.h"
#include "GfGameEnv.h"
#include "GfGameEvent.h"
#include "GfGameInsideBattleLock.h"
#include "GfGameLayerPause.h"
#include "GfGameLookAt.h"
#include "GfGameMercenaries.h"
#include "GfGameObjManager.h"
#include "GfGamePad.h"
#include "GfGameParty.h"
#include "GfGamePlayerCamera.h"
#include "GfGamePlayerFormation.h"
#include "GfGamePlayerPicker.h"
#include "GfGamePlayerUniqueScheduler.h"
#include "GfGameRide.h"
#include "GfGameSalvage.h"
#include "GfGameScene.h"
#include "GfGameSpeed.h"
#include "GfGameState.h"
#include "GfGameTalk.h"
#include "GfGameTarget.h"
#include "GfGameUtil.h"
#include "GfGameUtilHana.h"
#include "GfGameVisible.h"
#include "GfGameVoice.h"
#include "GfItemBox.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfMenuFade.h"
#include "GfMenuManager.h"
#include "GfMenuObjTutorial.h"
#include "GfMountManager.h"
#include "GfObjAcc.h"
#include "GfObjPropertyPc.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfPauseManager.h"
#include "GfPlayComHoodHomuraEnterBattle.h"
#include "GfPlayComMenuPrecious.h"
#include "GfPlayComPlayerDead.h"
#include "GfPlayComQuestComplete.h"
#include "GfPlayComResetBlade.h"
#include "GfPlayComStartTutorial.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfReqSmallComManager.h"
#include "GfSaveData.h"
#include "GfSaveDataUtil.h"
#include "GfSequentialPlay.h"
#include "GfSmallCom.h"
#include "GfSmallComAccessTarget.h"
#include "GfSmallComChangeTarget.h"
#include "GfSmallComPopup.h"
#include "GfSoundManager.h"
#include "GfSummonEnemyManager.h"

#include "btl/AIUtility.h"
#include "btl/BattleChallengeManager.h"
#include "btl/BattleManager.h"
#include "btl/Utility.h"

#include "tl/TitleMain.h"

void GfGameManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	GfGameState::Update(InUpdateInfo);
	GfGameSpeed::Update(InUpdateInfo);
	GfGamePad::Update(InUpdateInfo);
	GfGameEnv::Update(InUpdateInfo);
	GfGameAchievement::Update(InUpdateInfo);
	GfGameObjManager::Update(InUpdateInfo);
	GfGameParty::Update(InUpdateInfo);
	GfQuestManager::Update(InUpdateInfo);
	GfGameMercenaries::Update(InUpdateInfo);

	if (not GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		GfGameScene::Update(InUpdateInfo);
	}

	GfGameEvent::Update(InUpdateInfo);
	GfGameTarget::Update(InUpdateInfo);

	if (not GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		GfGameSalvage::Update(InUpdateInfo);
		GfGameArena::Update(InUpdateInfo);
		GfAutoTalkManager::Update(InUpdateInfo);

		GfGamePlayerFormation::Update(InUpdateInfo);

		if (not GfGameState::TestStateFlag(GfGameStateFlag_Event))
		{
			GfGameVisible::Update(InUpdateInfo);
		}

		GfGamePlayerUniqueScheduler::Update(InUpdateInfo);
		GfGameInsideBattleLock::Update(InUpdateInfo);
	}

	GfGameDepopMeterManager::Update(InUpdateInfo.ElapsedGameTime);
	GfSummonEnemyManager::Update(InUpdateInfo.ElapsedGameTime);
	GfGameVoice::Update(InUpdateInfo);
	GfGamePlayerPicker::Update(InUpdateInfo);
}

void GfGameManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	GfSequentialPlay::PostUpdate(InUpdateInfo);
	GfGameObjManager::PostUpdate(InUpdateInfo);
	GfGameScene::PostUpdate(InUpdateInfo);
}

void GfGameManager::Clear()
{
	GfSmallComAccessTarget::Create(GfObjHandle());
	GfSmallComChangeTarget::Create(GfObjHandle());

	This->bLeaveGame = false;

	GfGameState::Clear();
	GfGameEnv::Clear();
	GfGameEvent::Clear();
	GfGameScene::Clear();
	GfGameSpeed::Clear();

	This->bDisableCameraPauseForTitle = false;
}

void GfGameManager::SetupGame()
{
	GfDataAoc::SetupGame();
	GfDataFlags::Set(GfFlag1_Version150, true);
	GfDataFlags::Set(GfFlag1_Version151, true);

	GfGameUtil::SetupGame();

	GfQuestManager::SetupGame();
	GfMenuManager::SetupGame();
	GfGameScene::SetupGame();
	GfSoundManager::SetupGame();
	GfGameArena::SetupGame();

	GfDataFlags::Set(GfFlag1_ClearGameAny, GfDataManager::GetGameData().GameClearCount != 0);
	GfDataFlags::Set(GfFlag1_NewGamePlus, false);
}

void GfGameManager::UpdateParams()
{
	if (not This)
	{
		return;
	}

	GfGameScene::UpdateParams();
}

void GfGameManager::SetFallbackControlMoverPosition(const mm::Vec3& InPosition)
{
	This->FallbackControlMoverPosition = InPosition;
}

void GfGameManager::SetState(GfGameStateType InState, bool bInKeepReserve)
{
	GfGameState::SetState(InState, bInKeepReserve);
}

void GfGameManager::SetMapId(uint32 InMapId, uint32 InMapJumpId)
{
	GfGameEnv::SetMapId(InMapId, InMapJumpId);
}

void GfGameManager::SetTarget(GfObjHandle InObjHandle)
{
	GfEventManager::CallTargetChange(InObjHandle);
}

void GfGameManager::SetAccessTarget(GfObjHandle InObjHandle)
{
	GfEventManager::CallTargetAccess(InObjHandle);
}

void GfGameManager::SetEnableCollisionVelocity(bool bInEnable)
{
	GfGameScene::SetEnableCollisionVelocity(bInEnable);
}

void GfGameManager::SetStopMainMenuOpenForGmk(bool bInEnable)
{
	GfGameScene::SetStopMainMenuOpenForGmk(bInEnable);
}

void GfGameManager::SetDisablePlayerCameraPauseForTitle(bool bInDisable)
{
	This->bDisableCameraPauseForTitle = bInDisable;
}

void GfGameManager::SetPneumaWeaponExtraMesh(bool bInEnable, float InFadeDuration)
{
	GfGameScene::SetPneumaWeaponExtraMesh(bInEnable, InFadeDuration);
}

void GfGameManager::SetGmkTutorialSequenceOk(bool bInEnable)
{
	GfGameScene::SetPlayerStop(GfGameScenePlayerStopType_TutorialSequence, bInEnable);
}

void GfGameManager::SetGmkTutorialMoverOk(bool bInEnable)
{
	GfGameScene::SetPlayerStop(GfGameScenePlayerStopType_TutorialMover, bInEnable);
}

void GfGameManager::SetStartGame()
{
	GfGameScene::SetGameStarting();
}

void GfGameManager::LeaveGame()
{
	This->bLeaveGame = true;

	GfGameEvent::FinishNewGameWait();
	GfGameEvent::Stop();
	GfGameScene::SetForceStopBattle(true);
}

void GfGameManager::EnterBattle(bool bInEnable)
{
	GfGameScene::EnterBattle(bInEnable);
}

void GfGameManager::DestroyBattleEnemy()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.IsBattle())
		{
			GfDataObjAcc DataAcc(ObjHandle);

			if (DataAcc.GetHp() != 0)
			{
				GfGameUtil::SetHpZero(ObjHandle);
			}
		}
	}
}

uint32 GfGameManager::GetMapId()
{
	return GfGameEnv::GetMapId();
}

uint32 GfGameManager::GetMapJumpId()
{
	return GfGameEnv::GetMapJumpId();
}

uint32 GfGameManager::GetMapZoneId()
{
	return GfDataMap::GetZoneId(GfGameEnv::GetMapId());
}

float GfGameManager::GetFieldSpeed(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameLayerPause::IsLayerPause(GfObjLayer_Field))
	{
		return 0.0f;
	}

	return InUpdateInfo.GameUpdateSpeed * GfGameSpeed::GetLayerSpeed(GfObjLayer_Field);
}

bool GfGameManager::IsFullscreenMenu()
{
	return GfMenuManager::IsOpenFullscreen();
}

bool GfGameManager::IsInnerState(GfGameStateType InState)
{
	return GfSequentialPlay::IsInnerState(InState);
}

bool GfGameManager::IsMapJump()
{
	return GfGameEnv::IsMapJump();
}

bool GfGameManager::IsMapJumpWithSaveData()
{
	return GfGameEnv::IsMapJumpWithSaveData();
}

bool GfGameManager::IsEvent(bool bInCheckInner)
{
	if (GfGameState::TestStateFlag(GfGameStateFlag_Event))
	{
		return true;
	}

	if (bInCheckInner and IsInnerState(GfGameStateType_Event))
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsEventWait()
{
	return GfGameState::GetState() == GfGameStateType_WaitEvent;
}

bool GfGameManager::IsGameOver()
{
	return mm::Math::IsWithin(GfDataUtil::GetScenario(), GF_SCENARIO(10, 34), GF_SCENARIO(10, 47));
}

bool GfGameManager::IsTalkOk()
{
	return GfGameScene::IsControlFree();
}

bool GfGameManager::IsTalking()
{
	if (GfGameScene::IsForcePlayerTalk())
	{
		return true;
	}

	if (GfGameState::TestStateFlag(GfGameStateFlag_Talk))
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsAutoTalkOk()
{
	return not GfGameScene::IsBattle() and not GfManager::IsExecModeTheater() and GfGameScene::IsControlFree();
}

bool GfGameManager::IsFading(uint8 InPriority)
{
	if (InPriority == UINT8_MAX)
	{
		for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
		{
			if (GfMenuManager::IsFading(i))
			{
				return true;
			}
		}
	}
	else
	{
		if (GfMenuManager::IsFading(InPriority))
		{
			return true;
		}

		if (GfReqSmallComManager::IsExistCommand(GfSmallComType_Fade))
		{
			return true;
		}
	}

	return false;
}

bool GfGameManager::IsFadeOut()
{
	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		if (GfMenuManager::GetFadeColor(i).A >= 0.9f)
		{
			return true;
		}
	}

	return false;
}

bool GfGameManager::IsFadeClear()
{
	if (not IsFadeOut() and not IsFading())
	{
		for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
		{
			if (GfMenuManager::GetFadeColor(i).A > 0.0f)
			{
				return false;
			}
		}

		return true;
	}

	return false;
}

bool GfGameManager::IsGameStarting()
{
	return GfGameScene::IsGameStarting();
}

bool GfGameManager::IsLeaveGame()
{
	if (This->bLeaveGame)
	{
		return true;
	}

	return GfManager::IsDestroyNow();
}

bool GfGameManager::IsGameObjEmpty()
{
	return GfGameObjManager::IsEmpty();
}

bool GfGameManager::IsAssetNumberInvalid()
{
	return GfAssetManager::GetPackInfoCount() >= 512;
}

bool GfGameManager::IsControlFree()
{
	return GfGameScene::IsControlFree();
}

bool GfGameManager::IsClearGame()
{
	return GfDataFlags::Get(GfFlag1_ClearGameContinue);
}

bool GfGameManager::IsEnableNamedRecord()
{
	return GfDataFlags::Get(GfFlag1_Version150) != 0 or GfDataAoc::IsInstalled(GfDataAocType_ChallengeModePack);
}

bool GfGameManager::IsField()
{
	if (not IsControlFree())
	{
		return false;
	}

	if (IsBattle())
	{
		return false;
	}

	return true;
}

bool GfGameManager::IsBattle()
{
	return GfGameScene::IsBattle();
}

bool GfGameManager::IsBattleStop()
{
	if (GfGameScene::IsBattleStop())
	{
		return true;
	}

	if (GfGameScene::IsBattle())
	{
		return false;
	}

	if (GfGameParty::GetBladeId(0) == GfBladeId_Homura)
	{
		GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(0));
		GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(0));

		if (BladeObjAcc.GetId() == GfBladeId_Homura and not DriverObjAcc.IsBattle() and BladeObjAcc.IsRebuild())
		{
			return true;
		}
	}

	return false;
}

bool GfGameManager::IsInvalidBattleStop()
{
	if (GfPlayComQuestComplete::IsActive())
	{
		return true;
	}

	if (GfGameScene::IsOpenPreciousMenu())
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsChangeNormalHomuraForce(uint32 InBladeId)
{
	if (InBladeId != GfBladeId_Homura)
	{
		return false;
	}

	if (GfPlayComHoodHomuraEnterBattle::GetPtr())
	{
		return true;
	}

	return GfGameArena::IsBattleNow();
}

bool GfGameManager::IsEnableHoodHomuraScenes()
{
	return not GfSequentialPlay::IsInnerState(GfGameStateType_ResetBlade) and not GfSequentialPlay::IsInnerState(GfGameStateType_PlayerDead);
}

bool GfGameManager::IsEnableHoodHomuraEnterBattle(bool bInFullCheck)
{
	if (GfGameScene::IsBattle())
	{
		return false;
	}

	GfObjHandle LeaderObjHandle = GfGamePlayerFormation::GetObjHandle(0);

	if (not LeaderObjHandle)
	{
		LeaderObjHandle = GetPartyLeader();
	}

	GfObjAcc DriverObjAcc(LeaderObjHandle);

	if (DriverObjAcc.GetType() != GfObjType_Driver
		or DriverObjAcc.GetId() != GfDriverId_Rex
		or GfDataDriver::GetBladeId(GfDriverId_Rex, NO_INDEX) != GfBladeId_Homura)
	{
		return false;
	}

	GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(0));

	if (BladeObjAcc.GetBladeId() != GfBladeId_Homura)
	{
		return false;
	}

	if (DriverObjAcc.IsBattle() or BladeObjAcc.IsRebuild() or not GfGameScene::IsPlayerWalkAndRun())
	{
		return false;
	}

	if (bInFullCheck and GfPlayComResetBlade::IsPlaying(0))
	{
		return false;
	}

	GfObjAcc TargetObjAcc(DriverObjAcc.GetTarget());

	if (TargetObjAcc.GetType() != GfObjType_Enemy)
	{
		return false;
	}

	if (bInFullCheck and not GfGameCondition::IsCondition(GfDataBlade::GetConditionId(BladeObjAcc.GetBladeId())))
	{
		return false;
	}

	if (not IsEnableOpenMainMenuSequence())
	{
		return false;
	}

	if (bInFullCheck and not IsEnableOpenMainMenu())
	{
		return false;
	}

	return true;
}

bool GfGameManager::IsBattleChallengeInstalled()
{
	return GfDataAoc::IsInstalled(GfDataAocType_ChallengeModePack);
}

bool GfGameManager::IsBattleChallengeActive()
{
	return GfGameArena::IsActive();
}

bool GfGameManager::IsEnableShulkFiorungField()
{
	return GfItemUtil::GetBoxItemCount(GfPreciousItemId_ShulkFiorungField) != 0;
}

bool GfGameManager::IsEnableElmaField()
{
	return GfItemUtil::GetBoxItemCount(GfPreciousExItemId_ElmaField) != 0;
}

bool GfGameManager::IsEnemyChangeBattleOk()
{
	if (GfGameScene::IsPlayerPauseForBattle())
	{
		return false;
	}

	if (GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GetControlMover()))
	{
		return PropertyPc->State != GfPropertyPcState_Wall;
	}

	return false;
}

bool GfGameManager::IsStopBattleSequence()
{
	if (not btl::BattleManager::GetPtr())
	{
		return true;
	}

	if (GfReqSmallComManager::IsExistCommand(GfSmallComType_PartyChange))
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsRoom()
{
	return GfGameEnv::IsRoom();
}

bool GfGameManager::IsNight()
{
	return GfFieldTime::GetTimeRangeDayNight() == GfTimeRange_Nighttime;
}

bool GfGameManager::IsBladeChange()
{
	return GfSequentialPlay::IsInnerState(GfGameStateType_ResetBlade);
}

bool GfGameManager::IsPlayerDead()
{
	return GfSequentialPlay::IsInnerState(GfGameStateType_PlayerDead);
}

bool GfGameManager::IsPlayerDeadSequence()
{
	return GfPlayComPlayerDead::IsDead();
}

bool GfGameManager::IsPlayerPause()
{
	return GfGameScene::IsPlayerPause();
}

bool GfGameManager::IsSalvage()
{
	return GfSequentialPlay::IsInnerState(GfGameStateType_Salvage);
}

bool GfGameManager::IsForceEventBgm()
{
	return GfGameScene::IsForceEventBgm();
}

bool GfGameManager::IsForceBossBattleBgm()
{
	return GfGameScene::IsForceBossBattleBgm();
}

bool GfGameManager::IsEnableSpecialBgm()
{
	if (not GfDataAoc::IsInstalled(GfDataAocType_ChallengeModePack))
	{
		return false;
	}

	return GfSaveDataUtil::GetValidOptionsData().SpecialBgm == 0;
}

bool GfGameManager::IsPlayerCameraPause()
{
	if (GfManager::IsDestroyNow())
	{
		return false;
	}

	if (This->bDisableCameraPauseForTitle)
	{
		return false;
	}

	if (IsFadeOut())
	{
		return true;
	}

	if (GfGameScene::IsPlayerCameraPause())
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsVibrationDisable()
{
	return GfGameScene::IsPlayEvent();
}

bool GfGameManager::IsLandmarkUIOk()
{
	if (not IsControlFree())
	{
		return false;
	}

	if (GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GetControlMover()))
	{
		switch (PropertyPc->State)
		{
			case GfPropertyPcState_Land:
			case GfPropertyPcState_Water:
			case GfPropertyPcState_Wall:
			case GfPropertyPcState_Slide:
				return not IsFadeOut();
			case GfPropertyPcState_Air:
				return PropertyPc->bLanding;
		}
	}

	return false;
}

bool GfGameManager::IsEnableOpenMainMenu()
{
	if (not IsEnableOpenMainMenuSequence())
	{
		return false;
	}

	if (not GfFieldGimmick::IsPointSavable())
	{
		return false;
	}

	if (IsStopMainMenuOpenForGmk())
	{
		return false;
	}

	if (IsBladeChange())
	{
		return false;
	}

	if (not btl::Utility::IsEnableEventStart())
	{
		return false;
	}

	if (GfGameScene::IsFullscreenMenuAfter())
	{
		return false;
	}

	if (GfGameScene::IsMaskMainMenu())
	{
		return false;
	}

	const GfGameScenePlayerStateInfo& PlayerStateInfo = GfGameScene::GetPlayerStateInfo(0);

	if (not mm::OneOf(PlayerStateInfo.State, GfGameScenePlayerState_None, GfGameScenePlayerState_Landing))
	{
		return false;
	}

	if (GfGameUtil::IsPartyMemberGetFieldDamage(0))
	{
		return false;
	}

	if (GfGameCondition::IsCondition(2592))
	{
		return false;
	}

	if (PlayerStateInfo.bSlide)
	{
		return false;
	}

	return true;
}

bool GfGameManager::IsEnableOpenMainMenuSequence()
{
	if (GfGameScene::IsGameStarting())
	{
		return false;
	}

	if (GfGameEnv::IsMapJump())
	{
		return false;
	}

	if (IsLeaveGame())
	{
		return false;
	}

	if (GfSequentialPlay::IsInnerPause(GfPauseFlag_Menu))
	{
		return false;
	}

	if (IsBattle())
	{
		return false;
	}

	if (IsControlMoverBattle())
	{
		return false;
	}

	GfDataObjAcc PartyLeaderDriverDataAcc(GetPartyLeader());

	if (PartyLeaderDriverDataAcc.IsValid() and PartyLeaderDriverDataAcc.GetHp() == 0)
	{
		return false;
	}

	if (IsSalvage())
	{
		return false;
	}

	if (GfGameScene::IsNeedResetBladeForMenuOpen())
	{
		return false;
	}

	return true;
}

bool GfGameManager::IsEnablePlayerDeadSequence()
{
	if (GfManager::IsExecModeTitle())
	{
		return false;
	}

	if (IsLeaveGame())
	{
		return false;
	}

	if (IsInnerState(GfGameStateType_PlayerDead))
	{
		return false;
	}

	if (IsInnerState(GfGameStateType_SkipTravel))
	{
		return false;
	}

	if (IsEvent(true))
	{
		return false;
	}

	if (GfQuestHandle CurrentQuestHandle = GfQuestManager::GetProgressCurrentQuest())
	{
		if (GfQuestTaskUtil::IsReduceHpObj(CurrentQuestHandle, GetPartyLeader()))
		{
			GfQuestManager::CheckTask(CurrentQuestHandle);

			return false;
		}
	}

	return true;
}

bool GfGameManager::IsEnableFieldAccess()
{
	if (IsBladeChange())
	{
		return false;
	}

	if (IsPlayerDead())
	{
		return false;
	}

	if (not IsEnableOpenMainMenuSequence())
	{
		return false;
	}

	GfObjHandle LeaderObjHandle = GfGameParty::GetHandleDriver(0);

	if (GfObjUtil::GetId(LeaderObjHandle) == GfDriverId_Nia)
	{
		if (GfGameScene::IsNeedFieldBladeChange(0))
		{
			return false;
		}

		if (GfDataDriver::GetBladeId(GfDriverId_Nia, NO_INDEX) == GfBladeId_Byakko and GfObjUtil::GetParentHandle(LeaderObjHandle) != GfGameParty::GetHandleBlade(0))
		{
			return false;
		}
	}

	return true;
}

bool GfGameManager::IsFieldLockMessageOk()
{
	return IsEnableFieldAccess() and GfGameScene::IsControlFree();
}

bool GfGameManager::IsEnableCreateBattleLock()
{
	return not GfSequentialPlay::IsInnerPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu);
}

bool GfGameManager::IsEnableGimmickPhantomDamage()
{
	return not GfSequentialPlay::IsInnerPause(GfPauseFlag_Play | GfPauseFlag_GameSe | GfPauseFlag_Time | GfPauseFlag_Menu);
}

bool GfGameManager::IsEnableFieldBattleTarget()
{
	GfObjAcc PartyLeaderDriverObjAcc(GetPartyLeader());

	if (PartyLeaderDriverObjAcc.IsBattle())
	{
		return true;
	}

	GfGameStateType NoTargetStates[] =
	{
		GfGameStateType_Menu,
		GfGameStateType_Salvage,
		GfGameStateType_GimmickTask,
		GfGameStateType_MapGimmick,
		GfGameStateType_Collect,
		GfGameStateType_TreasureBox,
		GfGameStateType_Talk,
		GfGameStateType_GimmickCamera,
		GfGameStateType_Jump,
		GfGameStateType_Warp,
		GfGameStateType_GimmickTutorial,
		GfGameStateType_Event,
	};

	for (uint32 i = 0; i < mm::CountOf(NoTargetStates); ++i)
	{
		if (GfSequentialPlay::IsInnerState(NoTargetStates[i]))
		{
			return false;
		}
	}

	return true;
}

bool GfGameManager::IsEnableFieldGetPrecious()
{
	return IsEnableOpenMainMenuSequence() and IsEnableOpenMainMenu();
}

GfGameDifficulty GfGameManager::GetBattleDifficulty()
{
	return (GfGameDifficulty)GfSaveDataUtil::GetValidOptionsData().Difficulty;
}

uint32 GfGameManager::GetBattleDifficultyParam(uint32 InParamId)
{
	return GfDataDifficulty::GetBattleDifficultyParam(GfSaveDataUtil::GetValidOptionsData(), InParamId);
}

bool GfGameManager::IsEnableAutoBattle()
{
	return GfSaveDataUtil::GetValidOptionsData().AutoBattle != 0;
}

bool GfGameManager::IsEnableAutoButtonChallenge()
{
	return GfSaveDataUtil::GetValidOptionsData().AutoButtonChallenges != 0;
}

bool GfGameManager::IsEnableEnemyAggression()
{
	return GfSaveDataUtil::GetValidOptionsData().EnemyAggression != 0;
}

bool GfGameManager::IsDisableUniqueIdle()
{
	switch (GfDataEvent::GetEventType(GfGameEvent::GetPlayEventId()))
	{
		case GfDataEventType_Field:
		case GfDataEventType_Story:
		case GfDataEventType_Cutscene:
		case GfDataEventType_Movie:
			return true;
	}

	if (not IsFadeClear())
	{
		return true;
	}

	if (IsBattle())
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsDisableJumpForRide()
{
	return GfGameScene::IsDisableJumpForRide();
}

bool GfGameManager::IsDisableAutoRun()
{
	return GfMenuManager::IsEnableQuestOpen();
}

bool GfGameManager::IsDisableDrawWeapon()
{
	if (GfPlayComResetBlade::IsPlaying(0))
	{
		return true;
	}

	GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(0));

	if (BladeObjAcc.IsRebuild())
	{
		return true;
	}

	if (IsEnableHoodHomuraEnterBattle(true))
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsDisableFieldDamage()
{
	if (not GfGameArena::IsBattleNow())
	{
		return false;
	}

	if (btl::BattleChallengeManager::IsResult())
	{
		return true;
	}

	return btl::BattleChallengeManager::IsWaveFinished() and btl::AIUtility::GetEnemyCount() == 0;
}

bool GfGameManager::IsWaitGmkPopForMapjump()
{
	if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
	{
		if (TitleMain->IsReturnToTitle())
		{
			return false;
		}

		if (TitleMain->GetTitleState() == tl::TitleState_ReturnToTitle)
		{
			return false;
		}
	}

	return true;
}

bool GfGameManager::IsPartyCreateForMapJump()
{
	return not GfManager::IsExecModeTitle();
}

bool GfGameManager::IsMapJumpOk()
{
	if (GfGameState::GetState() == GfGameStateType_MapJump)
	{
		return false;
	}

	if (GfGameState::GetStateReserve() == GfGameStateType_MapJump)
	{
		return false;
	}

	if (GfGameState::GetState() == GfGameStateType_SkipTravel)
	{
		return false;
	}

	if (GfGameState::GetStateReserve() == GfGameStateType_SkipTravel)
	{
		return false;
	}

	return true;
}

bool GfGameManager::IsPlayEvent()
{
	return GfGameScene::IsPlayEvent();
}

bool GfGameManager::IsPlayEventOk()
{
	if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(GetControlMover()))
	{
		switch (ObjPropertyPc->State)
		{
			case GfPropertyPcState_Land:
			case GfPropertyPcState_Water:
			case GfPropertyPcState_Slide:
				return IsControlFree();
			case GfPropertyPcState_Air:
				return ObjPropertyPc->bLanding;
		}
	}

	return false;
}

bool GfGameManager::IsPlaySequenceClear()
{
	return not GfSequentialPlay::IsPlay();
}

bool GfGameManager::IsPlayEnemyVoice()
{
	return GfGameVoice::IsPlayVoiceEnemy();
}

bool GfGameManager::IsPlayPartyMemberVoice()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfGameVoice::IsPlayVoice(GfGameParty::GetHandleDriver(i)))
		{
			return true;
		}

		if (GfGameVoice::IsPlayVoice(GfGameParty::GetHandleBlade(i)))
		{
			return true;
		}
	}

	return false;
}

bool GfGameManager::IsPlayEventHideCharacter(GfObjHandle InObjHandle)
{
	if (not IsPlayEvent())
	{
		return false;
	}

	GfObjAcc ObjAcc(InObjHandle);

	return not ObjAcc.IsDispAny();
}

bool GfGameManager::IsStopMainMenuOpenForGmk()
{
	return GfGameScene::IsStopMainMenuOpenForGmk();
}

bool GfGameManager::IsGmkTutorialOk()
{
	if (GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(GetControlMover()))
	{
		switch (ObjPropertyPc->State)
		{
			case GfPropertyPcState_Land:
				return IsControlFree() and mm::OneOf(GfGameState::GetStateReserve(), GfGameStateType_Control, GfGameStateType_GimmickTutorial);
			case GfPropertyPcState_Air:
				return ObjPropertyPc->bLanding;
		}
	}

	return false;
}

bool GfGameManager::IsGmkTutorialSequenceOk()
{
	if (GfGameScene::IsPlayerStop(GfGameScenePlayerStopType_TutorialSequence))
	{
		return true;
	}

	if (GfGameScene::IsPlayerStop(GfGameScenePlayerStopType_Event))
	{
		return true;
	}

	if (GfGameScene::IsPlayerStop(GfGameScenePlayerStopType_ResetBlade))
	{
		return true;
	}

	if (GfGameScene::IsPlayerStop(GfGameScenePlayerStopType_Arena))
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsGmkTutorialMoverOk()
{
	return GfGameScene::IsPlayerStop(GfGameScenePlayerStopType_TutorialMover);
}

bool GfGameManager::IsMetJiji()
{
	return GfGameCondition::IsCondition(CHR_DriverParam_ExtMountCond(GfDriverId_Rex));
}

bool GfGameManager::IsRexAwakening()
{
	return GfGameUtil::IsTrueRex();
}

bool GfGameManager::IsControlMoverBattle()
{
	GfObjAcc ControlMoverObjAcc(GetControlMover());

	return ControlMoverObjAcc.IsBattle();
}

bool GfGameManager::IsEnableCollisionVelocity()
{
	return GfGameScene::IsEnableCollisionVelocity();
}

bool GfGameManager::IsPartyMover(GfObjHandle InObjHandle)
{
	uint32 PartyIndex = GfObjUtil::GetPartyIndex(InObjHandle);

	return PartyIndex != NO_INDEX and GfGameParty::GetHandleMover(PartyIndex) == InObjHandle;
}

bool GfGameManager::IsBusyBladeCreateEvent()
{
	if (not GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		return false;
	}

	if (GfGameState::TestStateFlag(GfGameStateFlag_Event))
	{
		return true;
	}

	GfGameObjList* ObjList = GfGameObjManager::GetObjList(GfObjType_None);

	for (GfObjHandle ObjHandle : *ObjList)
	{
		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(ObjHandle))
		{
			if (GfObjUseIsUI(ObjSetup->Use))
			{
				GfObjAcc ObjAcc(ObjHandle);

				if (ObjAcc.GetAlpha() > 0.0f and ObjAcc.IsDispAny())
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfGameManager::IsElevatorMoveOk(uint32 InPartId)
{
	if (not IsControlFree())
	{
		return false;
	}

	if (GfObjPropertyPc* PropertyPc = GfObjUtil::GetPropertyPc(GetControlMover()))
	{
		if (PropertyPc->AttachParentObjHandle)
		{
			if (GfFieldParts::FindPartObjHandle(InPartId) == PropertyPc->AttachParentObjHandle)
			{
				return true;
			}
		}
	}

	return false;
}

bool GfGameManager::IsWeatherSe()
{
	return GfFieldWeather::IsWeatherSe();
}

bool GfGameManager::IsPlayerFinishBattleState()
{
	GfDataObjAcc LeaderDataAcc(GfGameParty::GetLeader());

	if (LeaderDataAcc.GetId() == GfDriverId_Nia and LeaderDataAcc.GetBladeId() == GfBladeId_Byakko)
	{
		return true;
	}

	return false;
}

bool GfGameManager::IsExecTutorial()
{
	return GfMenuObjTutorial::IsWaiting() or GfPlayComStartTutorial::IsDisp();
}

bool GfGameManager::IsEventTutorial(uint32 InEventId)
{
	return not InEventId or mm::Math::IsWithin(InEventId, 30255, 30258);
}

bool GfGameManager::IsExecQuestComplete()
{
	return GfPlayComQuestComplete::IsActive();
}

bool GfGameManager::IsExistBossEnemy()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		if (GfDataEnemy::IsBoss(GfObjUtil::GetId(ObjHandle)))
		{
			return true;
		}
	}

	return false;
}

bool GfGameManager::IsExistBossEnemyWithHp()
{
	for (GfObjHandle ObjHandle : *GfGameObjManager::GetObjList(GfObjType_Enemy))
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (ObjAcc.IsBattle())
		{
			GfDataObjAcc DataAcc(ObjHandle);

			if (GfDataEnemy::IsBoss(DataAcc.GetId()) or DataAcc.GetId() == GfEnemyArrangeId_DonAuraGarlus)
			{
				if (DataAcc.GetHp() != 0 and DataAcc.GetHp() < DataAcc.GetHpMax())
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool GfGameManager::IsEnableRoomForHikariSpAttack()
{
	return GfGameScene::IsEnableRoomForHikariSpAttack();
}

bool GfGameManager::IsStopEnemyAttack()
{
	return GfGameScene::IsStopEnemyAttack();
}

bool GfGameManager::IsDispQuestCompleteMenu()
{
	return GfPlayComQuestComplete::IsDisp();
}

bool GfGameManager::IsDispPreciousMenu()
{
	return GfPlayComMenuPrecious::IsDisp();
}

GfObjHandle GfGameManager::GetPartyLeader()
{
	GfObjHandle LeaderDriverObjHandle = GfGameParty::GetLeader();
	GfObjAcc LeaderDriverObjAcc(LeaderDriverObjHandle);

	if (LeaderDriverObjAcc)
	{
		if (GfGameObjManager::IsValidGameObj(LeaderDriverObjHandle, true) or GfGameObjManager::IsEnterGameObj(LeaderDriverObjHandle))
		{
			return LeaderDriverObjHandle;
		}
		else if (LeaderDriverObjAcc.IsLayerPause() and GfObjUtil::IsUpdate(LeaderDriverObjHandle))
		{
			return LeaderDriverObjHandle;
		}
	}

	return GfObjHandle();
}

GfObjHandle GfGameManager::GetControlMover()
{
	if (GfObjHandle ObjHandle = GfGamePlayerFormation::GetObjHandle(0))
	{
		return ObjHandle;
	}

	return GetPartyLeader();
}

mm::Vec3 GfGameManager::GetControlMoverPosition()
{
	GfObjAcc ObjAcc(GetControlMover());

	if (not ObjAcc.IsValidTransform())
	{
		return This->FallbackControlMoverPosition;
	}

	return ObjAcc.GetWorldTransform().Position;
}

mm::Vec3 GfGameManager::GetControlMoverRotation()
{
	GfObjAcc ObjAcc(GetControlMover());

	if (not ObjAcc.IsValidTransform())
	{
		return mm::Vec3::Zero;
	}

	return mm::Quat::ToRollPitchYaw(ObjAcc.GetWorldTransform().Rotation);
}

const GfOwnerBonus& GfGameManager::GetOwnerBonus()
{
	return GfGameScene::GetOwnerBonus();
}

GfDeadType GfGameManager::GetDeadType()
{
	return GfGameScene::GetDeadType();
}

GfGameManager::GfGameManager()
{
	GfEventManager::AddListener(this);

	GfGameState::Build();
	GfGameLayerPause::Build();
	GfGameSpeed::Build();
	GfGameEnv::Build();
	GfGamePad::Build();
	GfGameCondition::Build();
	GfGameObjManager::Build();
	GfMountManager::Build();
	GfGameParty::Build();
	GfItemBox::Build();
	GfQuestManager::Build();
	GfGameMercenaries::Build();
	GfGameTalk::Build();
	GfGameEvent::Build();
	GfGameTarget::Build();
	GfGameSalvage::Build();
	GfGameArena::Build();
	GfSequentialPlay::Build();
	GfAutoTalkManager::Build();
	GfGamePlayerFormation::Build();
	GfGameAchievement::Build();
	GfGameBladeKizunaRing::Build();
	GfGameVisible::Build();
	GfGamePlayerUniqueScheduler::Build();
	GfGameScene::Build();
	GfGameDepopMeterManager::Build();
	GfSummonEnemyManager::Build();
	GfGamePlayerCamera::Build();
	GfGameRide::Build();
	GfGameVoice::Build();
	GfGameInsideBattleLock::Build();
	GfGamePlayerPicker::Build();
	GfGameLookAt::Build();

	GfQuestManager::AddEventListener(this);

	GfMenuManager::InitOptionsData(GfDataManager::GetOptionsData());

	GfDataAoc::SetupGame();
}

GfGameManager::~GfGameManager()
{
	GfGameLayerPause::ClearAll();

	if (not GfGameObjManager::IsEmpty())
	{
		GfSleepTicks();
	}

	if (GfGameState::GetState() != GfGameStateType_Control)
	{
		GfSleepTicks();
	}

	GfGameState::SetState(GfGameStateType_Destroy, false);

	GfQuestManager::RemoveEventListener(this);
	GfGameLookAt::Destroy();
	GfGamePlayerPicker::Destroy();
	GfGameInsideBattleLock::Destroy();
	GfGameVoice::Destroy();
	GfGameRide::Destroy();
	GfGamePlayerCamera::Destroy();
	GfSummonEnemyManager::Destroy();
	GfGameDepopMeterManager::Destroy();
	GfGameScene::Destroy();
	GfGamePlayerUniqueScheduler::Destroy();
	GfGameVisible::Destroy();
	GfGameBladeKizunaRing::Destroy();
	GfGameAchievement::Destroy();
	GfGamePlayerFormation::Destroy();
	GfAutoTalkManager::Destroy();
	GfSequentialPlay::Destroy();
	GfGameArena::Destroy();
	GfGameSalvage::Destroy();
	GfGameTarget::Destroy();
	GfGameEvent::Destroy();
	GfGameTalk::Destroy();
	GfGameMercenaries::Destroy();
	GfItemBox::Destroy();
	GfQuestManager::Destroy();
	GfGameParty::Destroy();
	GfMountManager::Destroy();
	GfGameObjManager::Destroy();
	GfGameCondition::Destroy();
	GfGamePad::Destroy();
	GfGameEnv::Destroy();
	GfGameSpeed::Destroy();
	GfGameLayerPause::Destroy();
	GfGameState::Destroy();

	GfEventManager::RemoveListener(this);
}

void GfGameManager::IGfEvent_OpenMainMenu()
{
	GfGameScene::Event_OpenMainMenu();
}

void GfGameManager::IGfEvent_OpenPortal()
{
	GfGameScene::Event_OpenPortal();
}

void GfGameManager::IGfEvent_ChangeGameDifficulty()
{
	GfGameScene::Event_ChangeGameDifficulty();
}

void GfGameManager::IGfEvent_Buy(uint32 InItemId, uint32 InCount, uint32 InShopId)
{
	GfGameScene::Event_Buy(InItemId, InCount, InShopId);
}

void GfGameManager::IGfEvent_ReleaseDriverArts(uint32 InDriverId, uint32 InArtsId, bool bInPopup)
{
	if (bInPopup)
	{
		GfSmallComPopup::CreateArts(InDriverId, InArtsId);
	}
}

void GfGameManager::IGfEvent_HikariCurrent(bool bInEnable)
{
	GfGameScene::Event_HikariCurrent(bInEnable);
}

void GfGameManager::IGfEvent_GameState(GfGameStateType InPrevState, GfGameStateType InState)
{
	GfGameEnv::Event_GameState(InPrevState, InState);
}

void GfGameManager::IGfEvent_PartyMemberOk(bool bInOk, uint32 InPartyIndex)
{
	GfGameParty::Event_PartyMemberOk(bInOk, InPartyIndex);
}

void GfGameManager::IGfEvent_ItemAdd(uint32 InItemId, int32 InCount)
{
	GfGameAchievement::Event_ItemAdd(InItemId, InCount);
	GfQuestManager::Event_ItemAdd(InItemId, InCount);
	GfGameScene::Event_ItemAdd(InItemId, InCount);
}

void GfGameManager::IGfEvent_EquipDriverAccessory(uint32 InDriverId, uint32 InSlotIndex)
{
	GfGameScene::Event_EquipDriverAccessory(InDriverId, InSlotIndex);
}

void GfGameManager::IGfEvent_EquipBladeOrb(uint32 InBladeId, uint32 InSlotIndex)
{
	GfGameScene::Event_EquipBladeOrb(InBladeId, InSlotIndex);
}

void GfGameManager::IGfEvent_EquipHanaSkill(uint32 InBladeId, uint32 InSlotIndex, bool bInEx)
{
	GfGameScene::Event_EquipHanaSkill(InBladeId, InSlotIndex, bInEx);
}

void GfGameManager::IGfEvent_EquipDriverOutfit(uint32 InDriverId)
{
	GfGameScene::Event_EquipDriverOutfit(InDriverId);
}

void GfGameManager::IGfEvent_EquipBladeOutfit(uint32 InBladeId)
{
	GfGameScene::Event_EquipBladeOutfit(InBladeId);
}

void GfGameManager::IGfEvent_MercenariesMissionState(uint32 InMissionId, GfMercenariesMissionState InState, GfMercenariesMissionState InPrevState)
{
	GfGameAchievement::Event_MercenariesMissionState(InMissionId, InState, InPrevState);
	GfGameScene::Event_MercenariesMissionState(InMissionId, InState, InPrevState);
	GfQuestManager::Event_MercenariesMissionState(InMissionId, InState, InPrevState);
	GfGameMercenaries::Event_MercenariesMissionState(InMissionId, InState, InPrevState);
}

void GfGameManager::IGfEvent_DriverLevel(uint32 InDriverId, uint32 InLevel, uint32 InPrevLevel)
{
	GfGameScene::Event_DriverLevel(InDriverId, InLevel, InPrevLevel);
}

void GfGameManager::IGfEvent_DriverActivate(uint32 InDriverId, GfActivateType InPrevType, GfActivateType InType)
{
	GfGameScene::Event_DriverActivate(InDriverId, InPrevType, InType);
}

void GfGameManager::IGfEvent_BladeActivate(uint32 InBladeId, GfActivateType InPrevType, GfActivateType InType)
{
	if (InPrevType == GfActivateType_Unuse and InType != GfActivateType_Unuse)
	{
		GfGameBladeKizunaRing::OrderAchievement(InBladeId);
	}

	GfGameAchievement::Event_BladeActivate(InBladeId, InPrevType, InType);
	GfGameScene::Event_BladeActivate(InBladeId, InPrevType, InType);
}

void GfGameManager::IGfEvent_BladeUnselect(uint32 InBladeId, bool bInEnable)
{
	GfGameScene::Event_BladeUnselect(InBladeId, bInEnable);
}

void GfGameManager::IGfEvent_BladeEnable(uint32 InBladeId)
{
	GfGameUtilHana::SetupDefaultParts(InBladeId);

	if (InBladeId == GfBladeId_Kubira_Powered and not GfDataBlade::GetCreatorDriverId(InBladeId))
	{
		GfDataBlade::SetCreatorDriverId(InBladeId, GfDataBlade::GetCreatorDriverId(GfBladeId_Kubira));
	}

	if (not GfDataBlade::GetBornTime(InBladeId))
	{
		GfDataBlade::SetBornTime(InBladeId, GfFieldTime::GetElapsedTime().Value);
	}
}

void GfGameManager::IGfEvent_GameObjEnter(GfObjHandle InObjHandle)
{
	GfMountManager::Event_GameObjEnter(InObjHandle);
	GfGameParty::Event_GameObjEnter(InObjHandle);
	GfGameScene::Event_GameObjEnter(InObjHandle);
}

void GfGameManager::IGfEvent_GameObjLeave(GfObjHandle InObjHandle)
{
	GfGameScene::Event_GameObjLeave(InObjHandle);
	GfGameParty::Event_GameObjLeave(InObjHandle);
	GfMountManager::Event_GameObjLeave(InObjHandle);
}

void GfGameManager::IGfEvent_PartyChange()
{
	GfGameScene::Event_PartyChange();
}

void GfGameManager::IGfEvent_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex)
{
	GfGameParty::Event_BladeChange(InObjHandle, InPrevIndex, InIndex);
}

void GfGameManager::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	GfQuestManager::Event_PlayEvent(InType, InEventId);
	GfGameEvent::Event_PlayEvent(InType, InEventId);
	GfGameEnv::Event_PlayEvent(InType, InEventId);
	GfGameScene::Event_PlayEvent(InType, InEventId);
}

void GfGameManager::IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	GfGameLayerPause::Event_Pause(InRemovedFlags, InAddedFlags);
	GfGameEvent::Event_Pause(InRemovedFlags, InAddedFlags);

	if (InAddedFlags & GfPauseFlag_Global)
	{
		GfGameSpeed::SetGlobalSpeed(0.0f);
	}

	if (InRemovedFlags & GfPauseFlag_Global)
	{
		GfGameSpeed::SetGlobalSpeed(1.0f);
	}
}

void GfGameManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	GfGameEnv::Event_MapJump(InType, InParams);
	GfGameScene::Event_MapJump(InType, InParams);
	GfGameVoice::Event_MapJump(InType, InParams);
	GfQuestManager::Event_MapJump(InType, InParams);
	GfGameMercenaries::Event_MapJump(InType, InParams);
}

void GfGameManager::IGfEvent_BattleStart()
{
	GfGameScene::Event_BattleStart();
}

void GfGameManager::IGfEvent_BattleEnd()
{
	GfGameScene::Event_BattleEnd();
	GfQuestManager::Event_BattleEnd();
}

void GfGameManager::IGfEvent_ScenarioFlagChange(uint32 InValue, uint32 InPrevValue)
{
	GfGameScene::Event_ScenarioFlagChange(InValue, InPrevValue);
}

void GfGameManager::IGfEvent_SalvageStateChange(GfSalvageStateType InType)
{
	if (InType == GfSalvageStateType_Finish)
	{
		GfDataFlags::Add(GfFlag16_SalvageCount, 1);
	}
}

void GfGameManager::IGfEvent_WeatherChange(GfWeatherType InWeatherType, GfWeatherType InPrevWeatherType)
{
	GfGameScene::Event_WeatherChange(InWeatherType, InPrevWeatherType);
	GfQuestManager::Event_WeatherChange(InWeatherType, InPrevWeatherType);
}

void GfGameManager::IGfEvent_TimeRangeChange(GfTimeRange InTimeRange)
{
	GfGameScene::Event_TimeRangeChange(InTimeRange);
	GfQuestManager::Event_TimeRangeChange(InTimeRange);
}

void GfGameManager::IGfQuestEvent_OrderQuest(GfQuestHandle InQuestHandle)
{
	GfGameMercenaries::QuestEvent_OrderQuest(InQuestHandle);
}

void GfGameManager::IGfQuestEvent_CompleteQuest(GfQuestHandle InQuestHandle, GfQuestState InState)
{
	GfGameMercenaries::QuestEvent_CompleteQuest(InQuestHandle, InState);
	GfGameBladeKizunaRing::CompleteQuest(InQuestHandle);
	GfGameScene::QuestEvent_CompleteQuest(InQuestHandle, InState);
}

void GfGameManager::IGfQuestEvent_CompleteChildQuest(GfQuestHandle InQuestHandle)
{
	if (InQuestHandle.Id == 210 and GfDataUtil::GetScenario() == GF_SCENARIO(8, 24))
	{
		if (not GfGameScene::IsForceBossBattleBgm())
		{
			GfGameScene::SetForceBossBattleBgm(true);
		}
	}
}
