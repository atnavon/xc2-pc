#include "ChainAttackManager.h"

#include "ArtsPaletteData.h"
#include "ArtsSlotData.h"
#include "BalanceAccess.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "BladeChangeManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "DataManager.h"
#include "EffectManager.h"
#include "SpAttackManager.h"
#include "TalkManager.h"
#include "UIManager.h"
#include "Utility.h"

#include "fw/EffectManager.h"
#include "fw/ReferenceFrame.h"

#include "gf/GfAppendHandles.h"
#include "gf/GfBdat_BTL_BallBreak.h"
#include "gf/GfBdat_BTL_ChainAttackFull.h"
#include "gf/GfBdat_BTL_ChainAttackStart.h"
#include "gf/GfChainAttack.h"
#include "gf/GfChainAttackCameraManager.h"
#include "gf/GfComAsm.h"
#include "gf/GfComEffectCaster.h"
#include "gf/GfComTransform.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfFieldObjDropItem.h"
#include "gf/GfGameInsideBattleLock.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfGimmickCamera.h"
#include "gf/GfMenuObjChainAttack.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSmallComFade.h"

enum State : uint8
{
	State_None,
	State_Start,
	State_StartSetup,
	State_StartDirector,
	State_RoundStart,
	State_CharacterChange,
	State_StatusDisplay,
	State_StatusWait,
	State_ActionSelect,
	State_ActionSelectWait,
	State_BladeChangeStart,
	State_BladeChangeWait,
	State_ArtsStart,
	State_BladeArtsWait,
	State_ButtonChallengeStartWait,
	State_ButtonChallengeWait,
	State_ArtsWait,
	State_HitEffectWait,
	State_ElementalBurstWait,
	State_ArtsEnd,
	State_NextReadyWait,
	State_Next,
	State_FullBurstStart,
	State_FullBurstWait,
	State_FullBurstEnd,
	State_Result_START,
	State_ResultSetup,
	State_Result,
	State_ResultWait,
	State_ResultExit,
};

enum StartDirectorState : uint8
{
	StartDirectorState_StartFadeOut,
	StartDirectorState_StartFadeOutWait,
	StartDirectorState_SetupAction,
	StartDirectorState_SetupPosition,
	StartDirectorState_SetupChainAttack,
	StartDirectorState_SetupCamera,
	StartDirectorState_EndFadeOut,
	StartDirectorState_EndFadeOutWait,
	StartDirectorState_End,
};

void btl::ChainAttackManager::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	This->Flags.Clear(btl::ChainAttackFlag_Narrator);
}

