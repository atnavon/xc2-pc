#include "BattleManager.h"

#include "AIManager.h"
#include "BalanceAccess.h"
#include "BattleChallengeManager.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "EffectManager.h"
#include "HateRingManager.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "fw/Framework.h"

#include "gf/GfBdat_FLD_EnemyGroup.h"
#include "gf/GfBdat_FLD_QuestBattle.h"
#include "gf/GfEventManager.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameTarget.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjCommon.h"
#include "gf/GfObjPropertyPc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPlayFactory.h"

void btl::BattleManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	fw::UpdateInfo UpdateInfo = InUpdateInfo;

	if (btl::BattleGlobal::IsMenu()
		or btl::ChainAttackManager::IsStartDirector()
		or btl::SpAttackManager::IsMovie())
	{
		UpdateInfo.ElapsedGameTime = 0.0f;
		UpdateInfo.GameUpdateSpeed = 0.0f;
	}
	else
	{
		float GameSpeed = fw::Framework::Get().GetLayerSpeed(GfObjLayer_Game1);

		UpdateInfo.ElapsedGameTime *= GameSpeed;
		UpdateInfo.GameUpdateSpeed *= GameSpeed;
	}

	This->PreUpdate(UpdateInfo);

	btl::DataManager::PreUpdate(UpdateInfo);
	btl::BattleGlobal::PreUpdate(UpdateInfo);
	btl::CharacterManager::PreUpdate(UpdateInfo);
	btl::BattleChallengeManager::PreUpdate(UpdateInfo);
	btl::ChainAttackManager::PreUpdate(UpdateInfo);
	btl::DataManager::Update(UpdateInfo);
	btl::UIManager::Update(UpdateInfo);
	btl::BattleGlobal::Update(UpdateInfo);
	btl::CharacterManager::Update(UpdateInfo);
	btl::BattleChallengeManager::Update(UpdateInfo);
	btl::BladeArtsManager::Update(UpdateInfo);
	btl::BladeChangeManager::Update(UpdateInfo);
	btl::SpAttackManager::Update(UpdateInfo);
	btl::ChainAttackManager::Update(UpdateInfo);
	btl::HateRingManager::Update(UpdateInfo);
	btl::EffectManager::Update(UpdateInfo);
	btl::TalkManager::Update(UpdateInfo);
	btl::AIManager::Update(UpdateInfo);
}

void btl::BattleManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	btl::DataManager::PostUpdate(InUpdateInfo);
	btl::BattleGlobal::PostUpdate(InUpdateInfo);
	btl::CharacterManager::PostUpdate(InUpdateInfo);
}

void btl::BattleManager::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This->bMapJumpClear)
	{
		return;
	}

	bool bGameOver = CheckGameOver(InUpdateInfo);

	if (bGameOver)
	{
		if (not This->bEnemyWinVoicePlay)
		{
			btl::CharacterManager::PlayEnemyWinVoice();

			This->bEnemyWinVoicePlay = true;
		}

		This->bPendingDeadSequence = true;

		if (btl::Utility::IsEnableDeadSequence())
		{
			GfPlayFactory::CreatePlayerDead(GfDeadType_Battle);

			This->bPendingDeadSequence = false;
		}
	}
	else
	{
		This->bEnemyWinVoicePlay = false;
		This->bPendingDeadSequence = false;
	}

	btl::BattleGlobal::SetGameOver(bGameOver);
	btl::BattleGlobal::SetRescueGameOverRate(This->RescueGameOverElapsed / btl::RESCUE_GAME_OVER_TIME);

	CheckBattle();
	CheckTargetMode();
	CheckInBattle();
}

