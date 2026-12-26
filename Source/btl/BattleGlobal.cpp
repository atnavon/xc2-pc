#include "BattleGlobal.h"

#include "ArtsData.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "DataManager.h"
#include "ShakeCameraElementAxis.h"
#include "ShakeCameraElementRandom.h"
#include "ShakeCameraManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "bdat/Sheet.h"

#include "fw/Camera.h"
#include "fw/EffectKizunaManager.h"
#include "fw/EffectManager.h"
#include "fw/ParamList.h"

#include "gf/GfBdat_BTL_Arts_Dr.h"
#include "gf/GfBdat_BTL_ElementalCombo.h"
#include "gf/GfBdat_BTL_MapRev.h"
#include "gf/GfBdat_BTL_SE.h"
#include "gf/GfBdat_BTL_SpSkill.h"
#include "gf/GfBdat_BTL_UCDirect.h"
#include "gf/GfBdat_BTL_UniteCombo.h"
#include "gf/GfBdat_MNU_Tutorial.h"
#include "gf/GfBdat_MSG_btl_arts_bl_ms.h"
#include "gf/GfBdat_MSG_btl_arts_blsp_ms.h"
#include "gf/GfBdat_MSG_btl_arts_en_ms.h"
#include "gf/GfBdat_RSC_BgmCondition.h"
#include "gf/GfComDynamics.h"
#include "gf/GfComEffectCaster.h"
#include "gf/GfDataUtil.h"
#include "gf/GfEnvCommon.h"
#include "gf/GfFieldBgm.h"
#include "gf/GfFusionComboCamera.h"
#include "gf/GfGameEvent.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameScene.h"
#include "gf/GfGameSpeed.h"
#include "gf/GfGameTarget.h"
#include "gf/GfGameUtil.h"
#include "gf/GfManager.h"
#include "gf/GfMenuObjBattleChallengeTelop.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuObjVision.h"
#include "gf/GfMenuReference.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSlowAttack.h"
#include "gf/GfSmallComAddItem.h"
#include "gf/GfSoundManager.h"

#include "mm/Bitmap.h"

static constexpr float JINGLE_FADE_TIME = 0.7f;

void btl::BattleGlobal::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	This->HealPotionExtraDuration = 0.0f;

	This->OnceSeBitmap.Clear();

	bool bEvent = GfGameManager::IsPlayEvent();

	This->Flags.Set(btl::BattleGlobalFlag_Event, bEvent);
	This->PartyLeaderObjHandle = GfGameManager::GetPartyLeader();
	This->ControlCharacterObjHandle = This->PartyLeaderObjHandle;

	if (btl::ChainAttackManager::IsProc(false))
	{
		uint32 ChainAttackGroupIndex = btl::ChainAttackManager::GetGroupIndex();

		if (ChainAttackGroupIndex != NO_INDEX)
		{
			This->ControlCharacterObjHandle = GfGameParty::GetHandleDriver(ChainAttackGroupIndex);
		}
	}

	SetupDifficultyData(GfGameManager::GetBattleDifficulty());

	This->Flags.Set(btl::BattleGlobalFlag_EnableAutoBattle, GfGameManager::IsEnableAutoBattle());
	This->Flags.Set(btl::BattleGlobalFlag_AutoButtonChallenge, GfGameManager::IsEnableAutoButtonChallenge());

	if (This->Flags.Test(btl::BattleGlobalFlag_QuestEventEnemy))
	{
		if (bEvent or (not IsBattle() and not GfGameManager::IsBattleStop()))
		{
			This->Flags.Clear(btl::BattleGlobalFlag_QuestEventEnemy);
		}
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_PutAwayWeapon))
	{
		if (bEvent or not GfGameManager::IsBattleStop())
		{
			This->Flags.Clear(btl::BattleGlobalFlag_PutAwayWeapon);
		}
	}

	if (not This->Flags.Test(btl::BattleGlobalFlag_QuestEventEnemy))
	{
		This->Flags.Clear(btl::BattleGlobalFlag_HpLimitQuest);
	}

	This->Flags.Set(btl::BattleGlobalFlag_TutorialMenu, GfGameManager::IsExecTutorial() or btl::UIManager::IsTutorialPause());

	if (This->Flags.Test(btl::BattleGlobalFlag_TutorialMenu))
	{
		if (IsBattle() and GfGameManager::IsExecTutorial())
		{
			SetPause(btl::PauseType_TutorialMenu, true);
		}
	}
	else
	{
		SetPause(btl::PauseType_TutorialMenu, false);
	}

	This->Flags.Set(btl::BattleGlobalFlag_QuestCompleteMenu, GfGameManager::IsDispQuestCompleteMenu());

	if (This->Flags.Test(btl::BattleGlobalFlag_QuestCompleteMenu))
	{
		SetPause(btl::PauseType_QuestCompleteMenu, true);
	}
	else
	{
		SetPause(btl::PauseType_QuestCompleteMenu, false);
	}

	This->Flags.Set(btl::BattleGlobalFlag_PreciousMenu, GfGameManager::IsDispPreciousMenu());

	if (This->Flags.Test(btl::BattleGlobalFlag_PreciousMenu))
	{
		SetPause(btl::PauseType_PreciousMenu, true);
	}
	else
	{
		SetPause(btl::PauseType_PreciousMenu, false);
	}

	This->Flags.Set(btl::BattleGlobalFlag_Room, GfGameManager::IsRoom());

	This->MoveYMin = -10.0f;

	if (const GfEnvSensorParams* EnvSensorParams = GfManager::GetParamList(GfParamList_Env)->GetParam<GfEnvSensorParams>(GfParamEnv_Sensor))
	{
		This->MoveYMin = -EnvSensorParams->SearchVertDown + 0.1f;
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_AwakeningOrder) or This->AwakeningOrderRemaining >= 0.0f)
	{
		if (btl::Utility::IsEnableAwakening(btl::CharacterHandle()))
		{
			if (This->AwakeningOrderRemaining >= 0.0f)
			{
				This->AwakeningOrderRemaining -= InUpdateInfo.ElapsedGameTime;

				if (This->AwakeningOrderRemaining <= 0.0f)
				{
					This->AwakeningOrderRemaining = -1.0f;
					This->Flags.Set(btl::BattleGlobalFlag_AwakeningOrder);
				}
			}
		}
		else
		{
			This->AwakeningOrderRemaining = -1.0f;
			This->Flags.Clear(btl::BattleGlobalFlag_AwakeningOrder);
		}
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_MindEyeOrder) or This->MindEyeOrderRemaining >= 0.0f)
	{
		if (btl::Utility::IsEnableMindEye())
		{
			if (This->MindEyeOrderRemaining >= 0.0f)
			{
				This->MindEyeOrderRemaining -= InUpdateInfo.ElapsedGameTime;

				if (This->MindEyeOrderRemaining <= 0.0f)
				{
					This->MindEyeOrderRemaining = -1.0f;
					This->Flags.Set(btl::BattleGlobalFlag_MindEyeOrder);
				}
			}
		}
		else
		{
			CancelMindEyeOrder();
		}
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_OCGOrder) or This->OCGOrderRemaining >= 0.0f)
	{
		if (btl::Utility::IsEnableOCG())
		{
			if (This->OCGOrderRemaining >= 0.0f)
			{
				This->OCGOrderRemaining -= InUpdateInfo.ElapsedGameTime;

				if (This->OCGOrderRemaining <= 0.0f)
				{
					This->OCGOrderRemaining = -1.0f;
					This->Flags.Set(btl::BattleGlobalFlag_OCGOrder);
				}
			}
		}
		else
		{
			CancelOCGOrder();
		}
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_Awakening))
	{
		This->AwakeningElapsed += InUpdateInfo.ElapsedGameTime;
	}
	else
	{
		This->AwakeningElapsed = 0.0f;
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_ScoutEnemy))
	{
		This->ScoutEnemyRemaining = btl::BalanceAccess::GetReturnHomeScoutDuration();
		This->Flags.Set(btl::BattleGlobalFlag_ScoutEnemyActive);
	}
	else if (This->ScoutEnemyRemaining >= 0.0f)
	{
		This->ScoutEnemyRemaining -= InUpdateInfo.ElapsedGameTime;

		if (This->ScoutEnemyRemaining <= 0.0f)
		{
			This->ScoutEnemyRemaining = -1.0f;
			This->Flags.Clear(btl::BattleGlobalFlag_ScoutEnemyActive);
		}
	}

	This->bRally = This->bPendingRally;
	This->bPendingRally = false;

	This->Flags.Set(btl::BattleGlobalFlag_HikariSpAttackEnable, GfGameManager::IsEnableRoomForHikariSpAttack() and not btl::CharacterManager::IsExistInvalidHikariSpAttack());

	if (not This->Flags.Test(btl::BattleGlobalFlag_AlwaysAwakening))
	{
		This->Flags.Set(btl::BattleGlobalFlag_AlwaysAwakening, btl::CharacterManager::IsExistAlwaysAwakening());
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_AlwaysAwakening))
	{
		This->Flags.Set(btl::BattleGlobalFlag_Awakening);
		This->Flags.Set(btl::BattleGlobalFlag_AwakeningFinished);
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_MainTarget))
	{
		if (IsBattle() or btl::CharacterManager::IsExistBattlePlayer())
		{
			if (IsRally() or (btl::BattleChallengeManager::IsProc() and btl::BattleChallengeManager::IsEnableOperate()))
			{
				if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
				{
					This->MainTargetObjHandle = ControlCharacter->GetTargetObjHandle();
				}
			}

			if (This->MainTargetObjHandle and not btl::CharacterManager::GetCharacterHandle(This->MainTargetObjHandle))
			{
				This->MainTargetObjHandle = GfObjHandle();
			}
		}
		else
		{
			This->Flags.Clear(btl::BattleGlobalFlag_MainTarget);
			This->MainTargetObjHandle = GfObjHandle();
		}
	}
	else
	{
		if (IsBattle() or IsRally())
		{
			This->Flags.Set(btl::BattleGlobalFlag_MainTarget);

			if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
			{
				This->MainTargetObjHandle = ControlCharacter->GetTargetObjHandle();
			}
		}
		else
		{
			if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
			{
				if (ControlCharacter->IsHitAnyTarget())
				{
					This->Flags.Set(btl::BattleGlobalFlag_MainTarget);
					This->MainTargetObjHandle = ControlCharacter->GetAttackTargetObjHandle();
				}
				else if (IsPlayerAutoOperate() and ControlCharacter->IsBattle())
				{
					This->Flags.Set(btl::BattleGlobalFlag_MainTarget);
					This->MainTargetObjHandle = ControlCharacter->GetTargetObjHandle();
				}
			}
		}
	}

	if (GfGameManager::IsBattleStop() or IsMenu() or btl::ChainAttackManager::IsProc(true))
	{
		This->Flags.Clear(btl::BattleGlobalFlag_Shift);
	}
	else
	{
		if (This->Flags.Test(btl::BattleGlobalFlag_TargetLock))
		{
			This->Flags.Clear(btl::BattleGlobalFlag_Shift);
		}
		else if (not This->Flags.Test(btl::BattleGlobalFlag_Shift))
		{
			This->Flags.Set(btl::BattleGlobalFlag_Shift, This->Flags.Test(btl::BattleGlobalFlag_ShiftPending));
		}
	}

	if (This->ElementalComboImmortalObjHandle
		and This->ElementalComboImmortalObjHandle != btl::DataManager::GetPermitTargetObjHandle()
		and This->ElementalComboImmortalObjHandle != This->ElementalComboCameraTargetObjHandle)
	{
		This->ElementalComboImmortalObjHandle = GfObjHandle();
	}
}

void btl::BattleGlobal::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateMapRev();

	if (IsBattle())
	{
		uint32 Money = GfDataUtil::GetMoney();

		if (Money > This->CachedMoney)
		{
			if (This->MoneyDamageBonusFactor > 0.0f)
			{
				This->MoneyDamageBonusRate += mm::Math::Log(Money - This->CachedMoney) / mm::Math::Log(This->MoneyDamageBonusFactor) / 50.0f;
				This->MoneyDamageBonusRate = mm::Math::Min(This->MoneyDamageBonusRate, This->MoneyDamageBonusRateMax);
			}
		}

		This->RealTimeElapsed += InUpdateInfo.ElapsedRealTime;

		if (This->LinkJoinNoTalkRemaining > 0.0f)
		{
			This->LinkJoinNoTalkRemaining -= InUpdateInfo.ElapsedGameTime;

			if (This->LinkJoinNoTalkRemaining <= 0.0f)
			{
				This->LinkJoinNoTalkRemaining = -1.0f;
			}
		}

		if (This->NoAIBladeChangeRemaining > 0.0f)
		{
			This->NoAIBladeChangeRemaining -= InUpdateInfo.ElapsedGameTime;

			if (This->NoAIBladeChangeRemaining <= 0.0f)
			{
				This->NoAIBladeChangeRemaining = -1.0f;
			}
		}

		if (This->bLeverGachaUpdate)
		{
			if (not IsFutureView())
			{
				for (uint32 i = 0; i < mm::CountOf(This->LeverGachaButtonCooldowns); ++i)
				{
					This->LeverGachaButtonCooldowns[i] -= InUpdateInfo.ElapsedRealTime;
				}
			}

			This->LeverGachaValue = This->LeverGachaCounter;
			This->LeverGachaCounter = 0;
		}
	}
	else
	{
		This->CachedMoney = UINT32_MAX;
		This->MoneyDamageBonusFactor = 0.0f;
		This->MoneyDamageBonusRateMax = 0.0f;
		This->MoneyDamageBonusRate = 0.0f;
		This->RexPartyIndex = NO_INDEX;
		This->HomuraSlotIndex = NO_INDEX;
		This->ElmaPartyIndex = NO_INDEX;

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i))
			{
				if (GfObjUtil::GetId(DriverObjHandle) == GfDriverId_Rex)
				{
					This->RexPartyIndex = i;

					for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
					{
						if (GfGameParty::GetBladeId(i, j) == GfBladeId_Homura)
						{
							This->HomuraSlotIndex = j;

							break;
						}
					}
				}

				for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
				{
					if (GfGameParty::GetBladeId(i, j) == GfBladeId_Elma)
					{
						This->ElmaPartyIndex = i;

						break;
					}
				}
			}
		}
	}

	if (This->BgmConditionId != This->PendingBgmConditionId)
	{
		This->BgmConditionId = This->PendingBgmConditionId;

		GfFieldBgm::SetBattleBgm(This->BgmConditionId);
	}

	if (This->LinkJoinLevelMax != 0)
	{
		if (This->LinkJoinNoTalkRemaining <= 0.0f)
		{
			if (btl::Character* LeaderCharacter = btl::CharacterManager::GetCharacter(This->PartyLeaderObjHandle))
			{
				uint32 Level = LeaderCharacter->GetLevel();

				btl::TalkManager::NotifyTrigger(LeaderCharacter->GetHandle(), btl::TalkTriggerType_EnemyLinkJoin, (int32)This->LinkJoinLevelMax - (int32)Level);
			}
		}

		This->LinkJoinLevelMax = 0;
	}

	for (auto Iter = This->Attacks.Iter(); Iter; ++Iter)
	{
		btl::AttackData& AttackData = *Iter;

		if (AttackData.Flags.Test(btl::AttackDataFlag_Update))
		{
			AttackData.Timeout = 8.0f;
			AttackData.Flags.Clear(btl::AttackDataFlag_Update);
		}

		if (InUpdateInfo.ElapsedGameTime < AttackData.Timeout)
		{
			AttackData.Flags.Clear(btl::AttackDataFlag_EndSe);
			AttackData.Timeout -= InUpdateInfo.ElapsedGameTime;
		}
		else
		{
			Iter.RemoveCurrent();
		}
	}

	if (This->ShakeCameraManager and not IsPause())
	{
		This->ShakeCameraManager->Update(InUpdateInfo);
	}

	This->ButtonChallenge.Update(InUpdateInfo);
	This->UpdateUniteComboDirector(InUpdateInfo);

	if (This->ElementalComboSlowHandle and not This->GetSlowData(This->ElementalComboSlowHandle))
	{
		DeleteElementalComboSlow();
	}

	if (not IsGameOver() and not GfGameManager::IsPlayerDeadSequence())
	{
		if (not This->DropPreciousItemIds.IsEmpty() and btl::Utility::IsEnablePreciousDrop())
		{
			for (uint32 i = 0; i < This->DropPreciousItemIds.GetSize(); ++i)
			{
				GfSmallComAddItem::CreateForBattle(This->DropPreciousItemIds[i], 1);
			}

			This->DropPreciousItemIds.Clear();
		}
	}
	else
	{
		This->DropPreciousItemIds.Clear();
	}

	UpdateJingle(InUpdateInfo);
	UpdateFutureView(InUpdateInfo);
	UpdateOCG(InUpdateInfo);

	This->Flags.Clear(btl::BattleGlobalFlag_ErrorSe);
}