void btl::ChainAttackManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->State == State_None)
	{
		return;
	}

	if (This->State < State_StartDirector)
	{
		This->TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

		btl::Character* ControlCharacter = btl::CharacterManager::GetControlCharacter();

		if (This->TimeoutElapsed >= 200.0f
			or not ControlCharacter
			or not ControlCharacter->IsBattle()
			or btl::BattleGlobal::IsGameOver())
		{
			This->State = State_ResultSetup;
			This->Flags.Clear(btl::ChainAttackFlag_Result);
			This->TimeoutElapsed = 0.0f;
		}
	}

	UpdateDropPos();

	switch (This->State)
	{
		case State_Start:
		{
			This->RoundCount = 0;
			This->ActiveIndex = 0;
			This->ResistantAttributeOrder.Clear();
			This->Flags.Clear(btl::ChainAttackFlag_Result);

			bool bRevive = false;

			btl::CharacterManager::ForEachCharacter(
				GfObjHandle(),
				btl::CharacterListMode_Player,
				btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead,
				[&](btl::Character* IterCharacter)
			{
				bRevive = IterCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ChainAttackRevive) > 0.0f;

				return bRevive;
			});

			if (bRevive)
			{
				btl::CharacterManager::ForEachCharacter(
					GfObjHandle(),
					btl::CharacterListMode_Player,
					btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Backward,
					[&](btl::Character* IterCharacter)
				{
					if (IterCharacter->IsDead())
					{
						IterCharacter->ReviveHeal(nullptr);
					}

					return false;
				});
			}

			This->State = State_StartSetup;

			break;
		}
		case State_StartSetup:
		{
			for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
			{
				GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

				if (not DriverObjHandle)
				{
					continue;
				}

				if (btl::Utility::IsDummyDriver(DriverObjHandle))
				{
					continue;
				}

				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				if (not DriverCharacter
					or not DriverCharacter->IsBattle()
					or DriverCharacter->IsDead()
					or DriverCharacter->IsOnSlide())
				{
					continue;
				}

				switch (DriverCharacter->GetObjId())
				{
					case GfDriverId_Shin:
					case GfDriverId_Metsu:
					case GfDriverId_Shin_Pc:
					case GfDriverId_Shin_Challenge:
					{
						continue;
					}
				}

				btl::Character* BladeCharacter = nullptr;

				if (not DriverCharacter->GetParameter()->IsDummyBuddy())
				{
					BladeCharacter = DriverCharacter->GetBuddyCharacter();

					if (not BladeCharacter
						or not BladeCharacter->IsBattle()
						or BladeCharacter->IsOnSlide())
					{
						continue;
					}
				}

				btl::ChainAttackInitialGroupState& InitialGroupState = This->InitialGroupStates[i];

				InitialGroupState.DriverPosition = DriverCharacter->GetPosition();
				InitialGroupState.DriverDirection = DriverCharacter->GetTurnDirection();
				InitialGroupState.bInsideBattleLock = DriverCharacter->IsInsideBattleLock();

				if (BladeCharacter)
				{
					InitialGroupState.BladePosition = BladeCharacter->GetPosition();
					InitialGroupState.BladeDirection = BladeCharacter->GetTurnDirection();
				}

				This->GroupIndices[This->GroupCount] = i;
				This->GroupCount++;
			}

			if (This->GroupCount == 0)
			{
				This->State = State_ResultSetup;

				break;
			}

			if (IsExit())
			{
				This->State = State_ResultSetup;

				break;
			}

			This->Flags.Set(btl::ChainAttackFlag_Setup);
			This->StartDirectorState = StartDirectorState_StartFadeOut;
			This->StartDirectorCamera = nullptr;

			for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
			{
				This->StartDirectorMindEyeEffectHandles[i] = fw::EffectHandle();
			}

			This->StartDirectorEffectHandle = fw::EffectHandle();
			This->StartDirectorElapsedFrame = 0.0f;
			This->StartDirectorCallContext = nullptr;

			GfGameManager::SetEnableCollisionVelocity(false);

			This->TimeoutElapsed = 0.0f;
			This->State = State_StartDirector;

			[[fallthrough]];
		}
		case State_StartDirector:
		{
			if (not StartDirectorProc(InUpdateInfo))
			{
				break;
			}

			if (IsExit())
			{
				This->State = State_ResultSetup;

				break;
			}

			if (btl::ButtonChallenge::IsProc())
			{
				This->State = State_ResultSetup;

				break;
			}

			if (not btl::UIManager::IsPlayerBattle())
			{
				This->State = State_ResultSetup;

				break;
			}

			btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle);
			GfAttributeBitmap ResistantAttributeBitmap = TargetCharacter->GetParameter()->GetResistantAttributeBitmap();

			for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
			{
				GfAttribute Attribute = (GfAttribute)i;

				if (ResistantAttributeBitmap.Test(Attribute))
				{
					This->ResistantAttributeOrder.Add(Attribute);
				}
			}

			uint32 ResistantAttributeCount = This->ResistantAttributeOrder.GetSize();

			if (ResistantAttributeCount > 1)
			{
				uint32 ShuffleCount = mm::Math::Max(ResistantAttributeCount - 1, 5);

				for (uint32 i = 0; i < ShuffleCount; ++i)
				{
					uint32 Index1 = mm::ThreadRand::IntExc(ResistantAttributeCount);
					uint32 Index2 = mm::ThreadRand::IntExc(ResistantAttributeCount);

					mm::Swap(This->ResistantAttributeOrder[Index1], This->ResistantAttributeOrder[Index2]);
				}
			}

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				RecoveryKizuna(i);
			}

			for (uint32 i = 0; i < mm::CountOf(This->Groups); ++i)
			{
				This->Groups[i] = btl::ChainAttackGroup();
			}

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				btl::ChainAttackGroup& Group = This->Groups[i];
				GfObjHandle DriverObjHandle = GetDriverObjHandle(i);
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				if (DriverCharacter->GetParameter()->IsDummyBuddy())
				{
					Group.bDummyBlade = true;
					Group.ActiveBladeIndex = 0;

					for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
					{
						Group.Blades[j].Slot = j;
						Group.Blades[j].Recast = 1.0f;
					}
				}
				else
				{
					GfDataObjAcc DriverDataAcc(DriverObjHandle);
					uint32 ActiveBladeSlot = DriverDataAcc.GetActiveBladeSlot();

					for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
					{
						uint32 BladeSlot = j;

						if (DriverCharacter->GetObjId() == GfDriverId_Rex)
						{
							if (j == btl::BattleGlobal::GetHomuraSlot())
							{
								if (mm::OneOf(ActiveBladeSlot, btl::BattleGlobal::GetHomuraSlot(), GF_DRIVER_BLADE_SLOT_HIKARI, GF_DRIVER_BLADE_SLOT_PNEUMA))
								{
									BladeSlot = ActiveBladeSlot;
								}
								else if (btl::BattleGlobal::IsPneuma())
								{
									BladeSlot = GF_DRIVER_BLADE_SLOT_PNEUMA;
								}
								else if (btl::BattleGlobal::IsHikari())
								{
									BladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
								}
							}
						}

						if (GfObjHandle BladeObjHandle = GetBladeObjHandle(BladeSlot, i))
						{
							Group.Blades[j].Id = GfObjAcc(BladeObjHandle).GetId();
							Group.Blades[j].Slot = DriverDataAcc.GetCurrentBladeSlot(BladeSlot);
							Group.Blades[j].Recast = 1.0f;

							if (ActiveBladeSlot == BladeSlot)
							{
								Group.ActiveBladeIndex = j;
							}
						}
					}
				}
			}

			This->State = State_RoundStart;

			[[fallthrough]];
		}
		case State_RoundStart:
		{
			This->RoundCount++;

			if (This->RoundCount >= 10)
			{
				This->State = State_ResultSetup;

				break;
			}

			if (This->RoundCount > 1)
			{
				if (This->RoundElementalBurstCount == 0)
				{
					This->State = State_ResultSetup;

					break;
				}

				ModifyPosition();
			}
			else
			{
				int32 DamageRateBonus = btl::BalanceAccess::GetChainAttackStartDamageBonusRate();
				float AttackPowerBonus = 0.0f;

				for (uint32 i = 0; i < This->GroupCount; ++i)
				{
					GfObjHandle DriverObjHandle = GetDriverObjHandle(i);

					if (btl::Character* Character = btl::CharacterManager::GetCharacter(DriverObjHandle))
					{
						AttackPowerBonus += Character->SatisfyEnhanceCondition(btl::EnhanceType_ChainAttackStartPowerUp);
					}
				}

				if (AttackPowerBonus != 0.0f)
				{
					DamageRateBonus += mm::Math::Trunc(mm::Math::FNext(AttackPowerBonus) * 100.0f);
				}

				uint32 CancelComboCount = btl::BattleGlobal::GetCancelComboCount();

				if (CancelComboCount != 0)
				{
					if (btl::BattleGlobal::IsDifficultyEasyOrNormal())
					{
						DamageRateBonus += CancelComboCount;
					}
					else
					{
						DamageRateBonus += mm::Math::Trunc((float)CancelComboCount / mm::Math::Sqrt(btl::BattleGlobal::GetDifficultyEnemyPower()));
					}

					btl::BattleGlobal::ResetCancelComboCount();
				}

				This->DamageRate = btl::CHAIN_ATTACK_BASE_DAMAGE_RATE;

				AddDamageRate(DamageRateBonus);
			}

			This->ActiveIndex = 0;
			This->RoundElementalBurstCount = 0;
			This->State = State_CharacterChange;

			[[fallthrough]];
		}
		case State_CharacterChange:
		{
			GfChainAttackCameraManager::Setup(GetDriverObjHandle(), This->TargetObjHandle);

			btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackSelect, true);

			This->GlowEffectHandle = fw::EffectManager::Get().Create("cmn_000_051");
			This->Flags.Clear(btl::ChainAttackFlag_CameraChange);
			This->Flags.Clear(btl::ChainAttackFlag_BladeChange);

			GfMenuObjChainAttack::ChangeCharacter();

			This->State = State_StatusDisplay;

			[[fallthrough]];
		}
		case State_StatusDisplay:
		{
			if (This->ActiveIndex == 0 and This->RoundCount <= 1)
			{
				if (not GfGameManager::IsFadeClear())
				{
					break;
				}

				This->StatusCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

				GfMenuObjChainAttack::OpenStatus(This->StatusCallContext);

				This->Flags.Set(btl::ChainAttackFlag_Status);
			}

			This->ElapsedTime = 0.0f;
			This->State = State_StatusWait;

			[[fallthrough]];
		}
		case State_StatusWait:
		{
			if (This->ActiveIndex == 0)
			{
				GfObjHandle DriverObjHandle = GetDriverObjHandle();
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				if (This->RoundCount > 1)
				{
					uint32 ChallengeId1 = btl::BalanceAccess::GetChainAttackNextRoundButtonChallengeId(0) + This->RoundCount - 2;
					uint32 ChallengeId2 = btl::BalanceAccess::GetChainAttackNextRoundButtonChallengeId(1);
					btl::ButtonChallengeParams ButtonChallengeParams;

					ButtonChallengeParams.Type = btl::ButtonChallengeType_ChainAttack;
					ButtonChallengeParams.Mode = btl::ButtonChallengeMode_Single;
					ButtonChallengeParams.Id = mm::Math::Min(ChallengeId1, ChallengeId2);
					ButtonChallengeParams.CharacterHandle = btl::CharacterManager::GetControlCharacterHandle();

					This->NextRoundButtonChallengeHandle = btl::ButtonChallenge::Start(ButtonChallengeParams);

					DriverCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ChainAttackNextRound);
				}
				else
				{
					if (This->StatusCallContext)
					{
						if (This->StatusCallContext->IsTerm())
						{
							mm::SafeRelease(This->StatusCallContext);
						}
						else
						{
							This->ElapsedTime += InUpdateInfo.ElapsedRealTime;

							if (This->ElapsedTime < 5.0f)
							{
								break;
							}
						}
					}

					DriverCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ChainAttackFirstRound);
				}
			}

			This->ElapsedTime = 0.0f;
			This->State = State_ActionSelect;

			[[fallthrough]];
		}
		case State_ActionSelect:
		{
			if (This->ActiveIndex == 0 and This->RoundCount > 1 and btl::ButtonChallenge::IsProc())
			{
				This->ElapsedTime += InUpdateInfo.ElapsedRealTime;

				if (This->ElapsedTime < 1.5f)
				{
					break;
				}

				if (This->NextRoundButtonChallengeHandle)
				{
					btl::ButtonChallenge::AutoSuccessTimingCallback(This->NextRoundButtonChallengeHandle);
				}

				if (This->ElapsedTime < 5.0f)
				{
					break;
				}
			}

			This->NextRoundButtonChallengeHandle = btl::ButtonChallengeHandle();

			if (IsExit())
			{
				btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackSelect, false);

				This->State = State_ResultSetup;

				break;
			}

			if (This->Flags.Test(btl::ChainAttackFlag_Extend) and This->ActiveIndex == 0 and This->RoundCount > 1)
			{
				GfMenuObjChainAttack::CloseRoundExtend();

				This->Flags.Clear(btl::ChainAttackFlag_Extend);
			}

			This->TimeoutElapsed = 0.0f;
			This->TimeoutRemaining = 0.0f;

			if (not IsBladeReady())
			{
				This->TimeoutRemaining = 22.0f;
			}

			This->State = State_ActionSelectWait;

			[[fallthrough]];
		}
		case State_ActionSelectWait:
		{
			if (This->TimeoutRemaining > 0.0f)
			{
				This->TimeoutRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

				if (This->TimeoutRemaining <= 0.0f)
				{
					btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackSelect, false);

					This->State = State_ResultSetup;

					break;
				}
			}

			if (IsExit())
			{
				btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackSelect, false);

				This->State = State_ResultSetup;

				break;
			}

			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);
			uint32 BladeIndex = DriverCharacter->GetChainAttackSlotSelect();

			if (BladeIndex == NO_INDEX)
			{
				break;
			}

			btl::ChainAttackGroup& Group = GetGroup();

			if (Group.Blades[BladeIndex].Recast < 1.0f)
			{
				if (not btl::BattleGlobal::IsPlayerAutoOperate())
				{
					GfMenuObjUtil::PlaySe(GfMenuSeId_ArtsExecFail);
				}

				break;
			}

			GfMenuObjUtil::PlaySe(GfMenuSeId_ArtsExec);

			btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackSelect, false);

			if (This->GlowEffectHandle)
			{
				fw::EffectManager::Get().Dead(This->GlowEffectHandle);

				This->GlowEffectHandle = fw::EffectHandle();
			}

			if (Group.Blades[BladeIndex].Slot != GF_DRIVER_BLADE_SLOT_PNEUMA)
			{
				Group.Blades[BladeIndex].Recast = 0.0f;
			}

			uint32 PrevBladeIndex = Group.ActiveBladeIndex;

			Group.ActiveBladeIndex = BladeIndex;

			if (not Group.bDummyBlade and PrevBladeIndex != BladeIndex)
			{
				This->State = State_BladeChangeStart;
			}
			else
			{
				This->State = State_ArtsStart;
			}

			This->Flags.Set(btl::ChainAttackFlag_Result);
			This->TimeoutElapsed = 0.0f;

			break;
		}
		case State_BladeChangeStart:
		{
			btl::ChainAttackGroup& Group = GetGroup();
			uint32 BladeSlot = Group.Blades[Group.ActiveBladeIndex].Slot;
			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);
			btl::BladeChangeType BladeChangeType = btl::BladeChangeType_Normal;

			if (DriverCharacter->GetObjId() == GfDriverId_Tora)
			{
				BladeChangeType = btl::BladeChangeType_Tora;
			}

			if (not btl::BladeChangeManager::StartBladeChange(DriverObjHandle, DriverCharacter->GetBuddyObjHandle(), BladeSlot, BladeChangeType, false))
			{
				This->TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

				if (This->TimeoutElapsed >= 10.0f)
				{
					This->State = State_ResultSetup;
				}

				break;
			}

			DriverCharacter->SetAction(btl::ActionType_BladeChange);

			if (DriverCharacter->GetParameter()->IsMindEye())
			{
				DriverCharacter->GetParameter()->EndMindEye(false);
			}

			This->Flags.Set(btl::ChainAttackFlag_BladeChange);
			This->TimeoutElapsed = 0.0f;
			This->State = State_BladeChangeWait;

			break;
		}
		case State_BladeChangeWait:
		{
			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			GfObjHandle BladeObjHandle = GetBladeObjHandle();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

			if (IsExit())
			{
				if (DriverCharacter->IsBattle())
				{
					DriverCharacter->SetAction(btl::ActionType_Idle);
				}

				This->State = State_ResultSetup;

				break;
			}

			if (btl::BladeChangeManager::IsRegister(DriverObjHandle) and not DriverCharacter->IsCancelComboEnable())
			{
				break;
			}

			GfChainAttackCameraManager::Change(BladeObjHandle);

			This->Flags.Set(btl::ChainAttackFlag_CameraChange);
			This->State = State_ArtsStart;

			[[fallthrough]];
		}
		case State_ArtsStart:
		{
			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);
			btl::ChainAttackGroup& Group = GetGroup();

			DriverCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ChainAttackSelectPartyCriticalRateUp);

			if (Group.bDummyBlade)
			{
				DriverCharacter->StartArts(Group.ActiveBladeIndex, false, true);

				This->State = State_ArtsWait;

				break;
			}

			if (not DriverCharacter->StartBladeArts(Group.ArtsLevel - 1, true, This->Flags.Test(btl::ChainAttackFlag_BladeChange)))
			{
				This->TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

				if (This->TimeoutElapsed >= 10.0f)
				{
					This->State = State_ResultSetup;
				}

				break;
			}

			This->ElapsedTime = 0.0f;
			This->TimeoutElapsed = 0.0f;
			This->State = State_BladeArtsWait;

			break;
		}
		case State_BladeArtsWait:
		{
			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			GfObjHandle BladeObjHandle = GetBladeObjHandle();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);
			btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle);
			bool bReady = false;

			if (btl::BladeArtsManager::IsRegister(DriverObjHandle))
			{
				if (DriverCharacter->IsWeaponMount())
				{
					bReady = true;
				}
				else if (BladeCharacter->IsAction(btl::ActionType_BladeArts) or BladeCharacter->IsAction(btl::ActionType_SpAttack))
				{
					bReady = true;
				}
			}

			if (not bReady)
			{
				This->ElapsedTime += InUpdateInfo.ElapsedRealTime;

				if (This->ElapsedTime >= 5.0f)
				{
					This->ElapsedTime = 0.0f;
					This->State = State_ResultSetup;
				}

				break;
			}

			GfChainAttackCameraManager::Change(BladeObjHandle);

			This->Flags.Set(btl::ChainAttackFlag_CameraChange);
			This->ElapsedTime = 0.0f;
			This->State = State_ButtonChallengeStartWait;

			break;
		}
		case State_ButtonChallengeStartWait:
		{
			if (not btl::ButtonChallenge::IsProc())
			{
				This->ElapsedTime += InUpdateInfo.ElapsedRealTime;

				if (This->ElapsedTime < 1.5f)
				{
					break;
				}
			}

			This->ElapsedTime = 0.0f;
			This->State = State_ButtonChallengeWait;

			[[fallthrough]];
		}
		case State_ButtonChallengeWait:
		{
			GfObjHandle BladeObjHandle = GetBladeObjHandle();

			if (btl::ButtonChallenge::IsProc())
			{
				if (btl::BladeArtsManager::IsRegister(BladeObjHandle))
				{
					break;
				}

				if (btl::SpAttackManager::IsRegister(BladeObjHandle))
				{
					break;
				}
			}

			if (btl::BattleGlobal::IsButtonChallengeAutoSuccess())
			{
				This->ElapsedTime += InUpdateInfo.ElapsedGameTime;

				if (This->ElapsedTime < 1.25f)
				{
					break;
				}
			}

			This->ElapsedTime = 0.0f;
			This->State = State_ArtsWait;

			[[fallthrough]];
		}
		case State_ArtsWait:
		{
			btl::ChainAttackGroup& Group = GetGroup();

			This->Flags.Set(btl::ChainAttackFlag_Attack);

			if (Group.bDummyBlade)
			{
				GfObjHandle DriverObjHandle = GetDriverObjHandle();
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				if (DriverCharacter->IsAction(btl::ActionType_Arts) and not DriverCharacter->IsCancelComboEnable())
				{
					break;
				}
			}
			else
			{
				GfObjHandle BladeObjHandle = GetBladeObjHandle();
				btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle);

				if (BladeCharacter->IsAction(btl::ActionType_BladeArts) and not BladeCharacter->IsCancelComboEnable())
				{
					break;
				}
			}

			This->ElapsedTime = 0.0f;
			This->State = State_HitEffectWait;

			[[fallthrough]];
		}
		case State_HitEffectWait:
		{
			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			GfObjHandle BladeObjHandle = GetBladeObjHandle();

			if (btl::EffectManager::IsExistCharacterHitEffect(DriverObjHandle) or btl::EffectManager::IsExistCharacterHitEffect(BladeObjHandle))
			{
				This->ElapsedTime += InUpdateInfo.ElapsedRealTime;

				if (This->ElapsedTime < 10.0f)
				{
					break;
				}
			}

			This->ElapsedTime = 0.0f;
			This->State = State_ElementalBurstWait;

			[[fallthrough]];
		}
		case State_ElementalBurstWait:
		{
			if (btl::BattleGlobal::IsSlow(This->ElementalBurstSlowHandle))
			{
				break;
			}

			This->RemainingTime = ml::FrameToTime(10.0f);
			This->ElementalBurstSlowHandle = btl::SlowHandle();
			This->State = State_ArtsEnd;

			[[fallthrough]];
		}
		case State_ArtsEnd:
		{
			This->RemainingTime -= InUpdateInfo.ElapsedRealTime;

			if (This->RemainingTime > 0.0f)
			{
				break;
			}

			if (IsExit())
			{
				This->State = State_ResultSetup;

				break;
			}

			if (This->Flags.Test(btl::ChainAttackFlag_FullBurst))
			{
				This->State = State_FullBurstStart;

				break;
			}

			This->State = State_NextReadyWait;

			[[fallthrough]];
		}
		case State_NextReadyWait:
		{
			This->TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

			if (This->TimeoutElapsed >= (This->GroupCount > 1 ? 180.0f : 240.0f))
			{
				This->TimeoutElapsed = 0.0f;
				This->State = State_ResultSetup;

				break;
			}

			uint32 NextActiveIndex = (This->ActiveIndex + 1) % This->GroupCount;

			if (IsExit(NextActiveIndex))
			{
				This->State = State_ResultSetup;

				break;
			}

			GfObjHandle NextDriverObjHandle = GetDriverObjHandle(NextActiveIndex);
			btl::Character* NextDriverCharacter = btl::CharacterManager::GetCharacter(NextDriverObjHandle);

			if (not NextDriverCharacter->IsAction(btl::ActionType_Idle)
				or NextDriverCharacter->IsTurn()
				or NextDriverCharacter->IsBanOperate())
			{
				break;
			}

			This->TimeoutElapsed = 0.0f;
			This->State = State_Next;

			[[fallthrough]];
		}
		case State_Next:
		{
			if (This->ActiveIndex == This->GroupCount - 1)
			{
				This->State = State_RoundStart;

				break;
			}

			GfObjHandle PrevDriverObjHandle = GetDriverObjHandle();

			This->ActiveIndex++;

			GfObjHandle DriverObjHandle = GetDriverObjHandle();

			if (IsBladeReady())
			{
				btl::Character* PrevDriverCharacter = btl::CharacterManager::GetCharacter(PrevDriverObjHandle);
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				PrevDriverCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ChainAttackNextGroup, DriverCharacter->GetObjId());
			}

			ModifyPositionGroup(This->ActiveIndex);

			This->State = State_CharacterChange;

			break;
		}
		case State_FullBurstStart:
		{
			bool bReady = true;

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GetDriverObjHandle(i));

				if (DriverCharacter->IsBattle() and not DriverCharacter->IsAction(btl::ActionType_Idle))
				{
					bReady = false;

					break;
				}
			}

			if (not bReady)
			{
				break;
			}

			btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle);
			uint32 ElementCount = TargetCharacter->GetElementalCombo().ResistantAttributeBreakDamage(GfAttribute_COUNT, nullptr, false, true);
			uint32 DamageBonus = btl::BalanceAccess::GetChainAttackFullBurstDamageBonusRate();

			This->BurstAttributeBitmap.Set();

			if (ElementCount != 0)
			{
				DamageBonus += BTL_BallBreak_FBBonus(ElementCount);
			}

			AddDamageRate(DamageBonus);

			uint32 GroupIndex = This->ActiveIndex;

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GetDriverObjHandle(GroupIndex));

				if (DriverCharacter->IsBattle())
				{
					DriverCharacter->StartFullBurst(i);
				}

				GroupIndex = GroupIndex + 1;

				if (GroupIndex >= This->GroupCount)
				{
					GroupIndex = 0;
				}
			}

			PlayNarratorVoice(true, 4, 0);
			ModifyPosition();

			btl::BattleGlobal::DeleteUniteComboDirector();

			if (This->FullBurstCamera)
			{
				This->FullBurstCamera->Pop(0);

				mm::SafeRelease(This->FullBurstCamera);
			}

			GfObjHandle DriverObjHandle = GetDriverObjHandle();
			btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);
			const char* CameraName = BTL_ChainAttackFull_Wpn(DriverCharacter->GetObjId(), DriverCharacter->GetWeaponType(true) - 1);

			if (not mm::String::IsNullOrEmpty(CameraName))
			{
				if (GfGimmickCamera* Camera = GfGimmickCamera::Create(CameraName, DriverObjHandle))
				{
					Camera->Push(0);
					Camera->SetCollision(true);
					Camera->Play();

					This->FullBurstCamera <<= Camera;
				}
			}

			btl::BattleGlobal::DeleteSlow(This->FullBurstSlowHandle);

			This->FullBurstSlowHandle = btl::BattleGlobal::RegisterSlow(1.0f / 18.0f, 3.0f, 0.0f);
			This->FullBurstCallContext <<= mm::New<GfMenuCallContext>(MM_TAG_ALLOC(GfMem_Program));

			GfMenuObjChainAttack::OpenFullBurst(This->FullBurstCallContext);

			This->State = State_FullBurstWait;

			break;
		}
		case State_FullBurstWait:
		{
			if (btl::BattleGlobal::GetSlowData(This->FullBurstSlowHandle))
			{
				break;
			}

			This->FullBurstSlowHandle = btl::SlowHandle();

			if (This->FullBurstCamera)
			{
				This->FullBurstCamera->Pop(0);

				mm::SafeRelease(This->FullBurstCamera);
			}

			mm::SafeRelease(This->FullBurstCallContext);

			This->State = State_FullBurstEnd;

			break;
		}
		case State_FullBurstEnd:
		{
			bool bEnd = true;

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GetDriverObjHandle(i));

				if (DriverCharacter->IsBattle() and DriverCharacter->IsFullBurst())
				{
					bEnd = false;

					break;
				}
			}

			if (bEnd)
			{
				This->PartyGauge = 0;
				This->Flags.Clear(btl::ChainAttackFlag_FullBurst);
				This->State = State_ResultSetup;
			}

			break;
		}
		case State_ResultSetup:
		{
			if (This->GlowEffectHandle)
			{
				fw::EffectManager::Get().Dead(This->GlowEffectHandle);

				This->GlowEffectHandle = fw::EffectHandle();
			}

			if (This->Flags.Test(btl::ChainAttackFlag_Extend))
			{
				GfMenuObjChainAttack::CloseRoundExtend();

				This->Flags.Clear(btl::ChainAttackFlag_Extend);
			}

			This->TimeoutElapsed = 0.0f;
			This->State = State_Result;

			break;
		}
		case State_Result:
		{
			This->TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

			if (This->TimeoutElapsed < 10.0f)
			{
				break;
			}

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				btl::DataManager::GetGroup(This->GroupIndices[i]).FinishCoolTime();
			}

			if (This->Flags.Test(btl::ChainAttackFlag_Result) and not btl::BattleGlobal::IsGameOver())
			{
				btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle);

				if (not TargetCharacter or TargetCharacter->IsDead(false, true))
				{
					PlayNarratorVoice(true, 6, 0);
				}
				else
				{
					PlayNarratorVoice(true, 5, 2);
				}

				if (btl::BattleGlobal::IsEnableBattle())
				{
					This->ResultDuration = 2.5f;
				}
				else
				{
					This->ResultDuration = 1.0f;
				}

				GfMenuObjChainAttack::OpenResult(This->Flags.Test(btl::ChainAttackFlag_Dead), This->ResultDuration);

				if (This->Flags.Test(btl::ChainAttackFlag_Overkill))
				{
					btl::Utility::AchieveCondition(btl::AchievementType_Overkill, GfObjHandle(), 0);
				}

				btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackResult, true);
			}
			else
			{
				This->ResultDuration = 0.0f;
			}

			This->ResultElapsed = 0.0f;
			This->State = State_ResultWait;

			break;
		}
		case State_ResultWait:
		{
			This->ResultElapsed += InUpdateInfo.ElapsedRealTime;

			if (This->ResultElapsed < This->ResultDuration)
			{
				break;
			}

			if (This->Flags.Test(btl::ChainAttackFlag_Setup))
			{
				for (uint32 i = 0; i < This->GroupCount; ++i)
				{
					const btl::ChainAttackInitialGroupState& InitialGroupState = This->InitialGroupStates[This->GroupIndices[i]];

					if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GetDriverObjHandle(i)))
					{
						btl::Character* BladeCharacter = DriverCharacter->GetBuddyCharacterNoDummy();

						if (not DriverCharacter->IsInsideBattleLock() or InitialGroupState.bInsideBattleLock)
						{
							if (DriverCharacter->IsBattle())
							{
								DriverCharacter->SetWarpPosition(InitialGroupState.DriverPosition, true);
								DriverCharacter->SetWarpDirection(InitialGroupState.DriverDirection);
							}

							if (BladeCharacter and BladeCharacter->IsBattle())
							{
								BladeCharacter->SetWarpPosition(InitialGroupState.BladePosition, true);
								BladeCharacter->SetWarpDirection(InitialGroupState.BladeDirection);
							}
						}
					}
				}

				This->Flags.Clear(btl::ChainAttackFlag_Setup);
			}

			GfChainAttackCameraManager::End();
			GfGameManager::SetEnableCollisionVelocity(true);

			if (This->Flags.Test(btl::ChainAttackFlag_Attack))
			{
				float AddPartyGaugeRate = 0.0f;

				for (uint32 i = 0; i < This->GroupCount; ++i)
				{
					GfObjHandle DriverObjHandle = GetDriverObjHandle(i);

					if (btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle))
					{
						AddPartyGaugeRate += DriverCharacter->SatisfyEnhanceCondition(btl::EnhanceType_ChainAttackEndPartyGaugeUp);
					}
				}

				if (AddPartyGaugeRate != 0.0f)
				{
					btl::DataManager::AddPartyGauge(AddPartyGaugeRate);
				}

				if (not btl::BattleGlobal::IsDifficultyEasy())
				{
					float AddRecastRate = btl::BattleGlobal::GetDifficultyEnemyPower() * 0.14f;

					btl::CharacterManager::ForEachCharacter(
						btl::Utility::GetLeader(),
						btl::CharacterListMode_Foe,
						btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
						[&](btl::Character* IterCharacter)
					{
						btl::ArtsPaletteData& ArtsPalette = IterCharacter->GetArtsPalette();
						uint32 AddRecastSlotBitmap = mm::ThreadRand::Int(INT32_MAX);

						for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
						{
							if (mm::Bit::Test(AddRecastSlotBitmap, i))
							{
								btl::ArtsSlotData& ArtSlot = ArtsPalette.GetSlot(i);

								if (ArtSlot.IsValid())
								{
									ArtSlot.AddRecast(AddRecastRate * mm::ThreadRand::Float(), true);
								}
							}
						}

						return false;
					});
				}
			}
			else
			{
				btl::DataManager::SetPartyGauge(btl::PARTY_GAUGE_MAX);
			}

			if (This->Flags.Test(btl::ChainAttackFlag_Status))
			{
				GfMenuObjChainAttack::CloseStatus();

				This->Flags.Clear(btl::ChainAttackFlag_Status);
			}

			This->State = State_ResultExit;

			[[fallthrough]];
		}
		case State_ResultExit:
		{
			DropAllItem();

			if (This->Flags.TestAll(btl::ChainAttackFlag_Attack, btl::ChainAttackFlag_Result))
			{
				GfObjHandle DriverObjHandle = GetDriverObjHandle();
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				DriverCharacter->NotifyTalkTrigger(btl::TalkTriggerType_ChainAttackEnd);
			}

			btl::BattleGlobal::SetPause(btl::PauseType_ChainAttackResult, false);
			btl::BattleGlobal::SetNoAIBladeChange(0.5f);

			Reset(State_None);

			break;
		}
	}

	if (not IsResult())
	{
		btl::BattleGlobal::SetTargetLock();
		btl::BattleGlobal::SetElementalComboImmortal(GfObjHandle());

		for (uint32 i = 0; i < This->GroupCount; ++i)
		{
			uint32 GroupIndex = This->GroupIndices[i];
			GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(GroupIndex);

			if (btl::BladeArtsManager::IsRegister(DriverObjHandle) or btl::SpAttackManager::IsRegister(DriverObjHandle))
			{
				GfDataObjAcc DriverDataAcc(DriverObjHandle);
				uint32 ActiveBladeSlot = DriverDataAcc.GetCurrentBladeSlot();

				if (not mm::Bit::Test(This->GroupBladeAchievBitmaps[GroupIndex], ActiveBladeSlot))
				{
					btl::Utility::AchieveCondition(btl::AchievementType_ChainAttack, DriverObjHandle, 0);

					mm::Bit::Set(This->GroupBladeAchievBitmaps[GroupIndex], ActiveBladeSlot);
				}
			}
		}

		float BonusRate = GetBonusRate(This->TargetObjHandle);
		uint32 OverkillBonus = 0;

		if (BonusRate > 0.0f)
		{
			OverkillBonus = mm::Math::Trunc(BonusRate * 100.0f) + 100;
		}

		if (not This->Flags.Test(btl::ChainAttackFlag_Narrator))
		{
			uint32 PrevOverkillBonus = This->OverkillBonus;
			int32 NarrationParam = 0;

			if ((OverkillBonus >= 900 and PrevOverkillBonus < 900)
				or (OverkillBonus >= 800 and PrevOverkillBonus < 800)
				or (OverkillBonus >= 700 and PrevOverkillBonus < 700)
				or (OverkillBonus >= 600 and PrevOverkillBonus < 600))
			{
				NarrationParam = 6;
			}
			else if (OverkillBonus >= 500 and PrevOverkillBonus < 500)
			{
				NarrationParam = 5;
			}
			else if (OverkillBonus >= 400 and PrevOverkillBonus < 400)
			{
				NarrationParam = 4;
			}

			if (NarrationParam != 0)
			{
				btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_ButtonChallenge, NarrationParam, 0);
			}
		}

		This->OverkillBonus = OverkillBonus;
	}

	if (This->OverkillCallContext)
	{
		if (This->OverkillCallContext->IsTerm())
		{
			mm::SafeRelease(This->OverkillCallContext);
		}
	}

	if (This->OverkillSlowHandle and not This->OverkillCallContext)
	{
		btl::BattleGlobal::DeleteSlow(This->OverkillSlowHandle);

		This->OverkillSlowHandle = btl::SlowHandle();
	}
}