bool btl::BattleManager::CheckGameOver(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsPlayEvent())
	{
		return false;
	}

	if (This->bPendingDeadSequence)
	{
		return true;
	}

	if (btl::BattleGlobal::IsSpPlayerZombieEnemy())
	{
		return false;
	}

	if (not GfGameManager::IsExecQuestComplete())
	{
		GfObjHandle LeaderObjHandle = btl::Utility::GetLeader();

		if (btl::Character* LeaderCharacter = btl::CharacterManager::GetCharacter(LeaderObjHandle))
		{
			if (btl::BattleGlobal::IsFallDead() or not btl::CharacterManager::IsExistAlivePlayer())
			{
				return true;
			}

			if (btl::BattleGlobal::IsBattle() or (LeaderCharacter->IsBattle() and not btl::BattleGlobal::IsAwakeningWin()))
			{
				if (LeaderCharacter->IsDead())
				{
					if (btl::DataManager::GetPartyGauge() < btl::PARTY_GAUGE_SEGMENT_MAX)
					{
						return true;
					}

					if (not LeaderCharacter->IsEnableRescueTarget())
					{
						return true;
					}

					This->RescueGameOverElapsed += InUpdateInfo.ElapsedGameTime;

					if (This->RescueGameOverElapsed < btl::RESCUE_GAME_OVER_TIME)
					{
						return false;
					}

					return not btl::CharacterManager::ForEachCharacter(
						LeaderObjHandle,
						btl::CharacterListMode_Friend,
						btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward | btl::CharacterListSkipFlag_Self,
						[](btl::Character* IterCharacter)
					{
						return IterCharacter->IsRescue();
					});
				}
			}
		}
	}

	This->RescueGameOverElapsed = 0.0f;

	return false;
}

void btl::BattleManager::CheckBattle()
{
	bool bJustStart = false;

	if (GfGameManager::IsBattle())
	{
		bool bStopBattle = true;

		if (btl::BattleGlobal::IsBattle())
		{
			bool bExistBattleEnemy = btl::CharacterManager::IsExistBattleEnemy(nullptr, GfObjHandle(), false);

			if ((bExistBattleEnemy and btl::BattleGlobal::IsEnableBattle())
				or btl::Utility::IsCameraProc()
				or btl::ChainAttackManager::IsProc(false)
				or btl::BattleGlobal::IsGameOver()
				or (btl::BattleChallengeManager::IsProc() and not btl::BattleChallengeManager::IsRetryProc())
				or btl::BattleGlobal::IsFutureView())
			{
				bStopBattle = false;
			}
			else
			{
				if (not bExistBattleEnemy and not btl::BattleGlobal::IsQuestEventEnemy())
				{
					btl::BattleGlobal::ResetBgm();
				}

				GfObjHandle LeaderObjHandle = btl::Utility::GetLeader();

				if (btl::BladeChangeManager::IsRegister(LeaderObjHandle)
					or btl::BladeArtsManager::IsRegister(LeaderObjHandle)
					or btl::SpAttackManager::IsRegister(LeaderObjHandle)
					or (not btl::BattleGlobal::IsAlwaysAwakening() and (btl::CharacterManager::IsExistPneuma() or btl::BladeChangeManager::IsProcPneumaEnd())))
				{
					bStopBattle = false;
				}
			}

			if (bStopBattle)
			{
				GfGameManager::EnterBattle(false);

				btl::BattleGlobal::BattleEndInitialize(false);
				btl::CharacterManager::BattleEndInitialize();
			}
		}
		else
		{
			GfGameManager::EnterBattle(false);

			btl::CharacterManager::BattleEndInitialize();
		}
	}
	else if (btl::BattleGlobal::IsEnableBattle())
	{
		bool bEnterBattleDamage = false;
		bool bStartBattle = false;

		if (btl::CharacterManager::IsExistBattleEnemy(&bEnterBattleDamage, GfObjHandle(), true))
		{
			bStartBattle = true;
		}
		else if (btl::BattleChallengeManager::IsProc() and btl::BattleChallengeManager::IsResult())
		{
			bStartBattle = true;
		}

		if (bStartBattle)
		{
			GfGameManager::EnterBattle(true);

			btl::BattleGlobal::BattleStartInitialize();
			btl::TalkManager::BattleStart();

			bool bDisadvantage = false;

			if ((not btl::BattleChallengeManager::IsProc() or btl::BattleChallengeManager::IsEnableOperate())
				and not btl::BattleGlobal::IsBossEnemy())
			{
				btl::Character* LeaderCharacter = btl::CharacterManager::GetCharacter(btl::Utility::GetLeader());

				if (LeaderCharacter and not bEnterBattleDamage and not LeaderCharacter->IsBattle())
				{
					int32 PlayerLevel = LeaderCharacter->GetLevel();
					int32 EnemyLevel = btl::CharacterManager::GetBattleEnemyMaxLevel();

					LeaderCharacter->NotifyTalkTrigger(btl::TalkTriggerType_BattleDisadvantage, EnemyLevel - PlayerLevel);

					bDisadvantage = true;
				}
			}

			btl::BattleGlobal::SetBattleDisadvantage(bDisadvantage);

			bJustStart = true;
		}
	}

	btl::BattleGlobal::SetBattleJustStart(bJustStart);
}