void btl::BattleGlobal::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->StopRemaining > 0.0f)
	{
		This->StopRemaining -= InUpdateInfo.ElapsedRealTime;
	}

	bool bStop = IsPause() or This->StopRemaining > 0.0f;
	float NewTimeScale = 1.0f;
	bool bElementalComboSlow = false;

	for (auto Iter = This->Slows.Iter(); Iter; ++Iter)
	{
		btl::SlowData& SlowData = *Iter;

		SlowData.Elapsed += InUpdateInfo.ElapsedRealTime;

		if (SlowData.Duration >= 0.0f and SlowData.Elapsed >= SlowData.Duration)
		{
			FinalizeSlow(SlowData);

			Iter.RemoveCurrent();
		}
		else if (SlowData.Elapsed >= 0.0f)
		{
			NewTimeScale = mm::Math::Min(NewTimeScale, SlowData.TimeScale);

			if (SlowData.Handle == This->ElementalComboSlowHandle)
			{
				bElementalComboSlow = true;
			}
		}
	}

	if (NewTimeScale < 1.0f and This->TimeScale >= 1.0f)
	{
		if (btl::Character* ControlCharacter = btl::CharacterManager::GetCharacter(GetControlCharacterObjHandle()))
		{
			if (bElementalComboSlow)
			{
				ControlCharacter->StopSe(btl::SeType_CommonSystem, btl::CommonSystemSe_Slow);
				ControlCharacter->PlaySystemSe(btl::SeType_CommonSystem, btl::CommonSystemSe_ElementalComboSlow, true, true);
			}
			else
			{
				ControlCharacter->StopSe(btl::SeType_CommonSystem, btl::CommonSystemSe_ElementalComboSlow);
				ControlCharacter->PlaySystemSe(btl::SeType_CommonSystem, btl::CommonSystemSe_Slow, true, true);
			}
		}
	}
	else if (NewTimeScale >= 1.0f and This->TimeScale < 1.0f)
	{
		if (btl::Character* ControlCharacter = btl::CharacterManager::GetCharacter(GetControlCharacterObjHandle()))
		{
			ControlCharacter->StopSe(btl::SeType_CommonSystem, btl::CommonSystemSe_Slow);
			ControlCharacter->StopSe(btl::SeType_CommonSystem, btl::CommonSystemSe_ElementalComboSlow);
		}
	}

	This->TimeScale = NewTimeScale;

	float NewPlaySpeed = bStop ? 0.0f : NewTimeScale;

	if (This->PlaySpeed != NewPlaySpeed)
	{
		GfGameSpeed::SetPlaySpeed(NewPlaySpeed);

		This->PlaySpeed = NewPlaySpeed;
	}

	if (NewPlaySpeed != 1.0f)
	{
		GfSlowAttack::ExecuteSlow();
	}

	for (auto Iter = This->LinkJoins.Iter(); Iter; ++Iter)
	{
		btl::LinkJoinData& LinkJoin = *Iter;

		LinkJoin.Remaining -= InUpdateInfo.ElapsedRealTime;

		if (LinkJoin.Remaining <= 0.0f)
		{
			Iter.RemoveCurrent();
		}
	}

	bool bTargetLock = This->Flags.Test(btl::BattleGlobalFlag_TargetLockPending);

	GfGameTarget::LockTarget(bTargetLock);

	This->Flags.Set(btl::BattleGlobalFlag_TargetLock, bTargetLock);
	This->Flags.Clear(btl::BattleGlobalFlag_TargetLockPending);
}

void btl::BattleGlobal::NotifyMapChange()
{
	BattleEndInitialize(true);

	This->BgmConditionId = 0;
	This->PauseBitmap.Clear();
	This->StopRemaining = 0.0f;

	DeleteSlowAll();
	DeleteElementalComboSlow();
	DeleteElementalComboCamera();
	SetElementalComboImmortal(GfObjHandle());
	DeleteUniteComboDirector();
	FinalizeJingle();

	This->AttackHandleCounter.Reset();
	This->Attacks.Clear();

	if (This->bFutureViewMenuOpen)
	{
		GfMenuObjVision::Close(GfMenuVisionCloseType_Force);

		This->bFutureViewMenuOpen = false;
	}

	This->FutureViewCallContext = nullptr;

	EndOCG();

	This->Flags.Clear(btl::BattleGlobalFlag_QuestEventEnemy);
	This->Flags.Clear(btl::BattleGlobalFlag_PutAwayWeapon);
	This->Flags.Clear(btl::BattleGlobalFlag_AlwaysAwakening);

	This->DropPreciousItemIds.Clear();
}

void btl::BattleGlobal::NotifyShiftNone()
{
	This->Flags.Clear(btl::BattleGlobalFlag_Shift);
	This->Flags.Clear(btl::BattleGlobalFlag_ShiftPending);
}

void btl::BattleGlobal::NotifyShiftTimeOver()
{
	if (btl::UIManager::IsPlayerBattle())
	{
		This->Flags.Set(btl::BattleGlobalFlag_ShiftPending);
	}
}

void btl::BattleGlobal::NotifyLinkJoinBattle(GfObjHandle InObjHandle)
{
	if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
	{
		if (not Character->IsBlade())
		{
			uint32 Level = Character->GetLevel();

			if (Character->IsNamed())
			{
				Level += 15;
			}

			This->LinkJoinLevelMax = mm::Math::Max(This->LinkJoinLevelMax, Level);

			if (not This->LinkJoins.IsFull())
			{
				btl::LinkJoinData& LinkJoin = This->LinkJoins.Add();

				LinkJoin.ObjHandle = InObjHandle;
				LinkJoin.Remaining = 30.0f;
			}
		}
	}
}

void btl::BattleGlobal::SetLinkJoinNoTalk(float InDuration)
{
	This->LinkJoinNoTalkRemaining = InDuration;
}

GfObjHandle btl::BattleGlobal::GetLinkJoinEnemyObjHandle(const mm::Vec3& InPosition)
{
	GfObjHandle BestObjHandle;
	float BestDistanceSqr = FLT_MAX;

	for (uint32 i = 0; i < This->LinkJoins.GetSize(); ++i)
	{
		const btl::LinkJoinData& LinkJoin = This->LinkJoins[i];
		mm::Vec3 Position;

		if (btl::Utility::GetObjectPosition(LinkJoin.ObjHandle, Position))
		{
			float DistanceSqr = mm::Vec3::DistanceSqr(Position, InPosition);

			if (DistanceSqr < BestDistanceSqr)
			{
				BestObjHandle = LinkJoin.ObjHandle;
				BestDistanceSqr = DistanceSqr;
			}
		}
	}

	return BestObjHandle;
}

bool btl::BattleGlobal::InputLeverGachaStick(float InAngle)
{
	static constexpr float AngleScale = 10000.0f;
	uint16 NewGauge = mm::Math::Trunc(InAngle * AngleScale);
	bool bChanged = false;

	if (This->LeverGachaStickAngles[0] != UINT16_MAX
		and mm::Math::Abs(mm::Math::NormalizeRotation(InAngle - This->LeverGachaStickAngles[0] / AngleScale)) >= MM_PI2 / 3.0f)
	{
		bChanged = true;
	}
	else if (This->LeverGachaStickAngles[1] != UINT16_MAX
		and mm::Math::Abs(mm::Math::NormalizeRotation(InAngle - This->LeverGachaStickAngles[1] / AngleScale)) >= MM_PI / 3.0f)
	{
		bChanged = true;
	}
	else if (This->LeverGachaStickAngles[0] == UINT16_MAX)
	{
		bChanged = true;
	}

	This->LeverGachaStickAngles[1] = NewGauge;

	if (not bChanged)
	{
		return false;
	}

	This->LeverGachaStickAngles[0] = NewGauge;
	This->LeverGachaCounter++;
	This->bLeverGachaUpdate = true;

	return true;
}

bool btl::BattleGlobal::InputLeverGachaButton(uint32 InButton)
{
	if (InButton >= mm::CountOf(This->LeverGachaButtonCooldowns))
	{
		return false;
	}

	if (This->LeverGachaButtonCooldowns[InButton] > 0.0f)
	{
		return false;
	}

	for (uint32 i = 0; i < mm::CountOf(This->LeverGachaButtonCooldowns); ++i)
	{
		if (i == InButton)
		{
			This->LeverGachaButtonCooldowns[i] = 1.0f / 3.0f;
		}
		else
		{
			This->LeverGachaButtonCooldowns[i] -= 1.0f / 9.0f;
		}
	}

	This->LeverGachaCounter++;
	This->bLeverGachaUpdate = true;

	return true;
}

void btl::BattleGlobal::ResetLeverGacha()
{
	for (uint32 i = 0; i < mm::CountOf(This->LeverGachaButtonCooldowns); ++i)
	{
		This->LeverGachaButtonCooldowns[i] = 0.0f;
	}

	for (uint32 i = 0; i < mm::CountOf(This->LeverGachaStickAngles); ++i)
	{
		This->LeverGachaStickAngles[i] = UINT16_MAX;
	}

	This->LeverGachaValue = 0;
	This->LeverGachaCounter = 0;
	This->bLeverGachaUpdate = false;
}

uint32 btl::BattleGlobal::GetLeverGacha()
{
	return This->LeverGachaValue;
}

bool btl::BattleGlobal::Tutorial(btl::TutorialType InType, btl::Character* InCharacter, uint32 InElementalComboId)
{
	if (This->TutorialBitmap.Test(InType))
	{
		return false;
	}

	if (InType == btl::TutorialType_ElementalComboParty)
	{
		if (not InCharacter or InCharacter->GetElementalCombo().GetStage() == 0)
		{
			return false;
		}

		if (GetElementalComboStage(InElementalComboId) < 2)
		{
			return false;
		}
	}

	This->TutorialBitmap.Set(InType);

	mm::InlineVector<uint32, 32> TutorialIds;

	switch (InType)
	{
		case btl::TutorialType_StartBattle:
			TutorialIds.Add(GfTutorialId_DrawWeapon);
			TutorialIds.Add(GfTutorialId_Kizuna);
			TutorialIds.Add(GfTutorialId_Party);
			TutorialIds.Add(GfTutorialId_Hate);
			TutorialIds.Add(GfTutorialId_Rally);
			TutorialIds.Add(GfTutorialId_AnchorShotPowerup);
			TutorialIds.Add(GfTutorialId_ChainAttack);
			TutorialIds.Add(GfTutorialId_Awakening);
			TutorialIds.Add(GfTutorialId_CancelCombo);
			TutorialIds.Add(GfTutorialId_AwakeningTry);
			break;
		case btl::TutorialType_Attack:
			TutorialIds.Add(GfTutorialId_AutoAttack);
			break;
		case btl::TutorialType_DriverArts:
			TutorialIds.Add(GfTutorialId_DriverArts);
			break;
		case btl::TutorialType_BladeArts:
			TutorialIds.Add(GfTutorialId_BladeArts1);
			TutorialIds.Add(GfTutorialId_BladeArts2);
			break;
		case btl::TutorialType_SpAttack:
			TutorialIds.Add(GfTutorialId_SpAttack);
			break;
		case btl::TutorialType_ElementalComboTry:
			TutorialIds.Add(GfTutorialId_ElementalComboTry);
			break;
		case btl::TutorialType_BladeSupportArts:
			TutorialIds.Add(GfTutorialId_SupportArts);
			break;
		case btl::TutorialType_HealPotionDrop:
			TutorialIds.Add(GfTutorialId_HealPotion);
			break;
		case btl::TutorialType_Angry:
			TutorialIds.Add(GfTutorialId_Angry);
			break;
		case btl::TutorialType_ElementalComboRequest:
			TutorialIds.Add(GfTutorialId_ElementalComboRequest);
			break;
		case btl::TutorialType_ElementalComboParty:
			TutorialIds.Add(GfTutorialId_ElementalComboParty);
			break;
		case btl::TutorialType_ElementalCombo:
			TutorialIds.Add(GfTutorialId_ElementalCombo);
			TutorialIds.Add(GfTutorialId_ElementalEffect);
			break;
		case btl::TutorialType_FightCombo:
			TutorialIds.Add(GfTutorialId_FightCombo);
			break;
		case btl::TutorialType_BattleChallengeStart:
			TutorialIds.Add(GfTutorialId_BattleChallengeStart);
			break;
		case btl::TutorialType_BattleChallengeEtherCube:
			TutorialIds.Add(GfTutorialId_BattleChallengeEtherCube);
			break;
		case btl::TutorialType_BattleChallengeLose:
			TutorialIds.Add(GfTutorialId_BattleChallengeLose);
			break;
		case btl::TutorialType_BattleChallengeWin:
			TutorialIds.Add(GfTutorialId_BattleChallengeWin);
			break;
		case btl::TutorialType_BattleChallengeNextWave:
			TutorialIds.Add(GfTutorialId_BattleChallengeNextWave);
			break;
		case btl::TutorialType_BattleChallengeScoreAttack:
			TutorialIds.Add(GfTutorialId_BattleChallengeScoreAttack);
			break;
		case btl::TutorialType_BattleChallengeLevelUp:
			TutorialIds.Add(GfTutorialId_BattleChallengeLevelUp);
			break;
		case btl::TutorialType_BattleChallengeThirdParty:
			TutorialIds.Add(GfTutorialId_BattleChallengeThirdParty);
			break;
	}

	for (uint32 TutorialId : TutorialIds)
	{
		uint32 EnemyArrangeId = MNU_Tutorial_param1(TutorialId);

		if (not EnemyArrangeId or btl::CharacterManager::IsExistEnemyBattleArrange(EnemyArrangeId))
		{
			float Delay = 0.5f;

			switch (TutorialId)
			{
				case GfTutorialId_ElementalComboTry:
					Delay = 1.0f;
					break;
				case GfTutorialId_Awakening:
					Delay = 1.5f;
					break;
				case GfTutorialId_Party:
					Delay = 1.2f;
					break;
			}

			btl::UIManager::RegisterTutorial(TutorialId, Delay, InType == btl::TutorialType_StartBattle);

			return true;
		}
	}

	return false;
}

void btl::BattleGlobal::ResetTutorialByBattleEnd()
{
	This->TutorialBitmap.Clear();
}

void btl::BattleGlobal::ApplyCameraAdjustment(mm::Vec3& InOutEye, mm::Vec3& InOutAt)
{
	if (This->ShakeCameraManager)
	{
		This->ShakeCameraManager->ApplyShake(InOutEye, InOutAt);
	}
}