void btl::ChainAttackManager::Start(GfObjHandle InTargetObjHandle)
{
	Reset(State_Start);

	This->TargetObjHandle = InTargetObjHandle;

	btl::BattleGlobal::SetTargetLock();

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->GroupBladeAchievBitmaps[i] = 0;
	}
}

void btl::ChainAttackManager::Reset(uint32 InState)
{
	if (This->ChainAttack)
	{
		GfChainAttack::Destroy();

		This->ChainAttack = nullptr;
	}

	mm::SafeRelease(This->StatusCallContext);
	mm::SafeRelease(This->OverkillCallContext);

	if (This->GlowEffectHandle)
	{
		fw::EffectManager::Get().Dead(This->GlowEffectHandle);

		This->GlowEffectHandle = fw::EffectHandle();
	}

	if (This->FullBurstSlowHandle)
	{
		btl::BattleGlobal::DeleteSlow(This->FullBurstSlowHandle);

		This->FullBurstSlowHandle = btl::SlowHandle();
	}

	if (This->FullBurstCamera)
	{
		This->FullBurstCamera->Pop(0);
	}

	mm::SafeRelease(This->FullBurstCallContext);

	mm::SafeRelease(This->FullBurstCamera);

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->Groups[i] = btl::ChainAttackGroup();
	}

	if (This->ElementalBurstSlowHandle)
	{
		btl::BattleGlobal::DeleteSlow(This->ElementalBurstSlowHandle);

		This->ElementalBurstSlowHandle = btl::SlowHandle();
	}

	if (This->OverkillSlowHandle)
	{
		btl::BattleGlobal::DeleteSlow(This->OverkillSlowHandle);

		This->OverkillSlowHandle = btl::SlowHandle();
	}

	This->DropData.Clear();

	mm::SafeRelease(This->StartDirectorCamera);

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->StartDirectorMindEyeEffectHandles[i] = fw::EffectHandle();
	}

	This->StartDirectorState = StartDirectorState_StartFadeOut;
	This->StartDirectorEffectHandle = fw::EffectHandle();
	This->StartDirectorElapsedFrame = 0.0f;

	mm::SafeRelease(This->StartDirectorCallContext);

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->GroupIndices[i] = NO_INDEX;
		This->GroupBladeAchievBitmaps[i] = 0;
	}

	This->TargetObjHandle = GfObjHandle();
	This->NextRoundButtonChallengeHandle = btl::ButtonChallengeHandle();
	This->ResultDuration = 0.0f;
	This->ResultElapsed = 0.0f;
	This->ElapsedTime = 0.0f;
	This->RemainingTime = 0.0f;
	This->PartyGauge = 0;
	This->DamageRate = btl::CHAIN_ATTACK_BASE_DAMAGE_RATE;
	This->BurstAttributeBitmap.Clear();
	This->OverkillStartHp = 0;
	This->OverkillDamage = 0;
	This->CriticalBonus = 0.0f;
	This->TotalDamage = 0;
	This->OverkillBonus = 0;
	This->RoundCount = 0;
	This->TimeoutElapsed = 0.0f;
	This->TimeoutRemaining = 0.0f;
	This->ActiveIndex = 0;
	This->GroupCount = 0;
	This->ElementalBurstCount = 0;
	This->RoundElementalBurstCount = 0;
	This->Flags.Clear();
	This->State = InState;
}