void btl::BattleManager::CheckInBattle()
{
	GfObjHandle LeaderObjHandle = btl::Utility::GetLeader();

	if (not LeaderObjHandle)
	{
		return;
	}

	bool bCheckOtherDriver = false;

	if (btl::BattleGlobal::IsEnableBattle() and not btl::BattleGlobal::IsGameOver())
	{
		if (btl::Character* LeaderCharacter = btl::CharacterManager::GetCharacter(LeaderObjHandle))
		{
			if (LeaderCharacter->IsBattle()
				and not LeaderCharacter->IsFieldReaction()
				and (not LeaderCharacter->IsDead() or LeaderCharacter->IsEnableRescueTarget()))
			{
				bCheckOtherDriver = true;
			}
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

		if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle))
		{
			if (DriverObjHandle != LeaderObjHandle)
			{
				if (bCheckOtherDriver or DriverCharacter->IsBuff(btl::BuffType_Taunt))
				{
					CheckInBattleCharacter(DriverObjHandle, false);
				}
			}

			if (DriverCharacter->IsBattle())
			{
				if (DriverCharacter->IsDead()
					or (not DriverCharacter->IsFieldReaction()
						and not DriverCharacter->IsReturnField()
						and not DriverCharacter->IsAction(btl::ActionType_PutAwayWeapon)))
				{
					for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++j)
					{
						GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i, j);

						if (BladeObjHandle != LeaderObjHandle)
						{
							CheckInBattleCharacter(BladeObjHandle, false);
						}
					}
				}
			}
		}
	}
}

void btl::BattleManager::CheckInBattleCharacter(GfObjHandle InObjHandle, bool bInIgnoreLanding)
{
	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (not Character)
	{
		return;
	}

	if (Character->IsBattle())
	{
		return;
	}

	GfObj* Obj = Character->GetObj();

	if (not Obj)
	{
		return;
	}

	if (not bInIgnoreLanding)
	{
		GfObjPropertyPc* ObjPropertyPc = GfObjUtil::GetPropertyPc(InObjHandle);

		if (not ObjPropertyPc)
		{
			return;
		}

		if (ObjPropertyPc->State != GfPropertyPcState_Land)
		{
			return;
		}

		if (not ObjPropertyPc->bLanding)
		{
			return;
		}

		if (Character->IsOnSlide())
		{
			return;
		}
	}

	if (btl::BladeChangeManager::IsRegister(InObjHandle))
	{
		return;
	}

	if (btl::ChainAttackManager::IsProc(false))
	{
		return;
	}

	GfMsgPcBattleStart BattleStartMsg;

	BattleStartMsg.Condition = GfPcBattleStartCondition_DrawWeapon;

	Obj->ReceiveMessage(BattleStartMsg);
}