void btl::BattleGlobal::BattleStartInitialize()
{
	This->Flags.Set(btl::BattleGlobalFlag_Battle);

	for (uint32 i = 0; i < mm::CountOf(This->FutureViewRandoms); ++i)
	{
		This->FutureViewRandoms[i] = mm::ThreadRand::UInt(UINT32_MAX);
	}

	if (This->Flags.Test(btl::BattleGlobalFlag_StartPartyGaugeMax))
	{
		btl::DataManager::FluctuatePartyGauge(btl::PartyGaugeFluctuateType_BattleStartMax);

		This->Flags.Clear(btl::BattleGlobalFlag_StartPartyGaugeMax);
	}

	This->AwakeningOrderRemaining = -1.0f;
	This->MindEyeOrderRemaining = -1.0f;

	This->Flags.Clear(btl::BattleGlobalFlag_HpLimitQuest);
	This->Flags.Clear(btl::BattleGlobalFlag_AwakeningOrder);
	This->Flags.Clear(btl::BattleGlobalFlag_Awakening);
	This->Flags.Clear(btl::BattleGlobalFlag_AwakeningFinished);
	This->Flags.Clear(btl::BattleGlobalFlag_AwakeningWin);
	This->Flags.Set(btl::BattleGlobalFlag_AlwaysAwakening, btl::CharacterManager::IsExistAlwaysAwakening());
	This->Flags.Clear(btl::BattleGlobalFlag_MindEyeFinished);
	This->Flags.Clear(btl::BattleGlobalFlag_BattleDisadvantage);
	This->Flags.Clear(btl::BattleGlobalFlag_AutoButtonChallenge);
	This->Flags.Clear(btl::BattleGlobalFlag_Shift);
	This->Flags.Clear(btl::BattleGlobalFlag_ShiftPending);
	This->Flags.Clear(btl::BattleGlobalFlag_PartyGaugeLock);
	This->Flags.Clear(btl::BattleGlobalFlag_SirenSpAttack);
	This->Flags.Clear(btl::BattleGlobalFlag_ChildDead);
	This->PlayerDeadCount = 0;
	This->EnemyDeadCount = 0;
	This->PartyGaugeMax = btl::PARTY_GAUGE_SEGMENT_COUNT;
	This->RealTimeElapsed = 0.0f;
	This->FutureViewCoolTime = -1.0f;
	This->FutureViewSuccessCount = 0;
	This->TutorialBitmap.Clear();

	ResetCancelComboCount();
	Tutorial(btl::TutorialType_StartBattle);
}

void btl::BattleGlobal::BattleEndInitialize(bool bInMapChange)
{
	This->Flags.Clear(btl::BattleGlobalFlag_Battle);
	This->Flags.Clear(btl::BattleGlobalFlag_InvalidWarp);
	This->LinkJoinNoTalkRemaining = -1.0f;
	ResetCancelComboCount();
	SetAlwaysHikari(false);

	This->BattleId++;

	if (This->BattleId == 0)
	{
		This->BattleId++;
	}

	ResetBgm();

	This->EnemyDeadCount = 0;
	This->LinkJoins.Clear();
	This->PerfectAvoidCount[0] = 0;
	This->PerfectAvoidCount[1] = 0;
	This->RealTimeElapsed = 0.0f;
	This->AwakeningOrderRemaining = -1.0f;
	This->MindEyeOrderRemaining = -1.0f;
	This->NoAIBladeChangeRemaining = -1.0f;
	This->PartyGaugeMax = btl::PARTY_GAUGE_SEGMENT_COUNT;
	This->Flags.Clear(btl::BattleGlobalFlag_AwakeningOrder);
	This->Flags.Clear(btl::BattleGlobalFlag_Awakening);
	This->Flags.Clear(btl::BattleGlobalFlag_MindEyeOrder);
	This->Flags.Clear(btl::BattleGlobalFlag_FallDead);
	This->Flags.Clear(btl::BattleGlobalFlag_SpPlayerZombieEnemy);
	This->Flags.Clear(btl::BattleGlobalFlag_BossEnemy);
	This->Flags.Clear(btl::BattleGlobalFlag_NamedEnemy);
	This->Flags.Clear(btl::BattleGlobalFlag_ChildDead);
	This->Flags.Clear(btl::BattleGlobalFlag_BattleDisadvantage);
	This->Flags.Clear(btl::BattleGlobalFlag_AutoButtonChallenge);
	This->Flags.Clear(btl::BattleGlobalFlag_Shift);
	This->Flags.Clear(btl::BattleGlobalFlag_ShiftPending);
	This->Flags.Clear(btl::BattleGlobalFlag_StartPartyGaugeMax);
	This->Flags.Clear(btl::BattleGlobalFlag_PartyGaugeLock);
	This->Flags.Clear(btl::BattleGlobalFlag_SirenSpAttack);

	ResetTutorialByBattleEnd();
	DeleteBenkeiSpWeaponEffect();
	DeleteUniteComboDirector();
}

void btl::BattleGlobal::SetupDifficultyData(GfGameDifficulty InDifficulty)
{
	if (IsBattle())
	{
		return;
	}

	if (This->Difficulty == InDifficulty)
	{
		if (InDifficulty != GfGameDifficulty_Custom)
		{
			return;
		}

		This->DifficultyUpdateCounter++;

		if (This->DifficultyUpdateCounter < 37)
		{
			return;
		}
	}

	This->Difficulty = InDifficulty;
	This->DifficultyEnemyPower = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_EnemyPower) / 100.0f;
	This->DifficultyEnemyRecastSpeed = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_EnemyRecastSpeed) / 100.0f;
	This->DifficultyEnemyDebuffDurationRate = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_EnemyDebuffDuration) / 100.0f;
	This->DifficultyElementalComboSpeedRate = mm::Math::RcpSafe(GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_ElementalComboSpeed) / 100.0f);
	This->DifficultyPlayerPartyGaugeRate = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_PlayerPartyGauge) / 100.0f;
	This->DifficultyPlayerArtsRecastSpeed = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_PlayerArtsRecastSpeed) / 100.0f;
	This->DifficultyPlayerHpRecoveryRate = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_PlayerHpRecovery) / 100.0f;
	This->DifficultyChainAttackDamageRate = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_ChainAttackDamage) / 100.0f;
	This->DifficultyAwakeningPartyGauge = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_AwakeningPartyGauge);
	This->DifficultyEnemyFightComboSpeedRate = mm::Math::RcpSafe(GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_EnemyFightComboSpeed) / 100.0f);
	This->bDifficultyAngryBuff = GfGameManager::GetBattleDifficultyParam(GfDifficultySettingId_AngryBuff) > 1;

	if (InDifficulty == GfGameDifficulty_Easy)
	{
		This->EtherCubeDropRate = btl::BalanceAccess::GetBattleChallengeEtherCubeDropRate(0);
	}
	else if (InDifficulty == GfGameDifficulty_Hard)
	{
		This->EtherCubeDropRate = btl::BalanceAccess::GetBattleChallengeEtherCubeDropRate(1);
	}
	else if (InDifficulty == GfGameDifficulty_Ultimate_DEPRECATED)
	{
		This->EtherCubeDropRate = btl::BalanceAccess::GetBattleChallengeEtherCubeDropRate(2);
	}
	else
	{
		This->EtherCubeDropRate = 1.0f;
	}

	if (IsDifficultyEasy())
	{
		This->DifficultyHateDecayRate = 1.0f;
		This->DifficultyEnhanceBallHateMin = 0.0f;
		This->DifficultyEnhanceBallHateRate = 0.0f;
		This->DifficultyEnhanceBallRecastRate = 0.0f;
		This->DifficultyPlayerCriticalChainRate = 1.0f;
		This->DifficultyPlayerSupportRecastSpeed = 1.0f;
		This->DifficultyBossReactionRate = 1.0f;
		This->DifficultyEnemyStatusRate = 1.0f;
	}
	else
	{
		This->DifficultyHateDecayRate = mm::Math::Min(This->DifficultyEnemyPower, 2.0f);
		This->DifficultyEnhanceBallHateMin = mm::Math::Clamp(mm::Math::Sqr(This->DifficultyEnemyPower) * This->DifficultyEnemyPower * 200.0f, 200.0f, 1500.0f);
		This->DifficultyEnhanceBallHateRate = mm::Math::Clamp(mm::Math::Sqr(This->DifficultyEnemyPower) * 0.3f, 0.3f, 0.72f);
		This->DifficultyEnhanceBallRecastRate = mm::Math::Sqr(This->DifficultyEnemyPower - 1.0f) * 0.3f + 0.35f;
		This->DifficultyPlayerCriticalChainRate = 0.962f / mm::Math::Pow(This->DifficultyEnemyPower, 0.03f);
		This->DifficultyPlayerSupportRecastSpeed = 1.0f - (This->DifficultyEnemyPower - 1.0f) * 0.175f;
		This->DifficultyBossReactionRate = mm::Math::Clamp(1.0f - This->DifficultyEnemyPower * 0.2f, 0.5f, 0.8f);
		This->DifficultyEnemyStatusRate = 1.0f;

		if (not IsDifficultyEasyOrNormal())
		{
			This->DifficultyEnemyStatusRate = This->DifficultyEnemyPower * 0.1f + 1.0f;
		}
	}

	This->DifficultyUpdateCounter = 0;
}

void btl::BattleGlobal::SetBattleJustStart(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_BattleJustStart, bInEnable);
}

void btl::BattleGlobal::SetBattleDisadvantage(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_BattleDisadvantage, bInEnable);
}

void btl::BattleGlobal::SetHpLimitQuest(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_HpLimitQuest, bInEnable);
}

void btl::BattleGlobal::SetQuestEventEnemy(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_QuestEventEnemy, bInEnable);
}

void btl::BattleGlobal::SetScoutEnemy(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_ScoutEnemy, bInEnable);
}

bool btl::BattleGlobal::IsScoutEnemyActive()
{
	return This->Flags.Test(btl::BattleGlobalFlag_ScoutEnemyActive);
}

void btl::BattleGlobal::SetInvalidWarp(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_InvalidWarp, bInEnable);
}

bool btl::BattleGlobal::IsInvalidWarp()
{
	return This->Flags.Test(btl::BattleGlobalFlag_InvalidWarp);
}

void btl::BattleGlobal::SetBossEnemy(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_BossEnemy, bInEnable);
}

void btl::BattleGlobal::SetNamedEnemy(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_NamedEnemy, bInEnable);
}

void btl::BattleGlobal::SetSpPlayerZombieEnemy(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_SpPlayerZombieEnemy, bInEnable);
}

void btl::BattleGlobal::SetPlayerAutoOperate(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_PlayerAutoOperate, bInEnable);
}

void btl::BattleGlobal::SetSirenSpAttack(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_SirenSpAttack, bInEnable);
}

void btl::BattleGlobal::SetControlTargetObjHandle(GfObjHandle InObjHandle)
{
	This->ControlTargetObjHandle = InObjHandle;
}

GfObjHandle btl::BattleGlobal::GetPartyLeaderObjHandle()
{
	return This->PartyLeaderObjHandle;
}

GfObjHandle btl::BattleGlobal::GetControlCharacterObjHandle()
{
	return This->ControlCharacterObjHandle;
}

GfObjHandle btl::BattleGlobal::GetControlTargetObjHandle()
{
	return This->ControlTargetObjHandle;
}

GfObjHandle btl::BattleGlobal::GetMainTargetObjHandle()
{
	return This->MainTargetObjHandle;
}

GfObjHandle btl::BattleGlobal::GetElementalComboCameraTargetObjHandle()
{
	return This->ElementalComboCameraTargetObjHandle;
}

GfObjHandle btl::BattleGlobal::GetElementalComboImmortalObjHandle()
{
	return This->ElementalComboImmortalObjHandle;
}

GfObjHandle btl::BattleGlobal::GetUniteComboTargetObjHandle()
{
	return This->UniteComboTargetObjHandle;
}

const char* btl::BattleGlobal::GetSeTag(btl::SeType InSeType)
{
	if (not BTL_SE_delivered(InSeType))
	{
		return nullptr;
	}

	return BTL_SE_tag(InSeType);
}

bool btl::BattleGlobal::CheckOnceSe(btl::OnceSeType InType)
{
	if (This->OnceSeBitmap.Test(InType))
	{
		return false;
	}

	This->OnceSeBitmap.Set(InType);

	return true;
}

void btl::BattleGlobal::IncDeadCount(bool bInPlayer)
{
	if (bInPlayer)
	{
		if (This->PlayerDeadCount < UINT16_MAX)
		{
			This->PlayerDeadCount++;
		}
	}
	else
	{
		if (This->EnemyDeadCount < UINT16_MAX)
		{
			This->EnemyDeadCount++;
		}
	}
}

void btl::BattleGlobal::SetFallDead()
{
	This->Flags.Set(btl::BattleGlobalFlag_FallDead);
}

void btl::BattleGlobal::SetPutAwayWeapon()
{
	This->Flags.Set(btl::BattleGlobalFlag_PutAwayWeapon);
}

void btl::BattleGlobal::SetExitBattle(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_ExitBattle, bInEnable);
}

void btl::BattleGlobal::SetChildDead()
{
	This->Flags.Set(btl::BattleGlobalFlag_ChildDead);
}

void btl::BattleGlobal::AddDropPreciousItem(uint32 InItemId)
{
	This->DropPreciousItemIds.Add((uint16)InItemId);
}

void btl::BattleGlobal::SetSuspendCombo(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_SuspendCombo, bInEnable);
}

void btl::BattleGlobal::OrderRally()
{
	This->bPendingRally = true;
}

btl::SlowHandle btl::BattleGlobal::RegisterSlow(float InTimeScale, float InDuration, float InDelay)
{
	if (This->Slows.IsFull())
	{
		FinalizeSlow(This->Slows[0]);

		This->Slows.RemoveAt(0);
	}

	btl::SlowData& SlowData = This->Slows.Add();

	SlowData.Handle.Counter = This->SlowHandleCounter.Next();
	SlowData.TimeScale = InTimeScale;
	SlowData.Duration = InDuration;

	if (InDelay > 0.0f)
	{
		SlowData.Elapsed = -InDelay;
	}
	else
	{
		SlowData.Elapsed = 0.0f;
	}

	return SlowData.Handle;
}

void btl::BattleGlobal::SetSlowDynamicsSpeed(btl::SlowHandle InHandle, btl::CharacterHandle InCharacterHandle, uint32 InSpeed)
{
	if (btl::SlowData* SlowData = GetSlowData(InHandle))
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(InCharacterHandle))
		{
			if (GfObj* Obj = Character->GetObj())
			{
				if (GfComDynamics* DynamicsComponent = Obj->GetDynamicsComponent())
				{
					DynamicsComponent->SetSpeed(InSpeed / 100.0f);

					SlowData->DynamicsCharacterHandle = InCharacterHandle;
					SlowData->DynamicsSpeed = InSpeed;
				}
			}
		}
	}
}

void btl::BattleGlobal::FinalizeSlow(btl::SlowData& InSlowData)
{
	if (InSlowData.DynamicsCharacterHandle)
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(InSlowData.DynamicsCharacterHandle))
		{
			if (GfObj* Obj = Character->GetObj())
			{
				if (GfComDynamics* DynamicsComponent = Obj->GetDynamicsComponent())
				{
					DynamicsComponent->SetSpeed(1.0f);
				}
			}
		}
	}
}

void btl::BattleGlobal::DeleteSlow(btl::SlowHandle InHandle)
{
	for (uint32 i = 0; i < This->Slows.GetSize(); ++i)
	{
		if (This->Slows[i].Handle == InHandle)
		{
			FinalizeSlow(This->Slows[i]);

			This->Slows.RemoveAt(i);

			break;
		}
	}
}

void btl::BattleGlobal::DeleteSlowAll()
{
	for (btl::SlowData& SlowData : This->Slows)
	{
		FinalizeSlow(SlowData);
	}

	This->Slows.Clear();
}