void btl::ChainAttackManager::ElementalBurst(GfAttribute InAttribute, bool bInSlow)
{
	if (mm::OneOf(This->State, State_None, State_FullBurstStart) or IsResult())
	{
		return;
	}

	if (InAttribute == GfAttribute_None)
	{
		return;
	}

	This->BurstAttributeBitmap.Set(InAttribute);

	uint32 ElementCount = This->BurstAttributeBitmap.GetSize();

	if (ElementCount == 0)
	{
		return;
	}

	if (This->RoundElementalBurstCount == 0 and This->RoundCount < 9)
	{
		GfMenuObjChainAttack::OpenRoundExtend();

		This->Flags.Set(btl::ChainAttackFlag_Extend);
	}

	if (This->ElementalBurstCount != UINT8_MAX)
	{
		This->ElementalBurstCount++;
	}

	if (This->RoundElementalBurstCount != UINT8_MAX)
	{
		This->RoundElementalBurstCount++;
	}

	AddDamageRate(BTL_BallBreak_DamageRate(ElementCount));

	uint32 NewPartyGauge = This->PartyGauge + BTL_BallBreak_FBGauge(This->RoundElementalBurstCount);

	This->PartyGauge = mm::Math::Min(NewPartyGauge, btl::PARTY_GAUGE_MAX);
	This->Flags.Set(btl::ChainAttackFlag_FullBurst, This->PartyGauge >= btl::PARTY_GAUGE_MAX);

	for (uint32 i = 0; i < This->GroupCount; ++i)
	{
		btl::ChainAttackGroup& Group = This->Groups[This->GroupIndices[i]];

		for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
		{
			btl::ChainAttackGroupBlade& GroupBlade = Group.Blades[j];

			if (GroupBlade.Id and GroupBlade.Slot != NO_INDEX)
			{
				GroupBlade.Recast = mm::Math::Clamp(GroupBlade.Recast + 0.5f, 0.0f, 1.0f);
			}
		}
	}

	PlayNarratorVoice(false, 2, 0);

	if (bInSlow)
	{
		This->ElementalBurstSlowHandle = btl::BattleGlobal::RegisterSlow(btl::BalanceAccess::GetChainAttackFullBurstSlowRate(), btl::BalanceAccess::GetChainAttackFullBurstSlowDuration(), 0.0f);
	}
}