void btl::BattleManager::CheckTargetMode()
{
	bool bEnableBattleTarget = false;

	if (GfGameManager::IsEnableFieldBattleTarget())
	{
		if (btl::BattleGlobal::IsBattle())
		{
			bEnableBattleTarget = true;
		}
		else if (btl::Character* LeaderCharacter = btl::CharacterManager::GetCharacter(btl::Utility::GetLeader()))
		{
			bEnableBattleTarget = LeaderCharacter->IsBattle();
		}
	}

	GfGameTarget::SetTargetModeBattle(bEnableBattleTarget);
}

void btl::BattleManager::NotifyQuestTask(uint32 InTaskId)
{
	if (not This or not btl::BattleGlobal::IsBattle())
	{
		return;
	}

	uint32 ReduceEnemyHpPct = FLD_QuestBattle_ReduceEnemyHP(InTaskId);

	if (ReduceEnemyHpPct != 0)
	{
		uint32 EnemyId = FLD_QuestBattle_EnemyID(InTaskId);
		uint32 EnemyGroupId = FLD_QuestBattle_EnemyGroupID(InTaskId);

		btl::CharacterManager::ForEachCharacter(
			GfObjHandle(),
			btl::CharacterListMode_Enemy,
			btl::CharacterListSkipFlag_None,
			[&](btl::Character* IterCharacter)
		{
			if (EnemyId)
			{
				if (IterCharacter->GetObjId() == EnemyId)
				{
					IterCharacter->SetLimitHp(ReduceEnemyHpPct);

					return true;
				}
			}
			else
			{
				for (uint32 i = 0; i < FLD_EnemyGroup_EnemyID_COUNT; ++i)
				{
					if (IterCharacter->GetObjId() == FLD_EnemyGroup_EnemyID(EnemyGroupId, i))
					{
						IterCharacter->SetLimitHp(ReduceEnemyHpPct);

						return true;
					}
				}
			}

			return false;
		});
	}

	uint32 ReducePcHpPct = FLD_QuestBattle_ReducePCHP(InTaskId);

	if (ReducePcHpPct != 0)
	{
		btl::CharacterManager::ForEachCharacter(
			GfObjHandle(),
			btl::CharacterListMode_Player,
			btl::CharacterListSkipFlag_None,
			[&](btl::Character* IterCharacter)
		{
			IterCharacter->SetLimitHp(IterCharacter->IsControlCharacter() ? ReducePcHpPct : 0);

			return false;
		});
	}
}

btl::BattleManager::BattleManager()
{
	GfEventManager::AddListener(this);

	btl::BalanceAccess::Build();
	btl::BattleGlobal::Build();
	btl::CharacterManager::Build();
	btl::DataManager::Build();
	btl::BattleChallengeManager::Build();
	btl::BladeArtsManager::Build();
	btl::BladeChangeManager::Build();
	btl::SpAttackManager::Build();
	btl::ChainAttackManager::Build();
	btl::HateRingManager::Build();
	btl::EffectManager::Build();
	btl::TalkManager::Build();
	btl::UIManager::Build();
	btl::AIManager::Build();
}

btl::BattleManager::~BattleManager()
{
	btl::AIManager::Destroy();
	btl::UIManager::Destroy();
	btl::TalkManager::Destroy();
	btl::EffectManager::Destroy();
	btl::HateRingManager::Destroy();
	btl::ChainAttackManager::Destroy();
	btl::SpAttackManager::Destroy();
	btl::BladeChangeManager::Destroy();
	btl::BladeArtsManager::Destroy();
	btl::BattleChallengeManager::Destroy();
	btl::DataManager::Destroy();
	btl::CharacterManager::Destroy();
	btl::BattleGlobal::Destroy();
	btl::BalanceAccess::Destroy();

	GfEventManager::RemoveListener(this);
}

void btl::BattleManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	btl::DataManager::NotifyMapChange();
	btl::BattleGlobal::NotifyMapChange();
	btl::BladeArtsManager::NotifyMapChange();
	btl::SpAttackManager::NotifyMapChange();
	btl::EffectManager::NotifyMapChange();
	btl::TalkManager::NotifyMapChange();
	btl::UIManager::NotifyMapChange();

	bMapJumpClear = InType == GfEventType_MapJumpEnd;
}