btl::SlowData* btl::BattleGlobal::GetSlowData(btl::SlowHandle InHandle)
{
	for (btl::SlowData& SlowData : This->Slows)
	{
		if (SlowData.Handle == InHandle)
		{
			return &SlowData;
		}
	}

	return nullptr;
}

bool btl::BattleGlobal::IsSlow(btl::SlowHandle InHandle)
{
	return GetSlowData(InHandle) != nullptr;
}

void btl::BattleGlobal::RegisterStop(float InDuration)
{
	This->StopRemaining = mm::Math::Max(This->StopRemaining, InDuration);
}

void btl::BattleGlobal::SetPause(btl::PauseType InType, bool bInEnable)
{
	This->PauseBitmap.Set(InType, bInEnable);

	if (InType == btl::PauseType_FutureView)
	{
		fw::EffectKizunaManager::Get().SetPause(bInEnable);
	}
}

void btl::BattleGlobal::SetNoAIBladeChange(float InDuration)
{
	This->NoAIBladeChangeRemaining = mm::Math::Max(This->NoAIBladeChangeRemaining, InDuration);
}

void btl::BattleGlobal::SetAutoCamera(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_AutoCamera, bInEnable);
}

void btl::BattleGlobal::SetTargetLock()
{
	This->Flags.Set(btl::BattleGlobalFlag_TargetLockPending);
}

void btl::BattleGlobal::SetMoneyDamageBonusData(float InFactor, float InRateMax)
{
	This->MoneyDamageBonusFactor = InFactor;
	This->MoneyDamageBonusRateMax = InRateMax;
}

void btl::BattleGlobal::SetRescueGameOverRate(float InRate)
{
	This->RescueGameOverRate = InRate;
}

void btl::BattleGlobal::SetGameOver(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_GameOver, bInEnable);
}

void btl::BattleGlobal::SetHikari(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_Hikari, bInEnable);
}

void btl::BattleGlobal::SetAlwaysHikari(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_AlwaysHikari, bInEnable);
}

void btl::BattleGlobal::SetStartPartyGaugeMax()
{
	This->Flags.Set(btl::BattleGlobalFlag_StartPartyGaugeMax);
}

void btl::BattleGlobal::SetPneuma(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_Pneuma, bInEnable);
}

void btl::BattleGlobal::CreateBenkeiSpWeaponEffect()
{
	DeleteBenkeiSpWeaponEffect();

	This->SpBenkeiWeaponEffectHandle = fw::EffectManager::Get().Create("cmn_020_007");

	fw::EffectManager::Get().SetPosition(This->SpBenkeiWeaponEffectHandle, mm::Vec3(-1122.0f, -493.0f, 0.0f));

	btl::DataManager::SetSpecialEffect(btl::SpecialEffectType_SpBenkeiWeapon, true);
}

void btl::BattleGlobal::DeleteBenkeiSpWeaponEffect()
{
	if (This->SpBenkeiWeaponEffectHandle)
	{
		fw::EffectManager::Get().Dead(This->SpBenkeiWeaponEffectHandle);

		This->SpBenkeiWeaponEffectHandle = fw::EffectHandle();
	}

	btl::DataManager::SetSpecialEffect(btl::SpecialEffectType_SpBenkeiWeapon, false);
}

void btl::BattleGlobal::ShakeCameraAxis(const btl::ShakeCameraAxisParams& InParams)
{
	if (not This->ShakeCameraManager)
	{
		return;
	}

	btl::ShakeCameraElementAxis* Element = mm::New<btl::ShakeCameraElementAxis>(MM_TAG_ALLOC(GfMem_Program), InParams);

	This->ShakeCameraManager->Register(Element);
}

void btl::BattleGlobal::ShakeCameraRandom(btl::ShakeCameraRandomParams& InParams)
{
	if (not This->ShakeCameraManager)
	{
		return;
	}

	btl::ShakeCameraElementRandom* Element = mm::New<btl::ShakeCameraElementRandom>(MM_TAG_ALLOC(GfMem_Program), InParams);

	This->ShakeCameraManager->Register(Element);
}

void btl::BattleGlobal::PlayErrorSe()
{
	if (not This->Flags.Test(btl::BattleGlobalFlag_ErrorSe))
	{
		GfMenuObjUtil::PlaySe(GfMenuSeId_Cancel);

		This->Flags.Set(btl::BattleGlobalFlag_ErrorSe);
	}
}

bool btl::BattleGlobal::SetBgm(uint32 InBgmConditionId)
{
	if (not InBgmConditionId)
	{
		return false;
	}

	uint8 Priority = RSC_BgmCondition_Priority(InBgmConditionId);

	if (This->BgmPriority != UINT8_MAX and Priority <= This->BgmPriority)
	{
		return false;
	}

	This->PendingBgmConditionId = InBgmConditionId;
	This->BgmPriority = Priority;

	return true;
}

void btl::BattleGlobal::ResetBgm()
{
	This->PendingBgmConditionId = 0;
	This->BgmPriority = UINT8_MAX;
}

bool btl::BattleGlobal::IsBgm(uint32 InBgmConditionId)
{
	return This->BgmConditionId == InBgmConditionId or This->PendingBgmConditionId == InBgmConditionId;
}

uint32 btl::BattleGlobal::GetBgmConditionId()
{
	return This->BgmConditionId;
}

uint32 btl::BattleGlobal::GetPendingBgmConditionId()
{
	return This->PendingBgmConditionId;
}

void btl::BattleGlobal::AddHealPotionExtraDuration(float InDuration)
{
	This->HealPotionExtraDuration += InDuration;
}

float btl::BattleGlobal::GetHealPotionExtraDuration()
{
	return This->HealPotionExtraDuration;
}

void btl::BattleGlobal::UpdateMapRev()
{
	uint32 MapRevId = GfGameUtil::GetActiveAntiBladeAreaId();

	if (MapRevId == This->MapRevId)
	{
		return;
	}

	This->MapRevId = MapRevId;

	uint32 DriverEnable[] =
	{
		BTL_MapRev_Rex(MapRevId),
		BTL_MapRev_Nia(MapRevId),
		BTL_MapRev_Sieg(MapRevId),
		BTL_MapRev_Tora(MapRevId),
		BTL_MapRev_Vandamme(MapRevId),
		BTL_MapRev_Melef(MapRevId),
		BTL_MapRev_Sin(MapRevId),
		BTL_MapRev_Metsu(MapRevId),
		BTL_MapRev_Sin2(MapRevId),
	};

	for (uint32 i = 0; i < mm::CountOf(This->MapDriverRevData); ++i)
	{
		if (MapRevId and DriverEnable[i])
		{
			btl::MapDriverRevData& RevData = This->MapDriverRevData[i];

			RevData = btl::MapDriverRevData();
			RevData.KizunaMax = BTL_MapRev_KizunaCap(MapRevId);
			RevData.ArtsSpLevel = BTL_MapRev_ArtSp(MapRevId);
			RevData.bEnableSupportArts = BTL_MapRev_nba(MapRevId) == 0;
			RevData.AttackRate = BTL_MapRev_PCAtk(MapRevId, i) / 100.0f;
			RevData.DefenseRate = BTL_MapRev_PCDef(MapRevId, i) / 100.0f;
		}
		else
		{
			This->MapDriverRevData[i] = btl::MapDriverRevData();
		}
	}
}

const btl::MapDriverRevData* btl::BattleGlobal::GetMapDriverRevData(const btl::Character* InDriverCharacter, const btl::Character* InBladeCharacter)
{
	if (not InDriverCharacter or not InDriverCharacter->IsPlayer() or not InDriverCharacter->IsDriver())
	{
		return nullptr;
	}

	if (InBladeCharacter)
	{
		if (const btl::CharacterParameter* Parameter = InBladeCharacter->GetParameter())
		{
			if (not Parameter->IsApplyMapRev())
			{
				return nullptr;
			}
		}
	}

	return GetMapDriverRevData(InDriverCharacter->GetObjId());
}

const btl::MapDriverRevData* btl::BattleGlobal::GetMapDriverRevData(uint32 InDriverId)
{
	if (not mm::Math::IsWithin(InDriverId, 1, mm::CountOf(This->MapDriverRevData)))
	{
		return nullptr;
	}

	return &This->MapDriverRevData[InDriverId - 1];
}

void btl::BattleGlobal::RequestJingle()
{
	This->bPendingJingle = true;
}

void btl::BattleGlobal::PlayJingle()
{
	btl::BattleGlobal::StopJingle(true);

	if (not This->JingleSoundCategoryHandle)
	{
		This->JingleSoundCategoryHandle = GfSoundManager::CreateCategoryHandle();
	}

	if (This->JingleSoundCategoryHandle)
	{
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Bgm, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Battle, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Field, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Gimmick, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Env, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Weather, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Character, 0.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_CharacterNoSlow, 0.0f, JINGLE_FADE_TIME);

		This->JingleState = 1;
	}
}

void btl::BattleGlobal::StopJingle(bool bInReset)
{
	if (This->JingleSoundHandle)
	{
		if (GfSoundManager::IsPlaying(This->JingleSoundHandle))
		{
			GfSoundManager::Stop(This->JingleSoundHandle, ml::FrameToTime(4.0f));
		}

		This->JingleSoundHandle = GfSoundHandle();

		btl::CharacterManager::SetupBgm(true, false);
	}

	if (This->JingleSoundCategoryHandle)
	{
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Bgm, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Battle, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Field, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Gimmick, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Env, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Weather, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Character, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_CharacterNoSlow, 1.0f, JINGLE_FADE_TIME);
	}

	if (bInReset)
	{
		This->JingleState = 0;
		This->JingleTime = 0.0f;
	}
}

void btl::BattleGlobal::FinalizeJingle()
{
	if (This->JingleSoundCategoryHandle)
	{
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Bgm, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Battle, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Field, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Gimmick, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Env, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Weather, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_Character, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::SetCategoryVolume(This->JingleSoundCategoryHandle, fw::SoundCategory_CharacterNoSlow, 1.0f, JINGLE_FADE_TIME);
		GfSoundManager::ReleaseCategoryHandle(This->JingleSoundCategoryHandle);
	}

	This->bPendingJingle = false;
	This->JingleState = 0;
	This->JingleTime = 0.0f;
	This->JingleSoundHandle = GfSoundHandle();
}

void btl::BattleGlobal::UpdateJingle(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->bPendingJingle
		and not btl::Utility::IsCameraProc()
		and (not btl::ChainAttackManager::IsProc(false) or btl::ChainAttackManager::IsResult())
		and not IsFutureView())
	{
		PlayJingle();

		This->bPendingJingle = false;
	}
	else
	{
		switch (This->JingleState)
		{
			case 1:
			{
				This->JingleTime = JINGLE_FADE_TIME;
				This->JingleState = 2;

				[[fallthrough]];
			}
			case 2:
			{
				This->JingleTime -= InUpdateInfo.ElapsedRealTime;

				if (This->JingleTime > 0.0f)
				{
					break;
				}

				This->JingleTime = 0.0f;
				This->JingleSoundHandle = GfSoundManager::PlayBgm(GfBgmId_WinJingle, 1.0f, false, fw::SoundCategory_System);
				This->JingleState = 3;

				btl::CharacterManager::SetupBgm(true, false);

				break;
			}
			case 3:
			{
				if (GfSoundManager::IsPlaying(This->JingleSoundHandle))
				{
					break;
				}

				StopJingle(false);

				This->JingleTime = 0.0f;
				This->JingleState = 4;

				break;
			}
			case 4:
			{
				This->JingleTime += InUpdateInfo.ElapsedRealTime;

				if (This->JingleTime < 0.9f)
				{
					break;
				}

				FinalizeJingle();

				break;
			}
		}
	}
}

bool btl::BattleGlobal::IsJinglePlaying()
{
	return This->JingleState != 0;
}

void btl::BattleGlobal::SetElementalComboDirector(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_ElementalComboDirector, bInEnable);
}

void btl::BattleGlobal::SetElementalComboImmortal(GfObjHandle InObjHandle)
{
	This->ElementalComboImmortalObjHandle = InObjHandle;
}

void btl::BattleGlobal::RegisterElementalComboCamera(fw::Camera* InCamera, GfObjHandle InTargetObjHandle)
{
	DeleteElementalComboCamera();

	This->ElementalComboCameraTargetObjHandle = InTargetObjHandle;
	This->ElementalComboCamera <<= InCamera;
}

void btl::BattleGlobal::DeleteElementalComboCamera()
{
	DeleteElementalComboSlow();

	if (This->ElementalComboCamera)
	{
		This->ElementalComboCamera->Pop(0);

		mm::SafeRelease(This->ElementalComboCamera);
	}

	This->ElementalComboCameraTargetObjHandle = GfObjHandle();
	This->Flags.Clear(btl::BattleGlobalFlag_ElementalComboDirector);
}

void btl::BattleGlobal::RegisterElementalComboSlow()
{
	DeleteElementalComboSlow();

	This->ElementalComboSlowHandle = RegisterSlow(0.01f, 10.0f, 0.0f);

	if (This->ElementalComboInvalidSlowEffectHandle)
	{
		This->ElementalComboInvalidSlowEffectCasterComponent->SetEffectSpeed(This->ElementalComboInvalidSlowEffectHandle, 100.0f);
	}
}

void btl::BattleGlobal::DeleteElementalComboSlow()
{
	DeleteSlow(This->ElementalComboSlowHandle);

	This->ElementalComboSlowHandle = btl::SlowHandle();

	if (This->ElementalComboInvalidSlowEffectHandle)
	{
		This->ElementalComboInvalidSlowEffectCasterComponent->SetEffectSpeed(This->ElementalComboInvalidSlowEffectHandle, 1.0f);

		This->ElementalComboInvalidSlowEffectHandle = fw::EffectHandle();
		This->ElementalComboInvalidSlowEffectCasterComponent = nullptr;
	}
}

void btl::BattleGlobal::DeleteDelayElementalComboSlow(float InDelay)
{
	if (not This->ElementalComboSlowHandle)
	{
		return;
	}

	if (btl::SlowData* SlowData = GetSlowData(This->ElementalComboSlowHandle))
	{
		SlowData->Duration = InDelay;
		SlowData->Elapsed = 0.0f;
	}
}

void btl::BattleGlobal::RegisterElementalComboInvalidSlowEffect(fw::EffectHandle InEffectHandle, GfComEffectCaster* InEffectCasterComponent)
{
	if (This->ElementalComboSlowHandle)
	{
		InEffectCasterComponent->SetEffectSpeed(InEffectHandle, 100.0f);
	}

	This->ElementalComboInvalidSlowEffectHandle = InEffectHandle;
	This->ElementalComboInvalidSlowEffectCasterComponent = InEffectCasterComponent;
}

bool btl::BattleGlobal::RegisterUniteComboDirector(GfObjHandle InTargetObjHandle, uint32 InUniteComboId, btl::FightComboType InFightComboType, uint8 InElementalComboId, btl::CharacterHandle InAttackerHandle, uint32 InDamageBonusLevel, uint32 InTimeBonusLevel, uint32 InPartyBonusLevel)
{
	if (not IsBattle())
	{
		return false;
	}

	if (InTargetObjHandle != This->ControlTargetObjHandle)
	{
		return false;
	}

	btl::Character* AttackerCharacter = btl::CharacterManager::GetCharacter(InAttackerHandle);

	if (not AttackerCharacter)
	{
		return false;
	}

	if (IsElementalComboDirector())
	{
		if (InTargetObjHandle != This->ElementalComboCameraTargetObjHandle)
		{
			return false;
		}

		if (AttackerCharacter->GetGroupIndex() != btl::DataManager::GetPermitGroupIndex())
		{
			return false;
		}
	}
	else if (not AttackerCharacter->IsControlCharacterGroup())
	{
		return false;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InTargetObjHandle);

	if (not Character)
	{
		return false;
	}

	DeleteUniteComboDirector();

	This->UniteComboDirectorId = BTL_UniteCombo_Direction(InUniteComboId);
	This->UniteComboTargetObjHandle = InTargetObjHandle;
	This->UniteComboId = InUniteComboId;
	This->UniteComboFightComboType = InFightComboType;
	This->UniteComboElementalComboId = InElementalComboId;
	This->UniteComboAttackerHandle = InAttackerHandle;
	This->UniteComboDamageBonusLevel = InDamageBonusLevel;
	This->UniteComboTimeBonusLevel = InTimeBonusLevel;
	This->UniteComboPartyBonusLevel = InPartyBonusLevel;

	return true;
}