bool btl::ChainAttackManager::StartDirectorProc(const fw::UpdateInfo& InUpdateInfo)
{
	bool bEnd = false;

	switch (This->StartDirectorState)
	{
		case StartDirectorState_StartFadeOut:
		{
			GfSmallComFade::Create(2, btl::BalanceAccess::GetChainAttackStartDirectorStartFadeOutFrame(), mm::Col4(btl::BalanceAccess::GetChainAttackStartDirectorStartFadeColor(), 1.0f));

			This->StartDirectorState = StartDirectorState_StartFadeOutWait;

			break;
		}
		case StartDirectorState_StartFadeOutWait:
		{
			if (GfGameManager::IsFading())
			{
				break;
			}

			This->StartDirectorState = StartDirectorState_SetupAction;

			[[fallthrough]];
		}
		case StartDirectorState_SetupAction:
		{
			if (btl::BladeChangeManager::IsDisableCancel())
			{
				break;
			}

			for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
			{
				GfObjHandle DriverObjHandle = GfGameParty::GetHandleDriver(i);

				if (not DriverObjHandle)
				{
					continue;
				}

				if (btl::Utility::IsDummyDriver(DriverObjHandle))
				{
					continue;
				}

				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(DriverObjHandle);

				if (not DriverCharacter
					or not DriverCharacter->IsBattle()
					or DriverCharacter->IsDead()
					or DriverCharacter->IsOnSlide())
				{
					continue;
				}

				btl::BladeArtsManager::FinishBladeArts(DriverObjHandle);
				btl::BladeChangeManager::FinishBladeChange(DriverObjHandle);

				if (not DriverCharacter->IsAction(btl::ActionType_Idle))
				{
					if (DriverCharacter->IsBattle())
					{
						DriverCharacter->SetAction(btl::ActionType_Idle);
					}

					DriverCharacter->ResetAlphaRate();
					DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_ALL, 1.0f, ml::FrameToTime(0.1f), true);
				}

				GfObjHandle BladeObjHandle = GfGameParty::GetHandleBlade(i);

				if (btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(BladeObjHandle))
				{
					if (not BladeCharacter->IsAction(btl::ActionType_Idle))
					{
						if (BladeCharacter->IsBattle())
						{
							BladeCharacter->SetAction(btl::ActionType_Idle);
						}

						BladeCharacter->ResetAlphaRate();
						BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_ALL, 1.0f, ml::FrameToTime(0.1f), true);

						if (BladeCharacter->GetObjId() == GfBladeId_Hanabuster)
						{
							BladeCharacter->InitializeHanaBusterAlpha(true);
							BladeCharacter->GetParameter()->ResetHanaBusterRebootTimer();
						}
					}
				}

				DriverCharacter->ResetRequestPermit();
			}

			btl::BattleGlobal::DeleteElementalComboCamera();
			btl::BattleGlobal::SetElementalComboImmortal(GfObjHandle());
			btl::BattleGlobal::DeleteUniteComboDirector();

			This->StartDirectorState = StartDirectorState_SetupPosition;

			break;
		}
		case StartDirectorState_SetupPosition:
		{
			ModifyPosition();

			This->StartDirectorState = StartDirectorState_SetupChainAttack;

			break;
		}
		case StartDirectorState_SetupChainAttack:
		{
			This->ChainAttack = GfChainAttack::Create();

			if (not This->ChainAttack)
			{
				GfSmallComFade::Create(2, btl::BalanceAccess::GetChainAttackStartDirectorStartFadeInFrame(), mm::Col4(btl::BalanceAccess::GetChainAttackStartDirectorStartFadeColor(), 0.0f));

				bEnd = true;

				break;
			}

			This->StartDirectorState = StartDirectorState_SetupCamera;

			break;
		}
		case StartDirectorState_SetupCamera:
		{
			if (not btl::BattleGlobal::IsEnableBattle())
			{
				GfChainAttack::Destroy();

				This->ChainAttack = nullptr;

				GfSmallComFade::Create(2, btl::BalanceAccess::GetChainAttackStartDirectorStartFadeInFrame(), mm::Col4(btl::BalanceAccess::GetChainAttackStartDirectorStartFadeColor(), 0.0f));

				bEnd = true;

				break;
			}

			if (not This->ChainAttack->IsPlay())
			{
				break;
			}

			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				uint32 GroupIndex = This->GroupIndices[i];
				btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GfGameParty::GetHandleDriver(GroupIndex));

				if (not DriverCharacter)
				{
					continue;
				}

				GfObjHandle DriverObjHandle = This->ChainAttack->GetDriver(GroupIndex);

				if (not DriverObjHandle)
				{
					continue;
				}

				GfObjAcc DriverObjAcc(DriverObjHandle);
				GfObj* DriverObj = DriverObjAcc.GetObj();

				DriverObjAcc.SetAlphaNormal(1.0f);

				if (GfComTransform* TransformComponent = DriverObj->GetTransformComponent())
				{
					TransformComponent->GetFrame()->MakeLocalTransform().Position = btl::BalanceAccess::GetChainAttackStartDirectorPosition(i);
				}

				uint32 WeaponTypeId = DriverCharacter->GetWeaponType(true);
				uint32 AnimationType = 0;

				if (GfComAsm* AsmComponent = DriverObj->GetAsmComponent())
				{
					if (i == 0)
					{
						AnimationType = 1;
					}
					else
					{
						uint32 Random = mm::ThreadRand::Int(426);

						if (Random < 128)
						{
							AnimationType = 0;
						}
						else if (Random < 382)
						{
							AnimationType = 1;
						}
						else
						{
							AnimationType = 2;
						}
					}

					mm::Str32 AnimationState;

					switch (AnimationType)
					{
						case 0:
							AnimationState = mm::Str32::Format("S_%02d_btidle", WeaponTypeId);
							break;
						case 1:
							AnimationState = mm::Str32::Format("S_%02d_weaponchange_01", WeaponTypeId);
							break;
						case 2:
							AnimationState = "S_cheer";
							break;
					}

					if (not AsmComponent->SetState(AnimationState))
					{
						AnimationType = 0;
					}
				}

				if (AnimationType == 2)
				{
					if (GfAppendHandles* WeaponAppendHandles = This->ChainAttack->GetWeapon(GroupIndex))
					{
						for (uint32 j = 0; j < GF_HAND_COUNT; ++j)
						{
							if (GfObjHandle WeaponObjHandle = WeaponAppendHandles->GetObjHandle(j))
							{
								GfObjAcc WeaponObjAcc(WeaponObjHandle);

								WeaponObjAcc.SetAlphaNormal(0.0f);
							}
						}
					}
				}
				else
				{
					GfObjUtil::ResetWeaponMotion(DriverObjHandle);

					if (DriverCharacter->IsEnableBattleFace())
					{
						DriverObj->GetAsmComponent()->EaseInAdditiveState("S_eye_battle", 0.01f, GfAnimLayer_Eye);
					}
				}

				if (DriverCharacter->GetParameter()->IsMindEye())
				{
					if (GfComEffectCaster* EffectCasterComponent = DriverCharacter->GetEffectCasterComponent())
					{
						This->StartDirectorMindEyeEffectHandles[i] = fw::EffectManager::Get().Create("pc000501_eye_kiseki", EffectCasterComponent->GetEffectPack());

						if (This->StartDirectorMindEyeEffectHandles[i])
						{
							fw::EffectManager::Get().SetViewIndex(This->StartDirectorMindEyeEffectHandles[i], 1);
						}

						UpdateStartDirectorEffect(i);
					}
				}

				if (i == 0)
				{
					uint32 ObjId = DriverCharacter->GetObjId();
					const char* CameraName;

					if (AnimationType != 0)
					{
						CameraName = BTL_ChainAttackStart_Wpnb(ObjId, WeaponTypeId - 1);
					}
					else
					{
						CameraName = BTL_ChainAttackStart_Wpn(ObjId, WeaponTypeId - 1);
					}

					if (not mm::String::IsNullOrEmpty(CameraName))
					{
						if (GfGimmickCamera* Camera = GfGimmickCamera::Create(CameraName, DriverObjHandle))
						{
							Camera->Push(1);
							Camera->SetCollision(true);
							Camera->Play();

							This->StartDirectorCamera <<= Camera;
						}
					}
				}
			}

			This->StartDirectorEffectHandle = fw::EffectManager::Get().Create("cmn_000_050");

			fw::EffectManager::Get().SetViewIndex(This->StartDirectorEffectHandle, 1);

			PlayNarratorVoice(false, 1, 2);

			This->StartDirectorCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

			GfMenuObjChainAttack::OpenStart(This->StartDirectorCallContext);

			GfSmallComFade::Create(2, btl::BalanceAccess::GetChainAttackStartDirectorStartFadeInFrame(), mm::Col4(btl::BalanceAccess::GetChainAttackStartDirectorStartFadeColor(), 0.0f));

			This->StartDirectorState = StartDirectorState_EndFadeOut;

			break;
		}
		case StartDirectorState_EndFadeOut:
		{
			for (uint32 i = 0; i < This->GroupCount; ++i)
			{
				UpdateStartDirectorEffect(i);
			}

			This->StartDirectorElapsedFrame += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

			if (This->StartDirectorElapsedFrame < btl::BalanceAccess::GetChainAttackStartDirectorWaitFrame())
			{
				break;
			}

			GfSmallComFade::Create(2, btl::BalanceAccess::GetChainAttackStartDirectorEndFadeOutFrame(), mm::Col4(btl::BalanceAccess::GetChainAttackStartDirectorEndFadeColor(), 1.0f));

			This->StartDirectorElapsedFrame = 0.0f;
			This->StartDirectorState = StartDirectorState_EndFadeOutWait;

			break;
		}
		case StartDirectorState_EndFadeOutWait:
		{
			if (GfGameManager::IsFading())
			{
				for (uint32 i = 0; i < This->GroupCount; ++i)
				{
					UpdateStartDirectorEffect(i);
				}

				break;
			}

			for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
			{
				if (This->StartDirectorMindEyeEffectHandles[i])
				{
					fw::EffectManager::Get().Remove(This->StartDirectorMindEyeEffectHandles[i]);

					This->StartDirectorMindEyeEffectHandles[i] = fw::EffectHandle();
				}
			}

			This->StartDirectorElapsedFrame += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

			if (This->StartDirectorElapsedFrame < 60.0f and (btl::ButtonChallenge::IsProc() or not btl::UIManager::IsPlayerBattle()))
			{
				break;
			}

			if (This->StartDirectorCamera)
			{
				This->StartDirectorCamera->Pop(1);

				mm::SafeRelease(This->StartDirectorCamera);
			}

			GfChainAttack::Destroy();

			This->ChainAttack = nullptr;

			if (This->StartDirectorEffectHandle)
			{
				fw::EffectManager::Get().Remove(This->StartDirectorEffectHandle);

				This->StartDirectorEffectHandle = fw::EffectHandle();
			}

			mm::SafeRelease(This->StartDirectorCallContext);

			btl::BattleGlobal::DeleteElementalComboCamera();
			btl::BattleGlobal::SetElementalComboImmortal(GfObjHandle());
			btl::BattleGlobal::DeleteUniteComboDirector();

			This->StartDirectorState = StartDirectorState_End;

			break;
		}
		case StartDirectorState_End:
		{
			GfSmallComFade::Create(2, btl::BalanceAccess::GetChainAttackStartDirectorEndFadeInFrame(), mm::Col4(btl::BalanceAccess::GetChainAttackStartDirectorEndFadeColor(), 0.0f));

			bEnd = true;

			break;
		}
	}

	if (not bEnd)
	{
		return false;
	}

	This->StartDirectorCamera = nullptr;

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		This->StartDirectorMindEyeEffectHandles[i] = fw::EffectHandle();
	}

	This->StartDirectorState = 0;
	This->StartDirectorEffectHandle = fw::EffectHandle();
	This->StartDirectorElapsedFrame = 0.0f;
	This->StartDirectorCallContext = nullptr;

	return true;
}

void btl::ChainAttackManager::UpdateStartDirectorEffect(uint32 InIndex)
{
	GfObjHandle DriverObjHandle = This->ChainAttack->GetDriver(This->GroupIndices[InIndex]);

	if (not DriverObjHandle)
	{
		return;
	}

	GfObjAcc DriverObjAcc(DriverObjHandle);
	GfObj* DriverObj = DriverObjAcc.GetObj();

	if (not DriverObj)
	{
		return;
	}

	GfComTransform* TransformComponent = DriverObj->GetTransformComponent();

	if (not TransformComponent)
	{
		return;
	}

	mm::Vec3 FramePosition = TransformComponent->GetFrame()->MakeLocalTransform().Position;

	if (not This->StartDirectorMindEyeEffectHandles[InIndex])
	{
		return;
	}

	if (not fw::EffectManager::Get().IsAlive(This->StartDirectorMindEyeEffectHandles[InIndex]))
	{
		This->StartDirectorMindEyeEffectHandles[InIndex] = fw::EffectHandle();

		return;
	}

	mm::Vec3 EffectPosition;
	fw::Transform BoneTransform;

	if (not btl::Utility::GetNodePosition(DriverObjHandle, "JU_head", EffectPosition)
		or not DriverObjAcc.GetBoneTransformByName(BoneTransform, "JU_head"))
	{
		fw::EffectManager::Get().Remove(This->StartDirectorMindEyeEffectHandles[InIndex]);

		This->StartDirectorMindEyeEffectHandles[InIndex] = fw::EffectHandle();

		return;
	}

	static const mm::Vec3 MindEyeTranslation(0.038f, 0.085f, 0.046f);
	static const mm::Vec3 MindEyeRotation(-MM_HALF_PI, -MM_HALF_PI, 0.0f);

	EffectPosition += FramePosition;
	EffectPosition += mm::Quat::Rotate(BoneTransform.Rotation, MindEyeTranslation);

	mm::Quat EffectRotation = mm::Quat::Mul(BoneTransform.Rotation, mm::Quat::YawPitchRoll(MindEyeRotation));

	fw::EffectManager::Get().SetMatrix(This->StartDirectorMindEyeEffectHandles[InIndex], mm::Mat44::RotationTranslation(EffectRotation, EffectPosition));
}

void btl::ChainAttackManager::RecoveryKizuna(uint32 InIndex)
{
	btl::GroupData& Group = btl::DataManager::GetGroup(GetGroupIndex(InIndex));

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
	{
		btl::GroupBladeData& GroupBlade = Group.GetBlade(i);

		if (GroupBlade.IsActive() and GroupBlade.GetKizunaGauge().GetGauge() < btl::KIZUNA_GAUGE_MIN)
		{
			GroupBlade.GetKizunaGauge().SetGauge(btl::KIZUNA_GAUGE_MIN);
		}
	}
}

void btl::ChainAttackManager::ModifyPosition()
{
	for (uint32 i = 0; i < This->GroupCount; ++i)
	{
		ModifyPositionGroup(i);
	}
}

void btl::ChainAttackManager::ModifyPositionGroup(uint32 InIndex)
{
	GfObjHandle DriverObjHandle = GetDriverObjHandle(InIndex);
	GfObjHandle BladeObjHandle = GetBladeObjHandle(NO_INDEX, InIndex);

	ModifyPositionForward(DriverObjHandle);
	ModifyPositionBackward(DriverObjHandle, BladeObjHandle);
}

void btl::ChainAttackManager::ModifyPositionForward(GfObjHandle InDriverObjHandle)
{
	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InDriverObjHandle);

	if (not DriverCharacter
		or not DriverCharacter->IsBattle())
	{
		return;
	}

	DriverCharacter->ResetAlphaRate();
	DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_ALL, 1.0f, ml::FrameToTime(1.0f), true);

	btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle);

	if (not TargetCharacter)
	{
		return;
	}

	float Distance = 0.0f;

	for (uint32 i = 0; i < btl::REGULAR_ARTS_SLOT_MAX; ++i)
	{
		const btl::ArtsSlotData& ArtsSlot = DriverCharacter->GetArtsSlot(i);

		if (ArtsSlot.IsValid())
		{
			const btl::ArtsData& ArtsData = ArtsSlot.GetArtsData();

			Distance = DriverCharacter->GetArtsAttackDistance(ArtsData) * 0.8f;

			break;
		}
	}

	Distance += DriverCharacter->GetParameter()->GetRadius() * 0.5f;

	mm::Vec3 DriverPos = DriverCharacter->GetPosition();
	mm::Vec3 TargetPos = TargetCharacter->GetPosition();

	if (mm::Vec3::DistanceXZ(DriverPos, TargetPos) <= Distance and DriverCharacter->IsLanding())
	{
		DriverCharacter->TurnToDirection(btl::Utility::GetDirectionXZ(DriverPos, TargetPos), true, false);
	}
	else
	{
		mm::Vec3 TargetToDriverDir = DriverPos - TargetPos;

		if (not btl::Utility::NormalizeXZ(TargetToDriverDir))
		{
			return;
		}

		btl::CheckPositionParams CheckPositionParams;

		CheckPositionParams.StartPosition = TargetPos + (TargetToDriverDir * Distance);

		float LandHeight = DriverCharacter->GetPositionLandHeight(CheckPositionParams.StartPosition, 0.5f);

		if (btl::Utility::IsValidLandHeight(CheckPositionParams.StartPosition, LandHeight))
		{
			CheckPositionParams.StartPosition.Y = mm::Math::Max(LandHeight, btl::Utility::GetLandHeight(CheckPositionParams.StartPosition, 5.0f, true, false));
		}
		else
		{
			CheckPositionParams.StartPosition.Y = TargetPos.Y;
		}

		CheckPositionParams.EndPosition = TargetPos;
		CheckPositionParams.bTestStart = true;
		CheckPositionParams.bEndHeight = true;
		CheckPositionParams.bDepthFirstSearch = false;
		CheckPositionParams.bValidLandPosition = true;
		CheckPositionParams.AngleStepCount = 6;
		CheckPositionParams.DistanceStepCount = 8;
		CheckPositionParams.DistanceStart = 0.25f;
		CheckPositionParams.DistanceStep = 0.25f;
		CheckPositionParams.RangeMin = 0.5f;
		CheckPositionParams.LandDistanceMax = 8.5f;

		bool bValidPos = DriverCharacter->CheckValidPosition(CheckPositionParams);

		if (not bValidPos)
		{
			CheckPositionParams.StartPosition = TargetPos;
			CheckPositionParams.EndPosition = TargetPos;
			CheckPositionParams.Direction = TargetToDriverDir;
			CheckPositionParams.bTestStart = false;
			CheckPositionParams.bEndHeight = true;
			CheckPositionParams.bDepthFirstSearch = true;
			CheckPositionParams.bValidLandPosition = true;
			CheckPositionParams.AngleStepCount = 6;
			CheckPositionParams.DistanceStepCount = 8;
			CheckPositionParams.DistanceStart = DriverCharacter->GetParameter()->GetRadius() + TargetCharacter->GetParameter()->GetRadius();
			CheckPositionParams.DistanceStep = 0.25f;
			CheckPositionParams.RangeMin = 0.5f;
			CheckPositionParams.LandDistanceMax = 8.5f;

			bValidPos = DriverCharacter->CheckValidPosition(CheckPositionParams);
		}

		if (bValidPos)
		{
			DriverCharacter->SetWarpPosition(CheckPositionParams.ValidPosition, true);
			DriverCharacter->SetWarpDirection(btl::Utility::GetDirectionXZ(CheckPositionParams.ValidPosition, TargetPos));
		}
		else
		{
			DriverCharacter->TurnToDirection(btl::Utility::GetDirectionXZ(DriverPos, TargetPos), true, false);
		}

		DriverCharacter->ResetForce();
	}
}