void btl::BattleGlobal::StartUniteComboDirector()
{
	if (This->bUniteComboDirector)
	{
		return;
	}

	btl::Character* AttackerCharacter = btl::CharacterManager::GetCharacter(This->UniteComboAttackerHandle);

	if (not AttackerCharacter)
	{
		DeleteUniteComboDirector();

		return;
	}

	DeleteElementalComboSlow();
	DeleteElementalComboCamera();

	uint32 CameraMode = BTL_UCDirect_Camera(This->UniteComboDirectorId);
	GfFusionComboCamera* Camera = nullptr;

	if (CameraMode == 1)
	{
		Camera = GfFusionComboCamera::Create(AttackerCharacter->GetObjHandle(), This->UniteComboTargetObjHandle);
	}
	else if (CameraMode == 2)
	{
		Camera = GfFusionComboCamera::Create(This->UniteComboTargetObjHandle);
	}

	if (Camera)
	{
		Camera->Push(0);

		This->UniteComboCamera <<= Camera;
		This->UniteComboWaitRemaining = ml::FrameToTime(BTL_UCDirect_Waitf(This->UniteComboDirectorId));

		if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->UniteComboTargetObjHandle))
		{
			TargetCharacter->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_UniteCombo, true);

			This->UniteComboCameraTargetObjHandle = This->UniteComboTargetObjHandle;
		}
	}

	float SlowScale = mm::Math::Max(BTL_UCDirect_Slow(This->UniteComboDirectorId) / 100.0f, 0.01f);
	uint32 SlowFrame = BTL_UCDirect_Slowf(This->UniteComboDirectorId);

	if (SlowFrame == 0 and not This->UniteComboCamera)
	{
		SlowFrame = BTL_UCDirect_Waitf(This->UniteComboDirectorId);
	}

	float SlowDuration;

	if (SlowFrame > 0)
	{
		SlowDuration = ml::FrameToTime(SlowFrame);
	}
	else
	{
		SlowDuration = -1.0f;
	}

	This->UniteComboSlowHandle = RegisterSlow(SlowScale, SlowDuration, 0.0f);
	This->bUniteComboDirector = true;
}

void btl::BattleGlobal::DeleteUniteComboDirector()
{
	if (This->UniteComboCamera)
	{
		This->UniteComboCamera->Pop(0);

		mm::SafeRelease(This->UniteComboCamera);
	}

	if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->UniteComboCameraTargetObjHandle))
	{
		TargetCharacter->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_UniteCombo, false);
	}

	if (This->UniteComboSlowHandle)
	{
		DeleteSlow(This->UniteComboSlowHandle);
	}

	This->UniteComboId = 0;
	This->UniteComboFightComboType = btl::FightComboType_None;
	This->UniteComboElementalComboId = 0;
	This->UniteComboTargetObjHandle = GfObjHandle();
	This->UniteComboCameraTargetObjHandle = GfObjHandle();
	This->UniteComboSlowHandle = btl::SlowHandle();
	This->UniteComboDirectorElapsedFrame = 0.0f;
	This->UniteComboDirectorDelayElapsed = 0.0f;
	This->UniteComboWaitRemaining = 0.0f;
	This->UniteComboAttackerHandle = btl::CharacterHandle();
	This->UniteComboDamageBonusLevel = 0;
	This->UniteComboTimeBonusLevel = 0;
	This->UniteComboPartyBonusLevel = 0;
	This->bUniteComboDirector = false;
	This->bUniteComboDirectorUI = false;
	This->bUniteComboDirectorNarrator = false;
	This->UniteComboDirectorId = 0;
}

void btl::BattleGlobal::UpdateUniteComboDirector(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This->UniteComboTargetObjHandle)
	{
		return;
	}

	if (This->bUniteComboDirector)
	{
		This->UniteComboDirectorElapsedFrame += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

		if (not This->bUniteComboDirectorUI and This->UniteComboDirectorElapsedFrame >= BTL_UCDirect_UIStartf(This->UniteComboDirectorId))
		{
			if (BTL_UCDirect_Camera(This->UniteComboDirectorId))
			{
				btl::UIManager::DispUniteComboUI(This->UniteComboFightComboType, This->UniteComboElementalComboId, This->UniteComboDamageBonusLevel, This->UniteComboTimeBonusLevel, This->UniteComboPartyBonusLevel);
			}
			else if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->UniteComboTargetObjHandle))
			{
				btl::UIManager::DispUniteComboUI(TargetCharacter->GetCenterPosition(), This->UniteComboFightComboType, This->UniteComboElementalComboId);
			}

			This->bUniteComboDirectorUI = true;
		}

		if (not This->bUniteComboDirectorNarrator and This->UniteComboDirectorElapsedFrame >= BTL_UCDirect_Voicef(This->UniteComboDirectorId))
		{
			btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_UniteCombo, This->UniteComboElementalComboId, This->UniteComboFightComboType);

			This->bUniteComboDirectorNarrator = true;
		}

		if (This->UniteComboCamera)
		{
			if (not This->UniteComboCamera->IsPlayEnd())
			{
				return;
			}

			This->UniteComboWaitRemaining -= InUpdateInfo.ElapsedRealTime;

			if (This->UniteComboWaitRemaining > 0.0f)
			{
				return;
			}
		}
		else if (This->UniteComboSlowHandle)
		{
			if (GetSlowData(This->UniteComboSlowHandle))
			{
				return;
			}
		}

		if (This->UniteComboId >= btl::UniteComboId_4Stages)
		{
			btl::Utility::SomebodyPraise(This->UniteComboAttackerHandle, false, false);
		}

		DeleteUniteComboDirector();
	}
	else if (not This->IsElementalComboDirector())
	{
		This->UniteComboDirectorDelayElapsed += InUpdateInfo.ElapsedGameTime;

		if (This->UniteComboDirectorDelayElapsed >= 6.0f)
		{
			StartUniteComboDirector();
		}
	}
}

void btl::BattleGlobal::SwitchPlayerAutoOperate()
{
	if (This->Flags.Test(btl::BattleGlobalFlag_EnableAutoBattle))
	{
		This->Flags.Toggle(btl::BattleGlobalFlag_PlayerAutoOperate);
	}
}

void btl::BattleGlobal::AddCancelComboCount(bool bInNarration)
{
	if (This->CancelComboCount < INT32_MAX)
	{
		This->CancelComboCount++;
	}

	if (bInNarration)
	{
		static constexpr uint32 NarrationThresholds[] = { 25, 50, 100 };

		if (This->CancelComboNarrationIndex < 3 and This->CancelComboCount >= NarrationThresholds[This->CancelComboNarrationIndex])
		{
			btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_Attack, 5 + This->CancelComboNarrationIndex, 0);

			This->CancelComboNarrationIndex++;
		}
	}
}

uint32 btl::BattleGlobal::GetCancelComboCount()
{
	return This->CancelComboCount;
}

void btl::BattleGlobal::ResetCancelComboCount()
{
	This->CancelComboCount = 0;
	This->CancelComboNarrationIndex = 0;
}

void btl::BattleGlobal::AddPartyPerfectAvoid(bool bInPlayer, int32 InCount)
{
	uint32 Index = bInPlayer ? 1 : 0;

	This->PerfectAvoidCount[Index] = mm::Math::Clamp(This->PerfectAvoidCount[Index] + InCount, 0, UINT8_MAX);
}

bool btl::BattleGlobal::UsePartyPerfectAvoid(bool bInPlayer)
{
	uint32 Index = bInPlayer ? 1 : 0;

	if (This->PerfectAvoidCount[Index] > 0)
	{
		This->PerfectAvoidCount[Index]--;

		return true;
	}

	return false;
}

uint32 btl::BattleGlobal::GetAutoAttackArtsId(uint32 InDriverId, uint32 InWeaponTypeId, uint32 InChainIndex)
{
	return This->AutoAttackArtsTable[InDriverId - 1][InWeaponTypeId - 1][InChainIndex];
}

uint32 btl::BattleGlobal::GetElementalComboStage(uint32 InElementalComboId)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	return This->ElementalComboFlow[InElementalComboId].Stage;
}

uint32 btl::BattleGlobal::GetElementalComboNext(uint32 InElementalComboId, GfAttribute InAttribute)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	return This->ElementalComboFlow[InElementalComboId].NextComboId[InAttribute - 1];
}

uint32 btl::BattleGlobal::GetElementalComboFirst(uint32 InElementalComboId)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	while (This->ElementalComboFlow[InElementalComboId].PreComboId)
	{
		InElementalComboId = This->ElementalComboFlow[InElementalComboId].PreComboId;
	}

	return InElementalComboId;
}

uint32 btl::BattleGlobal::GetElementalComboRouteNext(uint32 InElementalComboId, uint32 InIndex)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	return This->ElementalComboFlow[InElementalComboId].NextRouteComboId[InIndex];
}

uint32 btl::BattleGlobal::GetElementalComboNarratorParam(uint32 InElementalComboId)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	return This->ElementalComboFlow[InElementalComboId].NarratorParam;
}

GfAttribute btl::BattleGlobal::GetElementalComboAttribute(uint32 InElementalComboId)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	return This->ElementalComboFlow[InElementalComboId].Attribute;
}

GfAttributeBitmap btl::BattleGlobal::GetElementalComboRouteFinishAttributes(uint32 InElementalComboId, GfAttributeBitmap InAllowedAttributes)
{
	MM_ASSERT(InElementalComboId < ELEMENTAL_COMBO_MAX);

	GfAttributeBitmap FinishAttributeBitmap;
	mm::InlineVector<uint32, 10> IdStack;

	IdStack.Add(InElementalComboId);

	while (not IdStack.IsEmpty())
	{
		uint32 IterId = IdStack.Pop();

		if (This->ElementalComboFlow[IterId].Stage == btl::ELEM_COMBO_STAGE_MAX)
		{
			if (InAllowedAttributes.Test(This->ElementalComboFlow[IterId].Attribute))
			{
				FinishAttributeBitmap.Set(This->ElementalComboFlow[IterId].Attribute);
			}
		}
		else
		{
			for (uint32 i = 0; i < 2; ++i)
			{
				if (uint32 NextId = This->ElementalComboFlow[IterId].NextRouteComboId[i])
				{
					if (InAllowedAttributes.Test(This->ElementalComboFlow[NextId].Attribute))
					{
						IdStack.Add(NextId);
					}
				}
			}
		}
	}

	return FinishAttributeBitmap;
}

void btl::BattleGlobal::OrderAwakening(float InDuration)
{
	This->AwakeningOrderRemaining = InDuration;
}

void btl::BattleGlobal::SetAwakening(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_Awakening, bInEnable);
}

void btl::BattleGlobal::SetAwakeningFinished(bool bInEnable)
{
	This->Flags.Set(btl::BattleGlobalFlag_AwakeningFinished, bInEnable);
}

void btl::BattleGlobal::SetAwakeningWin()
{
	This->Flags.Set(btl::BattleGlobalFlag_AwakeningWin);
}

float btl::BattleGlobal::GetAwakeningElapsed()
{
	return This->AwakeningElapsed;
}

void btl::BattleGlobal::RegisterFutureView(GfObjHandle InEnemyObjHandle, btl::AttackHandle InAttackHandle, btl::ArtsDataType InArtsDataType, uint32 InArtsId, btl::CharacterHandle InCharacterHandle, float InCoolTime)
{
	if (IsFutureView() or not IsEndFutureViewCoolTime())
	{
		return;
	}

	mm::InlineVector<btl::Character*, btl::CHARACTER_MAX> Characters;

	This->FutureViewShulkCharacterHandle = btl::CharacterManager::GetCharacterHandle(
		InEnemyObjHandle,
		btl::CharacterListMode_Foe,
		btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Forward,
		GfBladeId_Shulk);

	This->FutureViewEnemyObjHandle = InEnemyObjHandle;
	This->FutureViewState = 1;
	This->FutureViewAttackHandle = InAttackHandle;
	This->FutureViewCoolTime = InCoolTime;
	This->FutureViewArtsDataType = InArtsDataType;
	This->FutureViewArtsId = InArtsId;
	This->FutureViewCharacterHandle = InCharacterHandle;

	SetPause(btl::PauseType_FutureView, true);
}