void btl::ChainAttackManager::ModifyPositionBackward(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle)
{
	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InBladeObjHandle);

	if (not BladeCharacter)
	{
		return;
	}

	BladeCharacter->ResetAlphaRate();
	BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_ALL, 1.0f, ml::FrameToTime(1.0f), true);

	if (BladeCharacter->GetObjId() == GfBladeId_Hanabuster)
	{
		BladeCharacter->InitializeHanaBusterAlpha(true);
		BladeCharacter->GetParameter()->ResetHanaBusterRebootTimer();
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InDriverObjHandle);

	if (not DriverCharacter
		or not DriverCharacter->IsBattle()
		or not BladeCharacter->IsBattle())
	{
		return;
	}

	btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle);

	if (not TargetCharacter)
	{
		return;
	}

	mm::Vec3 DriverPos = DriverCharacter->IsWarp() ? DriverCharacter->GetWarpPosition() : DriverCharacter->GetPosition();
	mm::Vec3 TargetPos = TargetCharacter->GetPosition();
	mm::Vec3 DriverToTargetDir = btl::Utility::GetDirectionXZ(DriverPos, TargetPos);
	mm::Vec3 BladePos;

	if (BladeCharacter->GetBladeMovePos(BladePos, DriverCharacter, &DriverToTargetDir, false))
	{
		BladeCharacter->SetWarpPosition(BladePos, true);
		BladeCharacter->SetWarpDirection(btl::Utility::GetDirectionXZ(BladePos, DriverPos));
	}
	else
	{
		BladeCharacter->TurnToDirection(btl::Utility::GetDirectionXZ(BladeCharacter->GetPosition(), DriverPos), true, false);
	}

	BladeCharacter->ResetForce();
}

void btl::ChainAttackManager::UpdateDropPos()
{
	for (btl::ChainAttackDropData& DropData : This->DropData)
	{
		btl::Utility::GetObjectPosition(DropData.ObjHandle, DropData.Position);

		if (btl::Character* Character = btl::CharacterManager::GetCharacter(DropData.ObjHandle))
		{
			DropData.Position.Y += Character->GetParameter()->GetCenterHeight();
		}
	}
}

void btl::ChainAttackManager::DropAllItem()
{
	for (const btl::ChainAttackDropData& DropData : This->DropData)
	{
		uint32 DropCount = DropData.ItemIds.GetSize();

		if (DropData.Gold > 0)
		{
			DropCount++;
		}

		if (DropData.EtherCube > 0)
		{
			DropCount++;
		}

		if (DropCount > 0)
		{
			GfDropItemEmitParams EmitParams;

			EmitParams.Position = DropData.Position;
			EmitParams.Rotation = DropData.Rotation;
			EmitParams.Angle = DropData.Angle;
			EmitParams.ParamIndex = DropData.ParamIndex;
			EmitParams.ItemInfos.Initialize(fw::Mem_Proc, DropCount);

			if (DropData.Gold > 0)
			{
				GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

				ItemInfo.PopCount = mm::Math::Min(DropData.GoldCount, DropData.Gold);
				ItemInfo.Gold = DropData.Gold;
			}

			for (uint32 ItemId : DropData.ItemIds)
			{
				GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

				ItemInfo.PopCount = 1;
				ItemInfo.ItemId = ItemId;
				ItemInfo.ItemChance = 100;
			}

			if (DropData.EtherCube > 0)
			{
				GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

				ItemInfo.PopCount = mm::Math::Min(DropData.EtherCubeCount, DropData.EtherCube);
				ItemInfo.EtherCube = DropData.EtherCube;
			}

			GfFieldObjDropItem::EmitDropItems(EmitParams);
		}

		if (not DropData.HealPotionLevels.IsEmpty())
		{
			GfDropItemEmitParams EmitParams;

			EmitParams.Position = DropData.Position;
			EmitParams.Rotation = DropData.Rotation;
			EmitParams.Angle = DropData.Angle;
			EmitParams.ParamIndex = DropData.ParamIndex;
			EmitParams.ItemInfos.Initialize(fw::Mem_Proc, DropData.HealPotionLevels.GetSize());

			for (uint32 Level : DropData.HealPotionLevels)
			{
				GfDropItemInfo& ItemInfo = EmitParams.ItemInfos.Add();

				ItemInfo.PopCount = 1;
				ItemInfo.ItemId = GfHealPotionItemId_START + Level - 1;
				ItemInfo.ExtraLife = btl::BattleGlobal::GetHealPotionExtraDuration();
			}

			GfFieldObjDropItem::EmitDropItems(EmitParams);
		}
	}

	This->DropData.Clear();
}

void btl::ChainAttackManager::AddDropData(GfObjHandle InObjHandle, uint32 InGold, uint32 InGoldCount, const uint32* InItemIds, uint32 InItemCount, uint32 InEtherCube, uint32 InEtherCubeCount, uint32 InParamIndex, const mm::Vec3& InPosition, float InRotation, float InAngle)
{
	btl::ChainAttackDropData* DropData = nullptr;

	for (btl::ChainAttackDropData& Data : This->DropData)
	{
		if (Data.ObjHandle == InObjHandle)
		{
			DropData = &Data;

			break;
		}
	}

	if (not DropData)
	{
		if (This->DropData.IsFull())
		{
			return;
		}

		DropData = &This->DropData.Add();
	}

	DropData->ObjHandle = InObjHandle;
	DropData->Position = InPosition;
	DropData->Rotation = InRotation;
	DropData->Angle = InAngle;
	DropData->ParamIndex = InParamIndex;

	for (uint32 i = 0; i < InItemCount; ++i)
	{
		if (DropData->ItemIds.IsFull())
		{
			DropData->ItemIds.PopFront();
		}

		DropData->ItemIds.PushBack(InItemIds[i]);
	}

	DropData->Gold += InGold;
	DropData->GoldCount = mm::Math::Max(DropData->GoldCount, InGoldCount);
	DropData->EtherCube += InEtherCube;
	DropData->EtherCubeCount = mm::Math::Max(DropData->EtherCubeCount, InEtherCubeCount);
}

void btl::ChainAttackManager::AddDropHealPotionData(GfObjHandle InObjHandle, uint32 InCount, uint32 InLevelMin, uint32 InLevelMax, uint32 InParamIndex, const mm::Vec3& InPosition, float InRotation, float InAngle)
{
	btl::ChainAttackDropData* DropData = nullptr;

	for (btl::ChainAttackDropData& Data : This->DropData)
	{
		if (Data.ObjHandle == InObjHandle)
		{
			DropData = &Data;

			break;
		}
	}

	if (not DropData)
	{
		if (This->DropData.IsFull())
		{
			return;
		}

		DropData = &This->DropData.Add();
	}

	DropData->ObjHandle = InObjHandle;
	DropData->Position = InPosition;
	DropData->Rotation = InRotation;
	DropData->Angle = InAngle;
	DropData->ParamIndex = InParamIndex;

	for (uint32 i = 0; i < InCount; ++i)
	{
		uint32 Level = mm::ThreadRand::Int(InLevelMin, InLevelMax);

		if (DropData->HealPotionLevels.IsFull())
		{
			DropData->HealPotionLevels.PopFront();
		}

		DropData->HealPotionLevels.PushBack(Level);
	}
}

void btl::ChainAttackManager::SetDead()
{
	This->Flags.Set(btl::ChainAttackFlag_Dead);
}

void btl::ChainAttackManager::AddDamageRate(int32 InRate)
{
	if (InRate == 0)
	{
		return;
	}

	if (not IsProc(true))
	{
		return;
	}

	if (IsResult())
	{
		return;
	}

	This->DamageRate += mm::Math::Round(InRate * btl::BattleGlobal::GetDifficultyChainAttackDamageRate());
	This->DamageRate = mm::Math::Clamp(This->DamageRate, btl::CHAIN_ATTACK_BASE_DAMAGE_RATE, btl::CHAIN_ATTACK_BASE_DAMAGE_RATE + 9999);
}

void btl::ChainAttackManager::AddCriticalBonus(float InBonus)
{
	if (This->State == State_None or IsResult())
	{
		return;
	}

	This->CriticalBonus += InBonus;
}

void btl::ChainAttackManager::AddTotalDamage(uint32 InDamage)
{
	if (IsResult())
	{
		return;
	}

	This->TotalDamage += InDamage;
}