void btl::BattleGlobal::UpdateFutureView(const fw::UpdateInfo& InUpdateInfo)
{
	switch (This->FutureViewState)
	{
		case 0:
		{
			if (This->FutureViewCoolTime > 0.0f)
			{
				This->FutureViewCoolTime -= InUpdateInfo.ElapsedGameTime;

				if (This->FutureViewCoolTime <= 0.0f)
				{
					This->FutureViewCoolTime = -1.0f;
				}
			}

			break;
		}
		case 1:
		{
			if (This->FutureViewEffectHandle)
			{
				fw::EffectManager::Get().Remove(This->FutureViewEffectHandle);
			}

			This->FutureViewEffectHandle = fw::EffectManager::Get().Create("ex_miraishi_01");

			if (btl::Character* ShulkCharacter = btl::CharacterManager::GetCharacter(This->FutureViewShulkCharacterHandle))
			{
				ShulkCharacter->PlaySystemSe(ShulkCharacter->GetSeType(btl::SE_TYPE_CHARACTER, GfAttribute_None), 16, true, false);
			}

			SetPause(btl::PauseType_FutureView, true);

			This->FutureViewState = 2;

			break;
		}
		case 2:
		{
			This->FutureViewElapsed += InUpdateInfo.ElapsedRealTime;

			if (This->FutureViewElapsed < ml::FrameToTime(26.0f))
			{
				break;
			}

			This->FutureViewElapsed = 0.0f;

			btl::Character* FutureViewCharacter = btl::CharacterManager::GetCharacter(This->FutureViewCharacterHandle);

			if (not FutureViewCharacter or not FutureViewCharacter->IsPlayer())
			{
				btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

				if (ControlCharacter and ControlCharacter->IsPlayer())
				{
					This->FutureViewCharacterHandle = ControlCharacter->GetHandle();
				}
			}

			GfGameEvent::SetColorFilter(true, 5001, 5001, 0.0f);

			SpeakFutureViewVoice(btl::TalkTriggerType_FutureView, 0);

			if (btl::Character* ShulkCharacter = btl::CharacterManager::GetCharacter(This->FutureViewShulkCharacterHandle))
			{
				ShulkCharacter->PlaySystemSe(ShulkCharacter->GetSeType(btl::SE_TYPE_CHARACTER, GfAttribute_None), 17, true, true);
			}

			if (This->FutureViewCallContext)
			{
				This->FutureViewCallContext->Reset();
			}
			else
			{
				This->FutureViewCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
			}

			const bdat::Sheet* ArtsNameSheet = nullptr;
			uint32 ArtsNameId = 0;

			switch (This->FutureViewArtsDataType)
			{
				case btl::ArtsDataType_Blade:
					ArtsNameSheet = btl_arts_bl_ms;
					break;
				case btl::ArtsDataType_Enemy:
					ArtsNameSheet = btl_arts_en_ms;
					break;
				case btl::ArtsDataType_SpAttack:
					ArtsNameSheet = btl_arts_blsp_ms;
					break;
			}

			if (ArtsNameSheet)
			{
				const btl::ArtsData& ArtsData = GetFutureViewArtsData();

				if (ArtsData.IsValid())
				{
					ArtsNameId = ArtsData.GetNameId();
				}
			}

			GfMenuObjVision::Open(This->FutureViewCallContext, btl::CharacterManager::GetCharacter(This->FutureViewCharacterHandle)->GetObjId(), ArtsNameSheet, ArtsNameId);

			This->bFutureViewMenuOpen = true;
			This->FutureViewState = 3;

			break;
		}
		case 3:
		{
			if (This->FutureViewCallContext and not This->FutureViewCallContext->IsTerm())
			{
				break;
			}

			This->FutureViewCallContext = nullptr;
			This->FutureViewState = 4;

			break;
		}
		case 4:
		{
			This->FutureViewElapsed += InUpdateInfo.ElapsedRealTime;

			if (This->FutureViewElapsed < ml::FrameToTime(30.0f))
			{
				break;
			}

			This->FutureViewElapsed = 0.0f;

			btl::ButtonChallengeParams Params;

			Params.Type = btl::ButtonChallengeType_FutureView;
			Params.Mode = btl::ButtonChallengeMode_Single;
			Params.Id = mm::Math::Min(This->FutureViewSuccessCount + btl::BalanceAccess::GetFutureViewButtonChallengeId(), btl::BalanceAccess::GetFutureViewButtonChallengeIdMax());
			Params.Priority = 2;
			Params.CharacterHandle = This->FutureViewCharacterHandle;

			This->FutureViewButtonChallengeHandle = btl::ButtonChallenge::Start(Params);

			GfMenuObjBattleChallengeTelop::ForceClose();

			This->FutureViewState = 5;

			break;
		}
		case 5:
		{
			btl::AttackData* AttackData = GetAttackData(This->FutureViewAttackHandle);

			if ((not AttackData or not AttackData->Flags.Test(btl::AttackDataFlag_FutureViewFailed)) and btl::ButtonChallenge::IsProc())
			{
				This->FutureViewElapsed += InUpdateInfo.ElapsedRealTime;

				if (This->FutureViewElapsed < ml::FrameToTime(40.0f))
				{
					break;
				}

				if (This->FutureViewButtonChallengeHandle)
				{
					btl::ButtonChallenge::AutoSuccessTimingCallback(This->FutureViewButtonChallengeHandle);
				}

				if (This->FutureViewElapsed < ml::FrameToTime(210.0f))
				{
					break;
				}

				btl::ButtonChallenge::Cancel(This->FutureViewButtonChallengeHandle);
			}

			This->FutureViewElapsed = 0.0f;

			if (IsPlayerAutoOperate())
			{
				This->FutureViewElapsed = ml::FrameToTime(90.0f);
			}

			This->FutureViewState = 6;

			[[fallthrough]];
		}
		case 6:
		{
			This->FutureViewElapsed -= InUpdateInfo.ElapsedRealTime;

			if (This->FutureViewElapsed > 0.0f)
			{
				break;
			}

			if (btl::AttackData* AttackData = GetAttackData(This->FutureViewAttackHandle))
			{
				if (AttackData->Flags.Test(btl::AttackDataFlag_FutureViewSuccess))
				{
					if (This->FutureViewSuccessCount != UINT8_MAX)
					{
						This->FutureViewSuccessCount++;
					}

					SpeakFutureViewVoice(btl::TalkTriggerType_FutureView, 1);
				}
				else if (AttackData->Flags.Test(btl::AttackDataFlag_FutureViewFailed))
				{
					This->FutureViewSuccessCount = 0;

					SpeakFutureViewVoice(btl::TalkTriggerType_FutureView, 2);
				}
			}

			fw::EffectManager::Get().Create("ex_miraishi_02");

			if (btl::Character* ShulkCharacter = btl::CharacterManager::GetCharacter(This->FutureViewShulkCharacterHandle))
			{
				ShulkCharacter->PlaySystemSe(ShulkCharacter->GetSeType(btl::SE_TYPE_CHARACTER, GfAttribute_None), 18, true, false);
			}

			This->FutureViewState = 7;

			break;
		}
		case 7:
		{
			This->FutureViewElapsed += InUpdateInfo.ElapsedRealTime;

			if (This->FutureViewElapsed < ml::FrameToTime(16.0f))
			{
				break;
			}

			This->FutureViewElapsed = 0.0f;

			if (This->FutureViewEffectHandle)
			{
				fw::EffectManager::Get().Dead(This->FutureViewEffectHandle);

				This->FutureViewEffectHandle = fw::EffectHandle();
			}

			if (GfGameScene::IsSepiaFilter())
			{
				GfGameEvent::SetColorFilter(true, 5000, 5000, 0.0f);
			}
			else
			{
				GfGameEvent::SetColorFilter(false, NO_INDEX, NO_INDEX, 0.0f);
			}

			if (This->bFutureViewMenuOpen)
			{
				GfMenuObjVision::Close(GfMenuVisionCloseType_Force);

				This->bFutureViewMenuOpen = false;
			}

			if (btl::Character* ShulkCharacter = btl::CharacterManager::GetCharacter(This->FutureViewShulkCharacterHandle))
			{
				ShulkCharacter->StopSe(ShulkCharacter->GetSeType(btl::SE_TYPE_CHARACTER, GfAttribute_None), 17);
			}

			This->FutureViewState = 8;

			break;
		}
		case 8:
		{
			This->FutureViewElapsed += InUpdateInfo.ElapsedRealTime;

			if (This->FutureViewElapsed < ml::FrameToTime(20.0f))
			{
				break;
			}

			SetPause(btl::PauseType_FutureView, false);

			This->FutureViewEnemyObjHandle = GfObjHandle();
			This->FutureViewButtonChallengeHandle = btl::ButtonChallengeHandle();
			This->FutureViewArtsDataType = btl::ArtsDataType_Driver;
			This->FutureViewArtsId = 0;
			This->FutureViewAttackHandle = btl::AttackHandle();
			This->FutureViewElapsed = 0.0f;
			This->FutureViewEffectHandle = fw::EffectHandle();
			This->FutureViewState = 0;
			This->FutureViewCharacterHandle = btl::CharacterHandle();
			This->FutureViewShulkCharacterHandle = btl::CharacterHandle();
			This->bFutureViewMenuOpen = false;

			break;
		}
	}
}

void btl::BattleGlobal::SpeakFutureViewVoice(btl::TalkTriggerType InTriggerType, int32 InParam)
{
	btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

	if (not ControlCharacter)
	{
		return;
	}

	mm::InlineVector<btl::CharacterHandle, 2> SpeakerHandles;

	btl::CharacterManager::ForEachCharacter(
		ControlCharacter->GetObjHandle(),
		btl::CharacterListMode_Friend,
		btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Forward,
		[&](btl::Character* IterCharacter)
	{
		bool bSpeaker;

		if (mm::OneOf(InParam, 1, 2))
		{
			bSpeaker = mm::OneOf(IterCharacter->GetObjId(), GfBladeId_Shulk, GfBladeId_Fiorung);
		}
		else
		{
			bSpeaker = IterCharacter->GetObjId() == GfBladeId_Shulk;
		}

		if (bSpeaker)
		{
			SpeakerHandles.Add(IterCharacter->GetHandle());
		}

		return false;
	});

	if (SpeakerHandles.IsEmpty())
	{
		return;
	}

	btl::TalkManager::NotifyTrigger(SpeakerHandles.Rand(), InTriggerType, InParam);
}

void btl::BattleGlobal::SetAttackFutureViewEnsure(btl::AttackHandle InHandle, bool bInEnable)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Clear(btl::AttackDataFlag_FutureViewSuccess);
		AttackData->Flags.Set(btl::AttackDataFlag_FutureViewFailed, bInEnable);
	}
}

void btl::BattleGlobal::FutureViewButtonChallengeResultProc(btl::ButtonChallengeHandle InHandle, bool bInSuccess)
{
	if (not IsFutureView() or This->FutureViewButtonChallengeHandle != InHandle)
	{
		return;
	}

	btl::AttackData* AttackData = GetAttackData(This->FutureViewAttackHandle);

	if (bInSuccess)
	{
		AttackData->Flags.Set(btl::AttackDataFlag_FutureViewSuccess);
	}
	else
	{
		AttackData->Flags.Set(btl::AttackDataFlag_FutureViewFailed);
	}

	if (This->bFutureViewMenuOpen)
	{
		GfMenuObjVision::Close(AttackData->Flags.Test(btl::AttackDataFlag_FutureViewSuccess) ? GfMenuVisionCloseType_Success : GfMenuVisionCloseType_Failed);

		This->bFutureViewMenuOpen = false;
	}
}

const btl::ArtsData& btl::BattleGlobal::GetFutureViewArtsData()
{
	return btl::DataManager::GetArtsData(This->FutureViewArtsDataType, This->FutureViewArtsId);
}

uint32 btl::BattleGlobal::GetFutureViewRandomSeed(uint32 InValue1, uint32 InValue2)
{
	uint32 RandomIndex1 = InValue1 % mm::CountOf(This->FutureViewRandoms);
	uint32 RandomSeed = This->FutureViewRandoms[RandomIndex1];
	uint32 RandomIndex2 = (RandomSeed >> InValue2) % mm::CountOf(This->FutureViewRandoms);

	if (RandomIndex2 != RandomIndex1)
	{
		RandomSeed ^= This->FutureViewRandoms[RandomIndex2];
	}

	return RandomSeed >> (RandomSeed & 0x7);
}

bool btl::BattleGlobal::IsFutureView()
{
	return This->FutureViewState != 0;
}

bool btl::BattleGlobal::IsFutureViewFilter()
{
	return This->FutureViewState >= 3 and This->FutureViewState <= 7;
}

bool btl::BattleGlobal::IsFutureViewEnemy(GfObjHandle InObjHandle)
{
	return IsFutureView() and This->FutureViewEnemyObjHandle == InObjHandle;
}

bool btl::BattleGlobal::IsEndFutureViewCoolTime()
{
	return This->FutureViewCoolTime <= 0.0f;
}

void btl::BattleGlobal::OrderMindEye(float InDuration)
{
	This->MindEyeOrderRemaining = InDuration;
}

void btl::BattleGlobal::CancelMindEyeOrder()
{
	This->Flags.Clear(btl::BattleGlobalFlag_MindEyeOrder);
	This->MindEyeOrderRemaining = -1.0f;
}

void btl::BattleGlobal::SetMindEyeFinished()
{
	This->Flags.Set(btl::BattleGlobalFlag_MindEyeFinished);
}

bool btl::BattleGlobal::IsMindEyeOrder(bool bInPending)
{
	if (This->Flags.Test(btl::BattleGlobalFlag_MindEyeOrder))
	{
		return true;
	}

	if (bInPending and This->MindEyeOrderRemaining >= 0.0f)
	{
		return true;
	}

	return false;
}

bool btl::BattleGlobal::IsMindEyeFinished()
{
	return This->Flags.Test(btl::BattleGlobalFlag_MindEyeFinished);
}

void btl::BattleGlobal::OrderOCG(float InDuration)
{
	This->OCGOrderRemaining = InDuration;
}

void btl::BattleGlobal::CancelOCGOrder()
{
	This->Flags.Clear(btl::BattleGlobalFlag_OCGOrder);
	This->OCGOrderRemaining = -1.0f;
}

void btl::BattleGlobal::ResetOCG()
{
	This->OCGResultCallContext = nullptr;
	This->OCGContinueCount = 0;
	This->OCGState = 0;
	This->OCGDamageBonus = 0;
	This->OCGRecastBonus = 0;
	This->OCGResistBonus = 0;
	This->OCGDamageRate = 0.0f;
	This->OCGRecastRate = 0;
	This->OCGResistRate = 0;
	This->OCGAddTime = 0.0f;

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->OCGGroupDamage[i] = 0;
	}

	This->OCGCharacterHandle = btl::CharacterHandle();
	This->bOCGMenuOpen = false;
	This->bOCGResultDisp = true;
}

void btl::BattleGlobal::StartOCG(float InDuration, btl::CharacterHandle InCharacterHandle)
{
	CancelOCGOrder();
	ResetOCG();

	This->OCGState = 1;
	This->OCGRemaining = InDuration;
	This->OCGCharacterHandle = InCharacterHandle;

	SetupOCGBonus();
}

void btl::BattleGlobal::EndOCG()
{
	if (This->OCGState == 0)
	{
		return;
	}

	SetPause(btl::PauseType_OCGResult, false);
	ResetBgm();

	if (btl::BattleChallengeManager::IsProc())
	{
		SetBgm(btl::BattleChallengeManager::GetBgmConditionId());
	}
	else
	{
		btl::CharacterManager::SetupBgm(true, IsQuestEventEnemy());
	}

	GfMenuReference::CloseOCG();

	ResetOCG();
}

void btl::BattleGlobal::ContinueOCG()
{
	CancelOCGOrder();

	btl::DataManager::FluctuatePartyGauge(btl::PartyGaugeFluctuateType_OCG);

	float AddTime = BTL_SpSkill_AddTimeRe(0);

	if (This->OCGContinueCount > 0)
	{
		AddTime -= This->OCGContinueCount * BTL_SpSkill_AddTimeDecrease(0);
		AddTime = mm::Math::Max(AddTime, BTL_SpSkill_AddTimeMin(0));
	}

	This->OCGContinueCount++;
	This->OCGRemaining = mm::Math::Min(This->OCGRemaining + AddTime, btl::OCG_TIME_MAX);

	if (btl::Character* OCGCharacter = btl::CharacterManager::GetCharacter(This->OCGCharacterHandle))
	{
		OCGCharacter->PlaySystemSe(btl::SeType_OCG, 1, true, false);
	}

	btl::TalkManager::NotifyTrigger(This->OCGCharacterHandle, btl::TalkTriggerType_OCGStart, This->OCGContinueCount);
}

void btl::BattleGlobal::ResultOCG()
{
	if (IsOCG() and not IsOCGResult())
	{
		This->OCGState = 3;
	}
}

void btl::BattleGlobal::UpdateOCG(const fw::UpdateInfo& InUpdateInfo)
{
	switch (This->OCGState)
	{
		case 1:
		{
			if (btl::Character* OCGCharacter = btl::CharacterManager::GetCharacter(This->OCGCharacterHandle))
			{
				OCGCharacter->PlaySystemSe(btl::SeType_OCG, 1, true, false);
			}

			GfMenuReference::OpenOCG();

			This->bOCGMenuOpen = true;
			This->OCGState = 2;

			break;
		}
		case 2:
		{
			if (not btl::Utility::IsCameraProc())
			{
				This->OCGRemaining -= InUpdateInfo.ElapsedGameTime;
			}

			if (IsGameOver()
				or GfGameManager::IsPlayerDeadSequence()
				or (btl::BattleChallengeManager::IsResult() and not btl::BattleChallengeManager::IsWin()))
			{
				This->bOCGResultDisp = false;
			}
			else if (This->OCGRemaining > 0.0f and IsBattle() and not GfGameManager::IsBattleStop())
			{
				if (btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter())
				{
					if (ControlCharacter->IsBattle())
					{
						break;
					}
				}
			}

			This->OCGState = 3;

			break;
		}
		case 3:
		{
			if (btl::Utility::IsCameraProc())
			{
				break;
			}

			GfMenuReference::CloseOCG();

			This->bOCGMenuOpen = false;

			if (This->bOCGResultDisp)
			{
				if (This->OCGResultCallContext)
				{
					This->OCGResultCallContext->Reset();
				}
				else
				{
					This->OCGResultCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
				}

				uint32 PlayerDamage = This->OCGGroupDamage[0];
				uint32 PartyDamage = 0;

				for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
				{
					PartyDamage += This->OCGGroupDamage[i];
				}

				PlayerDamage = mm::Math::Min(PlayerDamage, btl::OCG_DAMAGE_MAX);
				PartyDamage = mm::Math::Min(PartyDamage, btl::OCG_DAMAGE_MAX);

				GfMenuReference::StartOCGResult(This->OCGResultCallContext, PlayerDamage, PartyDamage);

				btl::TalkManager::NotifyTrigger(This->OCGCharacterHandle, btl::TalkTriggerType_OCGResult);

				SetPause(btl::PauseType_OCGResult, true);

				This->OCGRemaining = 10.0f;
			}
			else
			{
				This->OCGRemaining = 0.0f;
			}

			This->OCGState = 4;

			break;
		}
		case 4:
		{
			This->OCGRemaining -= InUpdateInfo.ElapsedRealTime;

			if (This->OCGRemaining > 0.0f)
			{
				if (This->OCGResultCallContext and not This->OCGResultCallContext->IsTerm())
				{
					break;
				}
			}

			SetPause(btl::PauseType_OCGResult, false);

			This->OCGState = 5;

			[[fallthrough]];
		}
		case 5:
		{
			EndOCG();

			return;
		}
	}

	if (IsOCG() and not IsOCGResult() and not IsBgm(GfBgmId_OCG))
	{
		SetBgm(GfBgmId_OCG);
	}
}