void btl::ChainAttackManager::AddOverkillDamage(uint32 InDamage)
{
	if (IsResult())
	{
		return;
	}

	if (btl::BattleGlobal::IsHpLimitQuest())
	{
		if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle))
		{
			if (TargetCharacter->GetParameter()->GetLimitHp() != 0)
			{
				return;
			}
		}
	}

	if (This->Flags.Test(btl::ChainAttackFlag_Overkill))
	{
		This->OverkillDamage += InDamage;
	}
	else
	{
		This->Flags.Set(btl::ChainAttackFlag_Overkill);
		This->OverkillDamage = 0;
		This->OverkillStartHp = 0;

		if (btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle))
		{
			This->OverkillStartHp = TargetCharacter->GetParameter()->GetMaxHp();
		}

		This->OverkillCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

		GfMenuObjChainAttack::OpenOverkill(This->OverkillCallContext);

		This->OverkillSlowHandle = btl::BattleGlobal::RegisterSlow(0.02f, -1.0f, 0.0f);

		This->PlayNarratorVoice(true, 3, 0);
	}
}

void btl::ChainAttackManager::PlayNarratorVoice(bool bInForce, uint32 InParam1, uint32 InParam2)
{
	if (not bInForce and This->Flags.Test(btl::ChainAttackFlag_Narrator))
	{
		return;
	}

	btl::TalkManager::PlayNarrationVoice(btl::TalkNarrationType_ChainAttack, InParam1, InParam2);

	This->Flags.Set(btl::ChainAttackFlag_Narrator);
}

void btl::ChainAttackManager::NextRoundButtonChallengeResultProc(bool bInFail)
{
	if (bInFail)
	{
		for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
		{
			btl::ChainAttackGroup& Group = This->Groups[i];

			Group.ArtsLevel = mm::Math::Clamp(Group.ArtsLevel - 1, 1, GF_BLADE_ARTS_MAX);
		}

		return;
	}

	for (uint32 i = 0; i < btl::PLAYER_GROUP_MAX; ++i)
	{
		btl::ChainAttackGroup& Group = This->Groups[i];

		Group.ArtsLevel = mm::Math::Min(Group.ArtsLevel + 1, GF_BLADE_ARTS_MAX);
	}

	for (uint32 i = 0; i < This->GroupCount; ++i)
	{
		btl::ChainAttackGroup& Group = This->Groups[This->GroupIndices[i]];

		for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX; ++j)
		{
			btl::ChainAttackGroupBlade& GroupBlade = Group.Blades[j];

			if (GroupBlade.Id and GroupBlade.Slot != NO_INDEX)
			{
				GroupBlade.Recast = mm::Math::Clamp(GroupBlade.Recast + 0.5f, 0.0f, 1.0f);
			}
		}
	}
}

bool btl::ChainAttackManager::IsProc(bool bInNoStartWait)
{
	if (This->State == State_None)
	{
		return false;
	}

	if (bInNoStartWait and IsStartWait())
	{
		return false;
	}

	return true;
}

bool btl::ChainAttackManager::IsExit(uint32 InIndex)
{
	if (btl::BattleGlobal::IsGameOver())
	{
		return true;
	}

	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return true;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(GetDriverObjHandle(InIndex));

	if (not DriverCharacter
		or not DriverCharacter->IsBattle()
		or DriverCharacter->IsDead()
		or DriverCharacter->IsFallHitDead())
	{
		return true;
	}

	if (not DriverCharacter->GetParameter()->IsDummyBuddy())
	{
		btl::Character* BladeCharacter = DriverCharacter->GetBuddyCharacter();

		if (not BladeCharacter
			or not BladeCharacter->IsBattle()
			or BladeCharacter->IsDead())
		{
			return true;
		}
	}

	if (GfGameInsideBattleLock::IsActive() and not GfGameInsideBattleLock::IsInside(This->TargetObjHandle))
	{
		return true;
	}

	btl::Character* TargetCharacter = btl::CharacterManager::GetCharacter(This->TargetObjHandle);

	if (not TargetCharacter)
	{
		return true;
	}

	float DriverHeight = DriverCharacter->GetPosition().Y;
	float TargetHeight = TargetCharacter->GetPosition().Y;
	float UpRange = 10.0f + TargetCharacter->GetParameter()->GetCapsuleHeight();
	float DownRange = 10.0f;

	if (TargetCharacter->IsFlying())
	{
		DownRange += TargetCharacter->GetFlyHeight();
	}

	return not mm::Math::IsWithin(DriverHeight, TargetHeight - DownRange, TargetHeight + UpRange);
}

bool btl::ChainAttackManager::IsBladeReady(uint32 InIndex)
{
	const btl::ChainAttackGroup& Group = GetGroup(InIndex);

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		const btl::ChainAttackGroupBlade& GroupBlade = Group.Blades[i];

		if (GroupBlade.Id and GroupBlade.Slot != NO_INDEX and GroupBlade.Recast >= 1.0f)
		{
			return true;
		}
	}

	return false;
}

bool btl::ChainAttackManager::IsStatus()
{
	return This->Flags.Test(btl::ChainAttackFlag_Status);
}

bool btl::ChainAttackManager::IsResult()
{
	return This->State > State_Result_START;
}

bool btl::ChainAttackManager::IsStartWait()
{
	if (This->State == State_None)
	{
		return false;
	}

	return This->State < State_RoundStart;
}

bool btl::ChainAttackManager::IsStopTime()
{
	return This->State == State_ActionSelectWait;
}

bool btl::ChainAttackManager::IsSelectAction()
{
	return This->State == State_ActionSelectWait;
}

bool btl::ChainAttackManager::IsStartDirector()
{
	return This->StartDirectorState > StartDirectorState_StartFadeOut;
}

bool btl::ChainAttackManager::IsStartDirectorAfterFadeOut()
{
	return This->StartDirectorState > StartDirectorState_StartFadeOutWait;
}

bool btl::ChainAttackManager::IsFullBurst()
{
	return This->Flags.Test(btl::ChainAttackFlag_FullBurst);
}

uint32 btl::ChainAttackManager::GetGroupIndex(uint32 InIndex)
{
	if (InIndex == NO_INDEX)
	{
		if (This->ActiveIndex == NO_INDEX)
		{
			return NO_INDEX;
		}

		return mm::IndexCast<uint32>(This->GroupIndices[This->ActiveIndex]);
	}
	else
	{
		return mm::IndexCast<uint32>(This->GroupIndices[InIndex]);
	}
}

uint32 btl::ChainAttackManager::GetPartyGauge()
{
	return This->PartyGauge;
}

uint32 btl::ChainAttackManager::GetArtsLevel(uint32 InGroupIndex)
{
	btl::ChainAttackGroup& Group = This->Groups[InGroupIndex];

	return Group.ArtsLevel;
}

float btl::ChainAttackManager::GetArtsRecast(uint32 InGroupIndex, uint32 InBladeSlot)
{
	btl::ChainAttackGroup& Group = This->Groups[InGroupIndex];

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		const btl::ChainAttackGroupBlade& GroupBlade = Group.Blades[i];

		if (GroupBlade.Id and GroupBlade.Slot != NO_INDEX and GroupBlade.Slot == InBladeSlot)
		{
			return GroupBlade.Recast;
		}
	}

	return 0.0f;
}

float btl::ChainAttackManager::GetCriticalBonus()
{
	if (This->State == State_None)
	{
		return 0.0f;
	}

	return This->CriticalBonus;
}

float btl::ChainAttackManager::GetDamageRate()
{
	if (This->State < State_RoundStart)
	{
		return 1.0f;
	}

	return mm::Math::FNext((This->DamageRate - btl::CHAIN_ATTACK_BASE_DAMAGE_RATE + 100) / 100.0f);
}

float btl::ChainAttackManager::GetBonusRate(GfObjHandle InObjHandle)
{
	if (This->State < State_RoundStart)
	{
		return 0.0f;
	}

	if (IsResult() and This->ResultElapsed >= 0.2f)
	{
		return 0.0f;
	}

	btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle);

	if (Character and not Character->IsDead(false, true))
	{
		return 0.0f;
	}

	float BonusRate = btl::BalanceAccess::GetChainAttackBonusRate();

	if (InObjHandle == This->TargetObjHandle and This->OverkillStartHp != 0)
	{
		float OverkillPct = (mm::Math::FDiv(This->OverkillDamage, This->OverkillStartHp) * 100.0f) + 1.0f;

		BonusRate += (((mm::Math::Log(OverkillPct) / mm::Math::Log(1.02f)) + (OverkillPct / 3.0f)) / 100.0f);
	}

	return mm::Math::FNext(mm::Math::Min(BonusRate, 9.0f));
}

uint32 btl::ChainAttackManager::GetTotalDamage()
{
	return This->TotalDamage;
}

uint32 btl::ChainAttackManager::GetBurstCount()
{
	return This->ElementalBurstCount;
}

uint32 btl::ChainAttackManager::GetOverkillBonus()
{
	return This->OverkillBonus;
}

GfAttribute btl::ChainAttackManager::GetResistantAttribute(uint32 InIndex)
{
	if (InIndex >= This->ResistantAttributeOrder.GetSize())
	{
		return GfAttribute_None;
	}

	return This->ResistantAttributeOrder[InIndex];
}

uint32 btl::ChainAttackManager::GetResistantAttributeIndex(GfAttribute InAttribute)
{
	for (uint32 i = 0; i < This->ResistantAttributeOrder.GetSize(); ++i)
	{
		if (InAttribute == This->ResistantAttributeOrder[i])
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 btl::ChainAttackManager::GetResistantAttributeCount()
{
	return This->ResistantAttributeOrder.GetSize();
}

GfAttributeBitmap btl::ChainAttackManager::GetBurstAttributeBitmap()
{
	return This->BurstAttributeBitmap;
}

GfObjHandle btl::ChainAttackManager::GetTargetObjHandle()
{
	return This->TargetObjHandle;
}

GfObjHandle btl::ChainAttackManager::GetDriverObjHandle(uint32 InIndex)
{
	return GfGameParty::GetHandleDriver(GetGroupIndex(InIndex));
}

GfObjHandle btl::ChainAttackManager::GetBladeObjHandle(uint32 InSlot, uint32 InIndex)
{
	return GfGameParty::GetHandleBlade(GetGroupIndex(InIndex), InSlot);
}

btl::ChainAttackGroup& btl::ChainAttackManager::GetGroup(uint32 InIndex)
{
	return This->Groups[GetGroupIndex(InIndex)];
}

btl::ChainAttackManager::ChainAttackManager()
{
	Reset(State_None);
}

btl::ChainAttackManager::~ChainAttackManager()
{
}