void btl::BattleGlobal::SetupOCGBonus()
{
	uint32 DamageBonus = 0;

	if (This->OCGCount == btl::OCG_COUNT_MAX)
	{
		DamageBonus = BTL_SpSkill_DmgNum2(0) - 100;
	}
	else
	{
		float BonusDamageFactor = BTL_SpSkill_DmgNum1(0);

		if (BonusDamageFactor > MM_SMALL_FLOAT)
		{
			DamageBonus = (BTL_SpSkill_DmgNum3(0) - 100) + (This->OCGCount / BonusDamageFactor);
		}
	}

	This->OCGDamageRate = mm::Math::Min(mm::Math::FNext(DamageBonus / 100.0f), mm::Math::FDiv(btl::OCG_BONUS_MAX - 100, 100.0f));
	This->OCGDamageBonus = mm::Math::Min(DamageBonus + 100, btl::OCG_BONUS_MAX);

	uint32 RecastBonus = 0;

	if (This->OCGCount == btl::OCG_COUNT_MAX)
	{
		RecastBonus = BTL_SpSkill_RecastNum3(0) - 100;
	}
	else
	{
		float BonusRecastFactor = BTL_SpSkill_RecastNum2(0);

		if (BonusRecastFactor > MM_SMALL_FLOAT)
		{
			RecastBonus = (BTL_SpSkill_RecastNum1(0) - 100) + (This->OCGCount / BonusRecastFactor);
		}
	}

	This->OCGRecastRate = mm::Math::Min(mm::Math::FNext(RecastBonus / 100.0f), mm::Math::FDiv(btl::OCG_BONUS_MAX - 100, 100.0f));
	This->OCGRecastBonus = mm::Math::Min(RecastBonus + 100, btl::OCG_BONUS_MAX);

	uint32 ResistBonus = 0;

	if (This->OCGCount == btl::OCG_COUNT_MAX)
	{
		ResistBonus = BTL_SpSkill_ResistNum3(0);
	}
	else
	{
		float BonusResistFactor = BTL_SpSkill_ResistNum2(0);

		if (BonusResistFactor > MM_SMALL_FLOAT)
		{
			ResistBonus = BTL_SpSkill_ResistNum1(0) + (This->OCGCount / BonusResistFactor);
		}
	}

	This->OCGResistRate = mm::Math::Min(mm::Math::FNext(ResistBonus / 100.0f), 100.0f);
	This->OCGResistBonus = mm::Math::Min(ResistBonus, 100);
}

float btl::BattleGlobal::GetOCGDamageRate()
{
	return This->OCGDamageRate;
}

float btl::BattleGlobal::GetOCGRecastRate()
{
	return This->OCGRecastRate;
}

float btl::BattleGlobal::GetOCGResistRate()
{
	return This->OCGResistRate;
}

float btl::BattleGlobal::GetOCGRemainingRate()
{
	return mm::Math::Sat(This->OCGRemaining / btl::OCG_TIME_MAX);
}

uint32 btl::BattleGlobal::GetOCGCount()
{
	return This->OCGCount;
}

uint32 btl::BattleGlobal::GetOCGDamageBonus()
{
	return This->OCGDamageBonus;
}

uint32 btl::BattleGlobal::GetOCGRecastBonus()
{
	return This->OCGRecastBonus;
}

uint32 btl::BattleGlobal::GetOCGResistBonus()
{
	return This->OCGResistBonus;
}

void btl::BattleGlobal::AddOCGCount(const btl::ArtsData* InArtsData)
{
	if (not InArtsData)
	{
		return;
	}

	if (This->OCGState == 0)
	{
		return;
	}

	if (This->OCGCount >= btl::OCG_COUNT_MAX)
	{
		return;
	}

	uint8 AddCount = 0;

	if (InArtsData->GetType() == btl::ArtsDataType_Driver)
	{
		AddCount += InArtsData->IsArt() ? 1 : 0;
	}
	else if (mm::OneOf(InArtsData->GetType(), btl::ArtsDataType_Blade, btl::ArtsDataType_SpAttack))
	{
		AddCount += BTL_SpSkill_SpRev(0);
	}

	if (AddCount == 0)
	{
		return;
	}

	uint16 PrevOCGCount = This->OCGCount;

	This->OCGCount = mm::Math::Min(This->OCGCount + AddCount, btl::OCG_COUNT_MAX);

	if (This->OCGCount == btl::OCG_COUNT_MAX or (This->OCGCount / 100) > (PrevOCGCount / 100))
	{
		btl::TalkManager::NotifyTrigger(This->OCGCharacterHandle, btl::TalkTriggerType_OCGCount, This->OCGCount);
	}

	SetupOCGBonus();
}

void btl::BattleGlobal::AddOCGDamage(uint32 InGroupIndex, uint32 InDamage)
{
	if (InGroupIndex >= btl::PLAYER_GROUP_MAX)
	{
		return;
	}

	if (This->OCGState == 0)
	{
		return;
	}

	This->OCGGroupDamage[InGroupIndex] = mm::Math::Min(This->OCGGroupDamage[InGroupIndex] + InDamage, btl::OCG_DAMAGE_MAX);
}

void btl::BattleGlobal::AddOCGTime(btl::OCGAddTimeType InType)
{
	if (This->OCGState == 0)
	{
		return;
	}

	uint32 AddTimeMax = BTL_SpSkill_AddTimeMax(0);

	if (This->OCGAddTime >= AddTimeMax)
	{
		return;
	}

	float AddTime = 0.0f;

	switch (InType)
	{
		case btl::OCGAddTimeType_ElementalComboStage1:
			AddTime = BTL_SpSkill_AddTimeBC1(0);
			break;
		case btl::OCGAddTimeType_ElementalComboStage2:
			AddTime = BTL_SpSkill_AddTimeBC2(0);
			break;
		case btl::OCGAddTimeType_ElementalComboStage3:
			AddTime = BTL_SpSkill_AddTimeBC3(0);
			break;
		case btl::OCGAddTimeType_Break:
			AddTime = BTL_SpSkill_AddTimeDC1(0);
			break;
		case btl::OCGAddTimeType_Down:
			AddTime = BTL_SpSkill_AddTimeDC2(0);
			break;
		case btl::OCGAddTimeType_Rising:
			AddTime = BTL_SpSkill_AddTimeDC3(0);
			break;
		case btl::OCGAddTimeType_Smash:
			AddTime = BTL_SpSkill_AddTimeDC4(0);
			break;
		case btl::OCGAddTimeType_UniteCombo2Stages:
			AddTime = BTL_SpSkill_AddTimeFC2(0);
			break;
		case btl::OCGAddTimeType_UniteCombo3Stages:
			AddTime = BTL_SpSkill_AddTimeFC3(0);
			break;
		case btl::OCGAddTimeType_UniteCombo4Stages:
			AddTime = BTL_SpSkill_AddTimeFC4(0);
			break;
		case btl::OCGAddTimeType_UniteCombo5Stages:
			AddTime = BTL_SpSkill_AddTimeFC5(0);
			break;
		case btl::OCGAddTimeType_UniteCombo6Stages:
			AddTime = BTL_SpSkill_AddTimeFC6(0);
			break;
		case btl::OCGAddTimeType_UniteCombo7Stages:
			AddTime = BTL_SpSkill_AddTimeFC7(0);
			break;
	}

	if (AddTime <= 0.0f)
	{
		return;
	}

	This->OCGAddTime += AddTime;

	if (This->OCGAddTime > AddTimeMax)
	{
		AddTime -= This->OCGAddTime - AddTimeMax;

		This->OCGAddTime = AddTimeMax;
	}

	This->OCGRemaining = mm::Math::Min(This->OCGRemaining + AddTime, btl::OCG_TIME_MAX);
}

bool btl::BattleGlobal::IsOCG()
{
	return This->OCGState != 0;
}

bool btl::BattleGlobal::IsOCGOrder(bool bInPending)
{
	if (This->Flags.Test(btl::BattleGlobalFlag_OCGOrder))
	{
		return true;
	}

	if (bInPending and This->OCGOrderRemaining >= 0.0f)
	{
		return true;
	}

	return false;
}

bool btl::BattleGlobal::IsOCGResult()
{
	return This->OCGState >= 3;
}

btl::AttackHandle btl::BattleGlobal::CreateAttackData(GfObjHandle InTargetObjHandle)
{
	btl::AttackHandle Handle;

	Handle.Counter = This->AttackHandleCounter.Next();

	AddAttackDamage(Handle, InTargetObjHandle, 0, true);

	return Handle;
}

btl::AttackData* btl::BattleGlobal::GetAttackData(btl::AttackHandle InHandle)
{
	for (btl::AttackData& AttackData : This->Attacks)
	{
		if (AttackData.Handle == InHandle)
		{
			AttackData.Flags.Set(btl::AttackDataFlag_Update);

			return &AttackData;
		}
	}

	return nullptr;
}

void btl::BattleGlobal::UpdateAttackData(btl::AttackHandle InHandle)
{
	GetAttackData(InHandle);
}

void btl::BattleGlobal::AddAttackDamage(btl::AttackHandle InHandle, GfObjHandle InTargetObjHandle, uint32 InDamage, bool bInCreateNew)
{
	if (InHandle and not bInCreateNew)
	{
		if (btl::AttackData* AttackData = GetAttackData(InHandle))
		{
			if (not InTargetObjHandle or btl::CharacterManager::GetCharacterHandle(InTargetObjHandle) == AttackData->TargetCharacterHandle)
			{
				AttackData->Damage += InDamage;
				AttackData->DamageCount++;
			}

			return;
		}
	}

	if (This->Attacks.IsFull())
	{
		This->Attacks.RemoveAt(0);
	}

	bool bChainAttack = btl::ChainAttackManager::IsProc(true);
	btl::AttackData& AttackData = This->Attacks.Add();

	AttackData.Handle = InHandle;
	AttackData.Damage = InDamage;
	AttackData.TargetCharacterHandle = btl::CharacterManager::GetCharacterHandle(InTargetObjHandle);
	AttackData.DamageCount = 1;
	AttackData.Flags.Set(btl::AttackDataFlag_Update);
	AttackData.Flags.Set(btl::AttackDataFlag_EndResistantAttributeBreakDamage, not bChainAttack);
	AttackData.Flags.Set(btl::AttackDataFlag_ChainAttack, bChainAttack);
	AttackData.Flags.Set(btl::AttackDataFlag_EnableAddAttribute);
	AttackData.Flags.Set(btl::AttackDataFlag_ValidRange);
}

void btl::BattleGlobal::AddAttackDamageRate(btl::AttackHandle InHandle, float InRate, bool bInEnhance)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->DamageRate += InRate;

		if (bInEnhance)
		{
			AttackData->Flags.Set(btl::AttackDataFlag_Enhance);
		}
	}
}

void btl::BattleGlobal::MulAttackDamageRate(btl::AttackHandle InHandle, float InRate, bool bInEnhance)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->DamageRate *= InRate;

		if (bInEnhance)
		{
			AttackData->Flags.Set(btl::AttackDataFlag_Enhance);
		}
	}
}

void btl::BattleGlobal::SetValidAttackRange(btl::AttackHandle InHandle, bool bInEnable)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_ValidRange, bInEnable);
	}
}

void btl::BattleGlobal::SetEnableAddAttributeAttack(btl::AttackHandle InHandle, bool bInEnable)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_EnableAddAttribute, bInEnable);
	}
}

void btl::BattleGlobal::SetResistantAttributeBreakDamageEnd(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_EndResistantAttributeBreakDamage);
	}
}

void btl::BattleGlobal::SetJustDistanceAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_JustDistance);
	}
}

void btl::BattleGlobal::SetAchieveBackAttack(btl::AttackHandle InHandle, bool bInEnable)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_AchieveBackAttack, bInEnable);
	}
}

void btl::BattleGlobal::SetAttackAttribute(btl::AttackHandle InHandle, GfAttribute InAttribute)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Attribute = InAttribute;
	}
}

void btl::BattleGlobal::SetShootBulletAttack(btl::AttackHandle InHandle, bool bInEnable)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_NoShootBullet, not bInEnable);
	}
}

void btl::BattleGlobal::SetPermitArtsAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_PermitArts);
	}
}

void btl::BattleGlobal::SetAngryArtsAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_AngryArts);
	}
}

void btl::BattleGlobal::SetCriticalRecastEnhanceEnd(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_CriticalRecastEnhanceEnd);
	}
}

void btl::BattleGlobal::SetEndDropHealPotion2(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_EndDropHealPotion2);
	}
}

void btl::BattleGlobal::EndAttackSe(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		AttackData->Flags.Set(btl::AttackDataFlag_EndSe);
	}
}

GfObjHandle btl::BattleGlobal::GetAttackMainTargetHandle(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(AttackData->TargetCharacterHandle))
		{
			return Character->GetObjHandle();
		}
	}

	return GfObjHandle();
}

uint32 btl::BattleGlobal::GetAttackDamage(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Damage;
	}

	return NO_INDEX;
}

float btl::BattleGlobal::GetAttackDamageRate(btl::AttackHandle InHandle, bool& bOutEnhance)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		bOutEnhance = AttackData->Flags.Test(btl::AttackDataFlag_Enhance);

		return AttackData->DamageRate;
	}

	bOutEnhance = false;

	return 1.0f;
}

GfAttribute btl::BattleGlobal::GetAttackAttribute(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Attribute;
	}

	return GfAttribute_None;
}

btl::FutureViewResult btl::BattleGlobal::GetAttackFutureViewResult(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		if (AttackData->Flags.Test(btl::AttackDataFlag_FutureViewSuccess))
		{
			return btl::FutureViewResult_Prevent;
		}

		if (AttackData->Flags.Test(btl::AttackDataFlag_FutureViewFailed))
		{
			return btl::FutureViewResult_Ensure;
		}
	}

	return btl::FutureViewResult_None;
}

bool btl::BattleGlobal::IsValidAttackRange(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_ValidRange);
	}

	return true;
}

bool btl::BattleGlobal::IsJustDistanceAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_JustDistance);
	}

	return false;
}

bool btl::BattleGlobal::IsAchieveBackAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_AchieveBackAttack);
	}

	return false;
}

bool btl::BattleGlobal::IsShootBulletAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return not AttackData->Flags.Test(btl::AttackDataFlag_NoShootBullet);
	}

	return true;
}

bool btl::BattleGlobal::IsPermitArtsAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_PermitArts);
	}

	return false;
}

bool btl::BattleGlobal::IsChainAttackDamage(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_ChainAttack);
	}

	return false;
}

bool btl::BattleGlobal::IsEnableAddAttributeAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_EnableAddAttribute);
	}

	return true;
}

bool btl::BattleGlobal::IsEnableResistantAttributeBreakDamage(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return not AttackData->Flags.Test(btl::AttackDataFlag_EndResistantAttributeBreakDamage);
	}

	return true;
}

bool btl::BattleGlobal::IsPlayAttackSe(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return not AttackData->Flags.Test(btl::AttackDataFlag_EndSe);
	}

	return true;
}

bool btl::BattleGlobal::IsAngryArtsAttack(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_AngryArts);
	}

	return false;
}

bool btl::BattleGlobal::IsEndCriticalRecastEnhance(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_CriticalRecastEnhanceEnd);
	}

	return false;
}

bool btl::BattleGlobal::IsEndDropHealPotion2(btl::AttackHandle InHandle)
{
	if (btl::AttackData* AttackData = GetAttackData(InHandle))
	{
		return AttackData->Flags.Test(btl::AttackDataFlag_EndDropHealPotion2);
	}

	return false;
}

bool btl::BattleGlobal::IsEnableBattle()
{
	return not GfGameManager::IsBattleStop();
}

bool btl::BattleGlobal::IsEvent()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Event);
}

bool btl::BattleGlobal::IsBattle()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Battle);
}

bool btl::BattleGlobal::IsAutoCamera()
{
	return This->Flags.Test(btl::BattleGlobalFlag_AutoCamera);
}

bool btl::BattleGlobal::IsRoom()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Room);
}

bool btl::BattleGlobal::IsBattleStartNow()
{
	return This->Flags.Test(btl::BattleGlobalFlag_BattleJustStart);
}

bool btl::BattleGlobal::IsQuestEventEnemy()
{
	return This->Flags.Test(btl::BattleGlobalFlag_QuestEventEnemy);
}

bool btl::BattleGlobal::IsChildDead()
{
	return This->Flags.Test(btl::BattleGlobalFlag_ChildDead);
}

bool btl::BattleGlobal::IsBossEnemy()
{
	return This->Flags.Test(btl::BattleGlobalFlag_BossEnemy);
}

bool btl::BattleGlobal::IsNamedEnemy()
{
	return This->Flags.Test(btl::BattleGlobalFlag_NamedEnemy);
}

bool btl::BattleGlobal::IsSpPlayerZombieEnemy()
{
	return This->Flags.Test(btl::BattleGlobalFlag_SpPlayerZombieEnemy);
}

bool btl::BattleGlobal::IsHpLimitQuest()
{
	return This->Flags.Test(btl::BattleGlobalFlag_HpLimitQuest);
}

bool btl::BattleGlobal::IsBattleDisadvantage()
{
	return This->Flags.Test(btl::BattleGlobalFlag_BattleDisadvantage);
}

bool btl::BattleGlobal::IsPutAwayWeapon()
{
	return This->Flags.Test(btl::BattleGlobalFlag_PutAwayWeapon);
}

bool btl::BattleGlobal::IsExitBattle()
{
	return This->Flags.Test(btl::BattleGlobalFlag_ExitBattle);
}

bool btl::BattleGlobal::IsFallDead()
{
	return This->Flags.Test(btl::BattleGlobalFlag_FallDead);
}

bool btl::BattleGlobal::IsGameOver()
{
	return This->Flags.Test(btl::BattleGlobalFlag_GameOver) or GfGameManager::IsPlayerDeadSequence();
}

bool btl::BattleGlobal::IsMainTarget()
{
	return This->Flags.Test(btl::BattleGlobalFlag_MainTarget);
}

bool btl::BattleGlobal::IsPlayerAutoOperate()
{
	return This->Flags.Test(btl::BattleGlobalFlag_PlayerAutoOperate) and This->Flags.Test(btl::BattleGlobalFlag_EnableAutoBattle);
}

bool btl::BattleGlobal::IsButtonChallengeAutoSuccess()
{
	return IsPlayerAutoOperate() or This->Flags.Test(btl::BattleGlobalFlag_AutoButtonChallenge);
}

bool btl::BattleGlobal::IsSuspendCombo()
{
	return This->Flags.Test(btl::BattleGlobalFlag_SuspendCombo);
}

bool btl::BattleGlobal::IsPause(btl::PauseType InType)
{
	if (InType == btl::PauseType_COUNT)
	{
		return This->PauseBitmap.TestAny();
	}
	else
	{
		return This->PauseBitmap.Test(InType);
	}
}

bool btl::BattleGlobal::IsElementalComboDirector()
{
	return This->Flags.Test(btl::BattleGlobalFlag_ElementalComboDirector) or IsElementalComboCameraProc();
}

bool btl::BattleGlobal::IsElementalComboCameraProc()
{
	return This->ElementalComboCamera != nullptr;
}

bool btl::BattleGlobal::IsUniteComboCameraProc()
{
	return This->UniteComboCamera != nullptr;
}

bool btl::BattleGlobal::IsValidAutoMode()
{
	return This->Flags.Test(btl::BattleGlobalFlag_EnableAutoBattle);
}

float btl::BattleGlobal::GetDifficultyEnemyPower()
{
	return This->DifficultyEnemyPower;
}

float btl::BattleGlobal::GetDifficultyChainAttackDamageRate()
{
	return This->DifficultyChainAttackDamageRate;
}

float btl::BattleGlobal::GetDifficultyAwakeningPartyGauge()
{
	return This->DifficultyAwakeningPartyGauge;
}

float btl::BattleGlobal::GetDifficultyBossReactionRate()
{
	return This->DifficultyBossReactionRate;
}

float btl::BattleGlobal::GetDifficultyPlayerCriticalChainRate()
{
	return This->DifficultyPlayerCriticalChainRate;
}

float btl::BattleGlobal::GetDifficultyEnemyRecastRate()
{
	return This->DifficultyEnemyRecastSpeed;
}

float btl::BattleGlobal::GetDifficultyPlayerBladeArtsRecastRate()
{
	return This->DifficultyPlayerArtsRecastSpeed;
}

float btl::BattleGlobal::GetDifficultyPlayerHpRecoveryRate()
{
	return This->DifficultyPlayerHpRecoveryRate;
}

float btl::BattleGlobal::GetDifficultyPlayerSupportArtsRecastRate()
{
	return This->DifficultyPlayerSupportRecastSpeed;
}

float btl::BattleGlobal::GetDifficultyPlayerPartyGaugeRate()
{
	return This->DifficultyPlayerPartyGaugeRate;
}

float btl::BattleGlobal::GetDifficultyEnemyDebuffDurationRate()
{
	return This->DifficultyEnemyDebuffDurationRate;
}

float btl::BattleGlobal::GetDifficultyEnemyFightComboSpeedRate()
{
	return This->DifficultyEnemyFightComboSpeedRate;
}

float btl::BattleGlobal::GetDifficultyElementalComboSpeedRate()
{
	return This->DifficultyElementalComboSpeedRate;
}

float btl::BattleGlobal::GetDifficultyHateDecayRate()
{
	return This->DifficultyHateDecayRate;
}

float btl::BattleGlobal::GetDifficultyEnhanceBallHateMin()
{
	return This->DifficultyEnhanceBallHateMin;
}

float btl::BattleGlobal::GetDifficultyEnhanceBallHateRate()
{
	return This->DifficultyEnhanceBallHateRate;
}

float btl::BattleGlobal::GetDifficultyEnhanceBallRecastRate()
{
	return This->DifficultyEnhanceBallRecastRate;
}

float btl::BattleGlobal::GetDifficultyEnemyStatusRate()
{
	return This->DifficultyEnemyStatusRate;
}

bool btl::BattleGlobal::IsDifficultyEasy()
{
	return This->DifficultyEnemyPower < 1.0f;
}

bool btl::BattleGlobal::IsDifficultyEasyOrNormal()
{
	return This->DifficultyEnemyPower <= 1.0f;
}

bool btl::BattleGlobal::IsDifficultyAngryBuff()
{
	return This->bDifficultyAngryBuff;
}

bool btl::BattleGlobal::IsRally()
{
	return This->bRally;
}

bool btl::BattleGlobal::IsPartyGaugeLock()
{
	return This->Flags.Test(btl::BattleGlobalFlag_PartyGaugeLock);
}

bool btl::BattleGlobal::IsSirenSpAttack()
{
	return This->Flags.Test(btl::BattleGlobalFlag_SirenSpAttack);
}

bool btl::BattleGlobal::IsPreciousMenu()
{
	return This->Flags.Test(btl::BattleGlobalFlag_PreciousMenu);
}

bool btl::BattleGlobal::IsQuestCompleteMenu()
{
	return This->Flags.Test(btl::BattleGlobalFlag_QuestCompleteMenu);
}

bool btl::BattleGlobal::IsTutorialMenu()
{
	return This->Flags.Test(btl::BattleGlobalFlag_TutorialMenu);
}

bool btl::BattleGlobal::IsMenu()
{
	return IsPreciousMenu() or IsQuestCompleteMenu() or IsTutorialMenu();
}

bool btl::BattleGlobal::IsNoAIBladeChange()
{
	return This->NoAIBladeChangeRemaining > 0.0f;
}

bool btl::BattleGlobal::IsAwakening()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Awakening);
}

bool btl::BattleGlobal::IsAlwaysAwakening()
{
	return This->Flags.Test(btl::BattleGlobalFlag_AlwaysAwakening);
}

bool btl::BattleGlobal::IsAlwaysHikari()
{
	return This->Flags.Test(btl::BattleGlobalFlag_AlwaysHikari);
}

bool btl::BattleGlobal::IsAwakeningOrder(bool bInPending)
{
	if (This->Flags.Test(btl::BattleGlobalFlag_AwakeningOrder))
	{
		return true;
	}

	if (bInPending and This->AwakeningOrderRemaining >= 0.0f)
	{
		return true;
	}

	return false;
}

bool btl::BattleGlobal::IsAwakeningFinished()
{
	return This->Flags.Test(btl::BattleGlobalFlag_AwakeningFinished);
}

bool btl::BattleGlobal::IsAwakeningWin()
{
	return This->Flags.Test(btl::BattleGlobalFlag_AwakeningWin);
}

bool btl::BattleGlobal::IsHikari()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Hikari);
}

bool btl::BattleGlobal::IsPneuma()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Pneuma);
}

bool btl::BattleGlobal::IsHikariSpAttackEnable()
{
	return This->Flags.Test(btl::BattleGlobalFlag_HikariSpAttackEnable);
}

bool btl::BattleGlobal::IsShift()
{
	return This->Flags.Test(btl::BattleGlobalFlag_Shift);
}

uint32 btl::BattleGlobal::GetBattleId()
{
	return This->BattleId;
}

uint32 btl::BattleGlobal::GetPartyGaugeMax()
{
	return This->PartyGaugeMax;
}

void btl::BattleGlobal::SetPartyGaugeMax(uint32 InValue)
{
	This->PartyGaugeMax = InValue;
}

uint32 btl::BattleGlobal::GetRexGroupIndex()
{
	return mm::IndexCast<uint32>(This->RexPartyIndex);
}

uint32 btl::BattleGlobal::GetElmaGroupIndex()
{
	return mm::IndexCast<uint32>(This->ElmaPartyIndex);
}

uint32 btl::BattleGlobal::GetHomuraSlot()
{
	return mm::IndexCast<uint32>(This->HomuraSlotIndex);
}

uint32 btl::BattleGlobal::GetHomuraHikariSlot()
{
	return IsHikari() ? GF_DRIVER_BLADE_SLOT_HIKARI : GetHomuraSlot();
}

uint32 btl::BattleGlobal::GetPlayerDeadCount()
{
	return This->PlayerDeadCount;
}

uint32 btl::BattleGlobal::GetEnemyDeadCount()
{
	return This->EnemyDeadCount;
}

float btl::BattleGlobal::GetRealTimeElapsed()
{
	return This->RealTimeElapsed;
}

float btl::BattleGlobal::GetPlaySpeed()
{
	return This->PlaySpeed;
}

float btl::BattleGlobal::GetMoneyDamageBonusRate()
{
	return This->MoneyDamageBonusRate;
}

float btl::BattleGlobal::GetRescueGameOverRate()
{
	return This->RescueGameOverRate;
}

float btl::BattleGlobal::GetEtherCubeDropRate()
{
	return This->EtherCubeDropRate;
}

float btl::BattleGlobal::GetMoveYMin()
{
	return This->MoveYMin;
}

btl::BattleGlobal::BattleGlobal()
{
	ShakeCameraManager = mm::New<btl::ShakeCameraManager>(MM_TAG_ALLOC(GfMem_Program));

	InitializeAutoAttackArts();
	InitializeElementalComboFlow();

	SetupDifficultyData(GfGameDifficulty_Normal);
}

btl::BattleGlobal::~BattleGlobal()
{
	mm::Delete(GfMem_Program, ShakeCameraManager);
}

void btl::BattleGlobal::InitializeAutoAttackArts()
{
	mm::Mem::Zero(AutoAttackArtsTable, sizeof(AutoAttackArtsTable));

	for (uint32 IterArtsId : BTL_Arts_Dr)
	{
		if (BTL_Arts_Dr_Normal(IterArtsId))
		{
			uint32 DriverId = BTL_Arts_Dr_Driver(IterArtsId);
			uint32 WeaponTypeId = BTL_Arts_Dr_WpnType(IterArtsId);

			if (DriverId < GF_DRIVER_MAX and not AutoAttackArtsTable[DriverId - 1][WeaponTypeId - 1][0])
			{
				uint32 ArtsId = IterArtsId;
				uint32 ChainIndex = 0;

				do
				{
					if (AutoAttackArtsTable[DriverId - 1][WeaponTypeId - 1][ChainIndex])
					{
						break;
					}

					AutoAttackArtsTable[DriverId - 1][WeaponTypeId - 1][ChainIndex] = ArtsId;

					ArtsId = BTL_Arts_Dr_NextArts(ArtsId);
					ChainIndex++;
				}
				while (ArtsId);
			}
		}
	}
}

void btl::BattleGlobal::InitializeElementalComboFlow()
{
	for (uint32 i = 1; i < ELEMENTAL_COMBO_MAX; ++i)
	{
		btl::ElementalComboFlowData& ElementalComboData = ElementalComboFlow[i];
		bool bRoute = BTL_ElementalCombo_Route(i) != 0;

		if (bRoute)
		{
			ElementalComboData.PreComboId = BTL_ElementalCombo_PreCombo(i);
		}

		ElementalComboData.Stage = BTL_ElementalCombo_ComboStage(i);
		ElementalComboData.Attribute = (GfAttribute)BTL_ElementalCombo_Atr(i);
		ElementalComboData.NarratorParam = BTL_ElementalCombo_NaID(i);

		if (bRoute)
		{
			btl::ElementalComboFlowData& PreElementalComboData = ElementalComboFlow[ElementalComboData.PreComboId];

			PreElementalComboData.NextComboId[ElementalComboData.Attribute - 1] = i;
		}
	}

	for (uint32 i = 1; i < ELEMENTAL_COMBO_MAX; ++i)
	{
		btl::ElementalComboFlowData& ElementalComboData = ElementalComboFlow[i];

		for (GfAttribute Attribute = GfAttribute_Fire; Attribute < GfAttribute_COUNT; ++Attribute)
		{
			if (uint32 NextRouteComboId = ElementalComboData.NextComboId[Attribute - 1])
			{
				MM_ASSERT(ElementalComboData.NextRouteCount < 2);

				ElementalComboData.NextRouteComboId[ElementalComboData.NextRouteCount] = NextRouteComboId;
				ElementalComboData.NextRouteCount++;
			}
		}
	}
}
