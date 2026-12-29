#include "BladeChangeManager.h"

#include "ArtsPaletteData.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "DataManager.h"
#include "SpAttackManager.h"
#include "Utility.h"

#include "fw/EffectManager.h"

#include "gf/GfComSound.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfGameObjManager.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMessage.h"
#include "gf/GfMomoManager.h"
#include "gf/GfMountManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjCommon.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSmallComBladeChangeParticle.h"

enum State : uint8
{
	State_Start,
	State_FadeOut,
	State_Leave,
	State_Enter,
	State_EnterWait,
	State_BladeWait,
	State_DriverWait,
	State_EndWait,
	State_ResultSetup,
};

enum HomuraChangeState : uint8
{
	HomuraChangeState_Start,
	HomuraChangeState_IdleWait,
	HomuraChangeState_FadeOut,
	HomuraChangeState_Leave,
	HomuraChangeState_Enter,
	HomuraChangeState_EnterWait,
	HomuraChangeState_BladeWait,
	HomuraChangeState_DriverWait,
	HomuraChangeState_EndWait,
	HomuraChangeState_End,
};

enum ForceHikariState : uint8
{
	ForceHikariState_Start,
	ForceHikariState_Leave,
	ForceHikariState_Enter,
	ForceHikariState_EnterWait,
	ForceHikariState_BladeWait,
	ForceHikariState_EndWait,
	ForceHikariState_End,
};

static bool IsHomuraChangeProc(btl::BladeChangeType InChangeType)
{
	switch (InChangeType)
	{
		case btl::BladeChangeType_Grail:
		case btl::BladeChangeType_AwakeningEndBattle:
		case btl::BladeChangeType_AwakeningEndField:
			return true;
	}

	return false;
}

static bool IsForceHikariProc(btl::BladeChangeType InChangeType)
{
	switch (InChangeType)
	{
		case btl::BladeChangeType_ForceHikari:
		case btl::BladeChangeType_AwakeningEndReset:
			return true;
	}

	return false;
}

void btl::BladeChangeManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = This->Procs.Iter(); Iter; ++Iter)
	{
		btl::BladeChangeProc& Proc = *Iter;
		bool bDone;

		if (IsHomuraChangeProc(Proc.Type))
		{
			bDone = UpdateHomuraChangeProc(Proc, InUpdateInfo.ElapsedGameTime);
		}
		else if (IsForceHikariProc(Proc.Type))
		{
			bDone = UpdateForceHikariProc(Proc, InUpdateInfo.ElapsedGameTime);
		}
		else
		{
			bDone = UpdateProc(Proc, InUpdateInfo.ElapsedGameTime);
		}

		if (bDone)
		{
			Iter.RemoveCurrent();
		}
		else
		{
			UpdateEffect(Proc);
		}
	}
}

bool btl::BladeChangeManager::UpdateProc(btl::BladeChangeProc& InProc, float InDeltaTime)
{
	uint8 PrevState = InProc.State;

	if (InProc.bFinish or not btl::BattleGlobal::IsEnableBattle())
	{
		if (InProc.State < State_EndWait and InProc.bCanInterrupt)
		{
			InProc.State = State_ResultSetup;
		}
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (DriverCharacter)
	{
		if (not InProc.bSkipFade)
		{
			if (not DriverCharacter->IsBattle()
				or DriverCharacter->IsReturnField()
				or DriverCharacter->IsDead()
				or (DriverCharacter->IsPlayer() and btl::ChainAttackManager::IsStartWait()))
			{
				InProc.bSkipFade = true;
			}
		}
	}
	else
	{
		InProc.State = State_ResultSetup;
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (not BladeCharacter)
	{
		InProc.State = State_ResultSetup;
	}

	switch (InProc.State)
	{
		case State_Start:
		{
			DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);
			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);

			BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 0.0f, ml::FrameToTime(8.0f), true);

			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);

			if (InProc.Type == btl::BladeChangeType_Tora)
			{
				InProc.EffectHandle = fw::EffectManager::Get().Create("cmn_006_011");

				BladeCharacter->PlaySe(btl::SeType_CommonSystem, btl::CommonSystemSe_BladeChangeTora, nullptr, false);
			}

			InProc.State = State_FadeOut;

			break;
		}
		case State_FadeOut:
		{
			if (not InProc.bSkipFade
				and DriverCharacter->GetAlphaSetRate(btl::AlphaSetType_Weapon) > 0.0f
				and not btl::ChainAttackManager::IsStartDirectorAfterFadeOut())
			{
				InProc.Elapsed += InDeltaTime;

				if (InProc.Elapsed < 1.0f)
				{
					break;
				}
			}

			InProc.Elapsed = 0.0f;
			InProc.State = State_Leave;

			[[fallthrough]];
		}
		case State_Leave:
		{
			if (BladeCharacter->GetAlphaSetRate(btl::AlphaSetType_Main) > 0.0f and not btl::ChainAttackManager::IsStartDirectorAfterFadeOut())
			{
				InProc.Elapsed += InDeltaTime;

				if (InProc.Elapsed < 1.0f)
				{
					break;
				}
			}

			InProc.Elapsed = 0.0f;

			GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_None);
			GfGameObjManager::SetupLeaveGameObjMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);

			if (btl::GroupData* Group = BladeCharacter->GetGroup())
			{
				if (InProc.bUseCooldown)
				{
					Group->GetBlade().InitializeCoolTime(InProc.CoolRatio);
					Group->GetBlade(InProc.SlotIndex).InitializeCoolTime(0.0f);

					BladeCharacter->AchieveCondition(btl::AchievementType_BladeChange);
				}

				Group->SetBladeChange();
			}

			GfMomoManager::SetNext(InProc.MomoObjHandle);

			if (InProc.SlotIndex == GF_DRIVER_BLADE_SLOT_MOMO)
			{
				GfDataObjAcc(InProc.DriverObjHandle).SetActiveBladeSlot(GfMomoManager::GetHomeBladeSlot(InProc.SlotIndex));
			}
			else
			{
				GfGameUtil::SetActiveBladeSlot(InProc.DriverObjHandle, InProc.SlotIndex);
			}

			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

			GfObjAcc BladeObjAcc(InProc.BladeObjHandle);
			fw::Transform BladeTransform = BladeObjAcc.GetWorldTransform();

			GfGameObjManager::SetupLeaveGameObj(InProc.BladeObjHandle, 0.0f);

			DriverCharacter->GetParameter()->ResetEnhance(false);
			BladeCharacter->GetParameter()->ResetEnhance(false);

			DriverCharacter->GetParameter()->ResetAttackData();
			BladeCharacter->GetParameter()->ResetAttackData();

			if (InProc.MomoObjHandle)
			{
				InProc.BladeObjHandle = InProc.MomoObjHandle;
			}
			else
			{
				InProc.BladeObjHandle = GfMountManager::GetObjHandle(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);
			}

			InProc.NewBladeObjHandle = InProc.BladeObjHandle;

			GfMomoManager::SetCurrent(InProc.BladeObjHandle);

			GfObjUtil::CopyTransformToSetup(InProc.BladeObjHandle, BladeTransform);
			GfGameObjManager::EnterStayObjWithVolumeFade(InProc.BladeObjHandle);
			GfGameObjManager::EnterStayObjMountWithVolumeFade(InProc.BladeObjHandle, GfObjMountSlot_Weapon);

			if (btl::BattleGlobal::IsBattle())
			{
				if (btl::GroupData* Group = BladeCharacter->GetGroup())
				{
					Group->AddBladeChangeCount();
				}
			}

			InProc.bCanInterrupt = false;
			InProc.State = State_Enter;

			break;
		}
		case State_Enter:
		{
			InProc.Elapsed += InDeltaTime;

			BladeCharacter->ResetAlphaAnimation();
			BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 0.0f, 0.0f, true);

			if (BladeCharacter->GetObjId() == GfBladeId_Hanabuster)
			{
				BladeCharacter->InitializeHanaBusterAlpha(false);
			}

			GfGameObjManager::SetupEnterGameObj(InProc.BladeObjHandle, 0.0f);
			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);

			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);

			if (not BladeCharacter->IsBattle())
			{
				GfMsgPcBattleStart BattleStartMsg;

				BattleStartMsg.Condition = GfPcBattleStartCondition_Idle;

				BladeCharacter->GetObj()->ReceiveMessage(BattleStartMsg);
			}

			GfGameObjManager::SetupEnterGameObjMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);

			if (DriverCharacter->IsBattle())
			{
				GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
			}
			else
			{
				GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
			}

			if (not InProc.bSkipFade)
			{
				GfMountManager::SetMountAlpha(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);
			}

			if (GfComSound* SoundComponent = DriverCharacter->GetObj()->GetSoundComponent())
			{
				SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, BladeCharacter->GetParameter()->GetAttribute());
			}

			DriverCharacter->SetWeaponType(GfDataObjAcc(DriverCharacter->GetObjHandle()).GetWeaponTypeId());

			if (btl::GroupData* Group = BladeCharacter->GetGroup())
			{
				Group->SetBladeChange();
			}

			InProc.State = State_EnterWait;

			break;
		}
		case State_EnterWait:
		{
			InProc.Elapsed += InDeltaTime;

			if (BladeCharacter->IsAction(btl::ActionType_Idle))
			{
				BladeCharacter->SetAction(btl::ActionType_BladeChange, true, 1);

				AppearBuff(InProc.Type, DriverCharacter, BladeCharacter);

				InProc.bCanInterrupt = true;
				InProc.State = State_BladeWait;
			}
			else
			{
				if (btl::GroupData* Group = BladeCharacter->GetGroup())
				{
					Group->SetBladeChange();
				}
			}

			break;
		}
		case State_BladeWait:
		{
			InProc.Elapsed += InDeltaTime;

			if (InProc.Elapsed < 0.0f)
			{
				break;
			}

			if (not BladeCharacter->ProgressActionState(btl::ActionType_BladeChange, 2, false))
			{
				break;
			}

			InProc.Elapsed = 0.0f;
			InProc.State = State_DriverWait;

			[[fallthrough]];
		}
		case State_DriverWait:
		{
			if (not InProc.bSkipFade)
			{
				if (not btl::ChainAttackManager::IsProc(true) and DriverCharacter->GetAnimation() != btl::AnimationType_WeaponChangeOut)
				{
					break;
				}

				if (not DriverCharacter->ProgressActionState(btl::ActionType_BladeChange, 1, false))
				{
					break;
				}
			}

			InProc.State = State_EndWait;

			break;
		}
		case State_EndWait:
		{
			if (not InProc.bDriverEnd)
			{
				if (not DriverCharacter->IsAction(btl::ActionType_BladeChange) or DriverCharacter->IsCancelComboEnable())
				{
					DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

					InProc.bDriverEnd = true;
				}
			}

			if (not InProc.bBladeEnd)
			{
				if (not BladeCharacter->IsAction(btl::ActionType_BladeChange))
				{
					BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

					InProc.bBladeEnd = true;
				}
			}

			if (not InProc.bDriverEnd or not InProc.bBladeEnd)
			{
				break;
			}

			InProc.State = State_ResultSetup;
		}
	}

	if (InProc.State != State_ResultSetup)
	{
		return false;
	}

	if (BladeCharacter)
	{
		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_Main));
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 1.0f, ml::FrameToTime(4.0f), true);

		if (PrevState < State_EndWait)
		{
			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);
		}
	}

	if (DriverCharacter)
	{
		DriverCharacter->ResetAlphaRate(DriverCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeChange));
		DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);

		if (not DriverCharacter->IsBattle())
		{
			DriverCharacter->DelayResetWeaponAlpha(0.3f);
		}
	}

	if (BladeCharacter)
	{
		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeChange));
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);
	}

	if (DriverCharacter)
	{
		DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
	}

	if (BladeCharacter)
	{
		BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
	}

	return true;
}

bool btl::BladeChangeManager::UpdateHomuraChangeProc(btl::BladeChangeProc& InProc, float InDeltaTime)
{
	uint8 PrevState = InProc.State;

	if (InProc.bFinish or not btl::BattleGlobal::IsEnableBattle())
	{
		if (InProc.State < HomuraChangeState_EndWait and InProc.bCanInterrupt)
		{
			InProc.State = HomuraChangeState_End;
		}
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (DriverCharacter)
	{
		if (not InProc.bSkipFade)
		{
			if (not DriverCharacter->IsBattle()
				or DriverCharacter->IsReturnField()
				or DriverCharacter->IsDead()
				or (DriverCharacter->IsPlayer() and btl::ChainAttackManager::IsStartWait()))
			{
				InProc.bSkipFade = true;
			}
		}
	}
	else
	{
		InProc.State = HomuraChangeState_End;
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (not BladeCharacter)
	{
		InProc.State = HomuraChangeState_End;
	}

	switch (InProc.State)
	{
		case HomuraChangeState_Start:
		{
			DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);
			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);

			InProc.State = HomuraChangeState_IdleWait;

			break;
		}
		case HomuraChangeState_IdleWait:
		{
			if (not mm::OneOf(BladeCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_PutAwayWeapon, btl::ActionType_Move, btl::ActionType_KizunaMax, btl::ActionType_Support, btl::ActionType_BladeGuard))
			{
				InProc.Elapsed += InDeltaTime;

				if (InProc.Elapsed < 5.0f)
				{
					break;
				}
			}

			BladeCharacter->SetAction(btl::ActionType_BladeChange);

			InProc.State = HomuraChangeState_FadeOut;

			break;
		}
		case HomuraChangeState_FadeOut:
		{
			if (not InProc.bSkipFade
				and DriverCharacter->GetAlphaSetRate(btl::AlphaSetType_Weapon) > 0.0f
				and not btl::ChainAttackManager::IsStartDirectorAfterFadeOut())
			{
				InProc.Elapsed += InDeltaTime;

				if (InProc.Elapsed < 1.0f)
				{
					break;
				}
			}

			InProc.Elapsed = 0.0f;
			InProc.State = HomuraChangeState_Leave;

			[[fallthrough]];
		}
		case HomuraChangeState_Leave:
		{
			if (BladeCharacter->GetAlphaSetRate(btl::AlphaSetType_Main) > 0.0f and not btl::ChainAttackManager::IsStartDirectorAfterFadeOut())
			{
				InProc.Elapsed += InDeltaTime;

				if (InProc.Elapsed < 1.0f)
				{
					break;
				}
			}

			InProc.Elapsed = 0.0f;

			GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_None);
			GfGameObjManager::SetupLeaveGameObjMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);

			GfGameUtil::SetActiveBladeSlot(InProc.DriverObjHandle, InProc.SlotIndex);

			if (btl::GroupData* Group = DriverCharacter->GetGroup())
			{
				Group->SetBladeChange();
			}

			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

			GfObjAcc BladeObjAcc(InProc.BladeObjHandle);
			fw::Transform BladeTransform = BladeObjAcc.GetWorldTransform();

			GfGameObjManager::SetupLeaveGameObj(InProc.BladeObjHandle, 0.0f);

			InProc.NewBladeObjHandle = GfMountManager::GetObjHandle(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);

			GfObjUtil::CopyTransformToSetup(InProc.NewBladeObjHandle, BladeTransform);
			GfGameObjManager::EnterStayObjWithVolumeFade(InProc.NewBladeObjHandle);
			GfGameObjManager::EnterStayObjMountWithVolumeFade(InProc.NewBladeObjHandle, GfObjMountSlot_Weapon);

			DriverCharacter->GetParameter()->ResetEnhance(false);
			BladeCharacter->GetParameter()->ResetEnhance(false);

			DriverCharacter->GetParameter()->ResetAttackData();
			BladeCharacter->GetParameter()->ResetAttackData();

			if (mm::OneOf(InProc.Type, btl::BladeChangeType_AwakeningEndBattle, btl::BladeChangeType_AwakeningEndField))
			{
				btl::BattleGlobal::SetAwakening(false);
			}

			if (InProc.SlotIndex == GF_DRIVER_BLADE_SLOT_PNEUMA)
			{
				DriverCharacter->StartBladeTimer(btl::BladeTimerMode_Awakening);

				btl::BattleGlobal::SetAwakening(true);
				btl::BattleGlobal::SetAwakeningFinished(true);
				btl::BattleGlobal::SetPneuma(true);
			}
			else
			{
				btl::BattleGlobal::SetHikari(InProc.SlotIndex == GF_DRIVER_BLADE_SLOT_HIKARI);
				btl::BattleGlobal::SetPneuma(false);
			}

			InProc.bCanInterrupt = false;
			InProc.State = HomuraChangeState_Enter;

			break;
		}
		case HomuraChangeState_Enter:
		{
			InProc.Elapsed += InDeltaTime;

			if (InProc.SlotIndex == GF_DRIVER_BLADE_SLOT_PNEUMA)
			{
				DriverCharacter->StartBladeTimer(btl::BladeTimerMode_Awakening);
			}

			InProc.BladeObjHandle = GfMountManager::GetObjHandle(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);

			BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

			BladeCharacter->ResetAlphaAnimation();
			BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 0.0f, 0.0f, true);

			GfGameObjManager::SetupEnterGameObj(InProc.BladeObjHandle, 0.0f);
			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);

			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);

			GfMsgPcBattleStart BattleStartMsg;

			BattleStartMsg.Condition = GfPcBattleStartCondition_Idle;

			BladeCharacter->GetObj()->ReceiveMessage(BattleStartMsg);

			GfGameObjManager::SetupEnterGameObjMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);

			if (DriverCharacter->IsBattle())
			{
				GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
			}
			else
			{
				GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
			}

			if (not InProc.bSkipFade)
			{
				GfMountManager::SetMountAlpha(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);
			}

			if (GfComSound* SoundComponent = DriverCharacter->GetObj()->GetSoundComponent())
			{
				SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, BladeCharacter->GetParameter()->GetAttribute());
			}

			DriverCharacter->SetWeaponType(GfDataObjAcc(DriverCharacter->GetObjHandle()).GetWeaponTypeId());

			if (btl::GroupData* Group = DriverCharacter->GetGroup())
			{
				Group->SetBladeChange();
			}

			InProc.State = HomuraChangeState_EnterWait;

			break;
		}
		case HomuraChangeState_EnterWait:
		{
			InProc.Elapsed += InDeltaTime;

			if (InProc.SlotIndex == GF_DRIVER_BLADE_SLOT_PNEUMA)
			{
				DriverCharacter->StartBladeTimer(btl::BladeTimerMode_Awakening);
			}

			if (BladeCharacter->IsAction(btl::ActionType_Idle))
			{
				BladeCharacter->SetAction(btl::ActionType_BladeChange, true, 1);

				if (InProc.SlotIndex == GF_DRIVER_BLADE_SLOT_PNEUMA)
				{
					AppearBuff(InProc.Type, DriverCharacter, BladeCharacter);

					DriverCharacter->GetArtsPalette().AddArtsRecast(1.0f, true, NO_INDEX);

					for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
					{
						BladeCharacter->GetArtsPalette().GetSlot(i).AddRecast(1.0f, true);
					}

					DriverCharacter->HealHpRate(1.0f, btl::DirectDamageType_Hp, BladeCharacter);

					btl::CharacterManager::ForEachCharacter(
						DriverCharacter->GetObjHandle(),
						btl::CharacterListMode_Friend,
						btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
						[&](btl::Character* IterCharacter)
					{
						IterCharacter->GetElementalCombo().ResetElement();

						return false;
					});

					DriverCharacter->StartBladeTimer(btl::BladeTimerMode_Awakening);

					btl::BattleGlobal::SetAwakening(true);
					btl::BattleGlobal::SetAwakeningFinished(true);
				}

				InProc.bCanInterrupt = true;
				InProc.State = HomuraChangeState_BladeWait;
			}
			else
			{
				if (btl::GroupData* Group = DriverCharacter->GetGroup())
				{
					Group->SetBladeChange();
				}
			}

			break;
		}
		case HomuraChangeState_BladeWait:
		{
			InProc.Elapsed += InDeltaTime;

			if (InProc.Elapsed < 0.0f)
			{
				break;
			}

			if (not BladeCharacter->ProgressActionState(btl::ActionType_BladeChange, 2, false))
			{
				break;
			}

			InProc.Elapsed = 0.0f;
			InProc.State = HomuraChangeState_DriverWait;

			[[fallthrough]];
		}
		case HomuraChangeState_DriverWait:
		{
			if (not InProc.bSkipFade)
			{
				if (DriverCharacter->GetAnimation() != btl::AnimationType_WeaponChangeOut)
				{
					break;
				}

				if (not DriverCharacter->ProgressActionState(btl::ActionType_BladeChange, 1, false))
				{
					break;
				}
			}

			InProc.State = HomuraChangeState_EndWait;

			break;
		}
		case HomuraChangeState_EndWait:
		{
			if (not InProc.bDriverEnd)
			{
				if (not DriverCharacter->IsAction(btl::ActionType_BladeChange) or DriverCharacter->IsCancelComboEnable())
				{
					DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

					InProc.bDriverEnd = true;
				}
			}

			if (not InProc.bBladeEnd)
			{
				if (not BladeCharacter->IsAction(btl::ActionType_BladeChange))
				{
					BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

					InProc.bBladeEnd = true;
				}
			}

			if (not InProc.bDriverEnd or not InProc.bBladeEnd)
			{
				break;
			}

			InProc.State = HomuraChangeState_End;
		}
	}

	if (InProc.State != HomuraChangeState_End)
	{
		return false;
	}

	if (BladeCharacter)
	{
		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_Main));
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 1.0f, ml::FrameToTime(4.0f), true);

		if (PrevState < HomuraChangeState_EndWait)
		{
			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);
		}
	}

	if (DriverCharacter)
	{
		DriverCharacter->ResetAlphaRate(DriverCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeChange));
		DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);

		if (not DriverCharacter->IsBattle())
		{
			DriverCharacter->DelayResetWeaponAlpha(0.3f);
		}
	}

	if (BladeCharacter)
	{
		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeChange));
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);
	}

	if (DriverCharacter)
	{
		DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
	}

	if (BladeCharacter)
	{
		BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
	}

	return true;
}

bool btl::BladeChangeManager::UpdateForceHikariProc(btl::BladeChangeProc& InProc, float InDeltaTime)
{
	uint8 PrevState = InProc.State;

	if (InProc.bFinish or not btl::BattleGlobal::IsEnableBattle())
	{
		if (InProc.State < ForceHikariState_EndWait and InProc.bCanInterrupt)
		{
			InProc.State = ForceHikariState_End;
		}
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (DriverCharacter)
	{
		if (not InProc.bSkipFade)
		{
			if (not DriverCharacter->IsBattle()
				or DriverCharacter->IsReturnField()
				or DriverCharacter->IsDead()
				or (DriverCharacter->IsPlayer() and btl::ChainAttackManager::IsStartWait()))
			{
				InProc.bSkipFade = true;
			}
		}
	}
	else
	{
		InProc.bSkipFade = true;

		if (InProc.DriverObjHandle)
		{
			InProc.State = ForceHikariState_End;
		}
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (not BladeCharacter)
	{
		InProc.State = ForceHikariState_End;
	}

	switch (InProc.State)
	{
		case ForceHikariState_Start:
		{
			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);
			BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 0.0f, ml::FrameToTime(6.0f), true);

			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);

			InProc.State = ForceHikariState_Leave;

			break;
		}
		case ForceHikariState_Leave:
		{
			if (BladeCharacter->GetAlphaSetRate(btl::AlphaSetType_Main) > 0.0f and not btl::ChainAttackManager::IsStartDirectorAfterFadeOut())
			{
				InProc.Elapsed += InDeltaTime;

				if (InProc.Elapsed < 1.0f)
				{
					break;
				}
			}

			InProc.Elapsed = 0.0f;

			GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_None);
			GfGameObjManager::SetupLeaveGameObjMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);

			GfGameUtil::SetActiveBladeSlot(InProc.DriverObjHandle, InProc.SlotIndex);

			if (btl::GroupData* Group = DriverCharacter->GetGroup())
			{
				Group->SetBladeChange();
			}

			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);

			GfObjAcc BladeObjAcc(InProc.BladeObjHandle);
			fw::Transform BladeTransform = BladeObjAcc.GetWorldTransform();

			GfGameObjManager::SetupLeaveGameObj(InProc.BladeObjHandle, 0.0f);

			InProc.NewBladeObjHandle = GfMountManager::GetObjHandle(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);

			GfObjUtil::CopyTransformToSetup(InProc.NewBladeObjHandle, BladeTransform);
			GfGameObjManager::EnterStayObjWithVolumeFade(InProc.NewBladeObjHandle);
			GfGameObjManager::EnterStayObjMountWithVolumeFade(InProc.NewBladeObjHandle, GfObjMountSlot_Weapon);

			DriverCharacter->GetParameter()->ResetEnhance(false);
			BladeCharacter->GetParameter()->ResetEnhance(false);

			DriverCharacter->GetParameter()->ResetAttackData();
			BladeCharacter->GetParameter()->ResetAttackData();

			InProc.bCanInterrupt = false;
			InProc.State = ForceHikariState_Enter;

			break;
		}
		case ForceHikariState_Enter:
		{
			InProc.BladeObjHandle = GfMountManager::GetObjHandle(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Blade);

			BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

			BladeCharacter->ResetAlphaAnimation();
			BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 0.0f, 0.0f, true);

			GfGameObjManager::SetupEnterGameObj(InProc.BladeObjHandle, 0.0f);
			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);

			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, true);

			GfMsgPcBattleStart BattleStartMsg;

			BattleStartMsg.Condition = GfPcBattleStartCondition_Idle;

			BladeCharacter->GetObj()->ReceiveMessage(BattleStartMsg);

			GfGameObjManager::SetupEnterGameObjMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);

			if (DriverCharacter->IsBattle())
			{
				GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
			}
			else
			{
				GfMountManager::ExecMount(InProc.DriverObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
			}

			if (not InProc.bSkipFade)
			{
				GfMountManager::SetMountAlpha(InProc.DriverObjHandle, GfObjMountSlot_Weapon, 0.0f);
			}

			if (GfComSound* SoundComponent = DriverCharacter->GetObj()->GetSoundComponent())
			{
				SoundComponent->SetVariable(GF_SOUND_VARIABLE_ATTRIBUTE, BladeCharacter->GetParameter()->GetAttribute());
			}

			if (btl::GroupData* Group = DriverCharacter->GetGroup())
			{
				Group->SetBladeChange();
			}

			InProc.State = ForceHikariState_EnterWait;

			break;
		}
		case ForceHikariState_EnterWait:
		{
			if (BladeCharacter->IsAction(btl::ActionType_Idle))
			{
				BladeCharacter->SetAction(btl::ActionType_BladeChange, true, 1);
				DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 0.0f, 0.0f, false);

				GfObjUtil::ResetWeaponMotion(InProc.DriverObjHandle);

				AppearBuff(InProc.Type, DriverCharacter, BladeCharacter);

				InProc.bCanInterrupt = true;
				InProc.State = ForceHikariState_BladeWait;
			}
			else
			{
				if (btl::GroupData* Group = DriverCharacter->GetGroup())
				{
					Group->SetBladeChange();
				}
			}

			break;
		}
		case ForceHikariState_BladeWait:
		{
			if (not BladeCharacter->ProgressActionState(btl::ActionType_BladeChange, 2, false))
			{
				break;
			}

			DriverCharacter->StartBladeTimer(btl::BladeTimerMode_ForceHikariStay);
			DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(6.0f), false);

			InProc.State = ForceHikariState_EndWait;

			break;
		}
		case ForceHikariState_EndWait:
		{
			if (BladeCharacter->IsAction(btl::ActionType_BladeChange))
			{
				break;
			}

			InProc.bBladeEnd = true;
			InProc.State = ForceHikariState_End;
		}
	}

	if (InProc.State != ForceHikariState_End)
	{
		return false;
	}

	if (DriverCharacter)
	{
		DriverCharacter->ResetAlphaRate(DriverCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeChange));
		DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);

		if (not DriverCharacter->IsBattle())
		{
			DriverCharacter->DelayResetWeaponAlpha(0.3f);
		}
	}

	if (BladeCharacter)
	{
		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_Main));
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_Main, 1.0f, ml::FrameToTime(4.0f), true);

		if (PrevState < ForceHikariState_EndWait)
		{
			GfSmallComBladeChangeParticle::Create(InProc.BladeObjHandle, 0.5f);
		}

		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeChange));
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeChange, 1.0f, ml::FrameToTime(4.0f), false);
		BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeChange, false);
	}

	return true;
}

void btl::BladeChangeManager::UpdateEffect(btl::BladeChangeProc& InProc)
{
	if (InProc.EffectHandle)
	{
		if (fw::EffectManager::Get().IsAlive(InProc.EffectHandle))
		{
			mm::Vec3 Position;

			if (btl::Utility::GetObjectPosition(InProc.BladeObjHandle, Position))
			{
				fw::EffectManager::Get().SetPosition(InProc.EffectHandle, Position);
			}
		}
		else
		{
			InProc.EffectHandle = fw::EffectHandle();
		}
	}
}

void btl::BladeChangeManager::AppearBuff(btl::BladeChangeType InChangeType, btl::Character* InDriverCharacter, btl::Character* InBladeCharacter)
{
	if (InChangeType == btl::BladeChangeType_ForceHikari)
	{
		btl::CharacterManager::ForEachCharacter(
			InDriverCharacter->GetObjHandle(),
			btl::CharacterListMode_Friend,
			btl::CharacterListSkipFlag_NotBattle | btl::CharacterListSkipFlag_Dead | btl::CharacterListSkipFlag_Backward,
			[&](btl::Character* IterCharacter)
		{
			mm::Vec3 BuffPosition = IterCharacter->GetCenterPosition();

			IterCharacter->SetBuff(btl::BuffType_AbsorbDamage, btl::CharacterHandle(), &BuffPosition, 1.0f, 1.0f);

			return false;
		});
	}
	else if (not btl::ChainAttackManager::IsProc(true))
	{
		InBladeCharacter->SatisfyEnhanceCondition(btl::EnhanceType_BladeChangePartyHeal);
		InBladeCharacter->SatisfyEnhanceCondition(btl::EnhanceType_BladeChangeComboBufferTimeAdd);

		btl::EnhanceEffect EnhanceEffect;

		if (InBladeCharacter->SatisfyEnhanceCondition(EnhanceEffect, btl::EnhanceType_BladeChangeAppearDamage) and EnhanceEffect.Rate > 0.0f)
		{
			btl::ArtsSlotData ArtsSlot;

			ArtsSlot.Initialize(EnhanceEffect.Value, 0, 1.0f);
			ArtsSlot.SetCharacter(InBladeCharacter->GetHandle());
			ArtsSlot.SetDataType(btl::ArtsDataType_Blade);
			ArtsSlot.SetBaseLevel(mm::Math::Trunc(EnhanceEffect.Rate));
			ArtsSlot.SetLevel(mm::Math::Trunc(EnhanceEffect.Rate));

			GfObjHandle TargetObjHandle = InDriverCharacter->GetAttackTargetObjHandle();

			if (not TargetObjHandle)
			{
				TargetObjHandle = InDriverCharacter->GetTargetObjHandle();
			}

			InBladeCharacter->AttackProc(ArtsSlot, ArtsSlot.GetArtsData(), 0, TargetObjHandle, btl::AttackHandle(), nullptr, nullptr, true);
		}
	}
}

bool btl::BladeChangeManager::IsRegister(GfObjHandle InObjHandle)
{
	for (btl::BladeChangeProc& Proc : This->Procs)
	{
		if (Proc.DriverObjHandle == InObjHandle and not Proc.bDriverEnd)
		{
			return true;
		}

		if (Proc.BladeObjHandle == InObjHandle)
		{
			return true;
		}

		if (Proc.NewBladeObjHandle == InObjHandle and not Proc.bBladeEnd)
		{
			return true;
		}
	}

	return false;
}

bool btl::BladeChangeManager::IsReceiveLater(GfObjHandle InObjHandle)
{
	if (btl::BladeChangeProc* Proc = FindProc(InObjHandle))
	{
		if (IsHomuraChangeProc(Proc->Type))
		{
			return Proc->State >= HomuraChangeState_EndWait;
		}
		else if (IsForceHikariProc(Proc->Type))
		{
			return false;
		}
		else
		{
			return Proc->State >= State_EndWait;
		}
	}

	return false;
}

bool btl::BladeChangeManager::StartBladeChange(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle, uint32 InSlotIndex, btl::BladeChangeType InType, bool bInUseCooldown, GfObjHandle InMomoObjHandle)
{
	bool bForcedGrailReturn = false;

	switch (InType)
	{
		case btl::BladeChangeType_AwakeningEndBattle:
		case btl::BladeChangeType_AwakeningEndField:
		case btl::BladeChangeType_AwakeningEndReset:
			bForcedGrailReturn = true;
			break;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InDriverObjHandle);

	if (not bForcedGrailReturn)
	{
		if (not btl::BattleGlobal::IsEnableBattle())
		{
			return false;
		}

		if (not DriverCharacter
			or not DriverCharacter->IsBattle()
			or DriverCharacter->IsReturnField())
		{
			return false;
		}
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InBladeObjHandle);

	if (not BladeCharacter)
	{
		return false;
	}

	if (not BladeCharacter->IsBattle())
	{
		return false;
	}

	if (BladeCharacter->IsReturnField())
	{
		return false;
	}

	if (btl::Utility::IsDummyBlade(BladeCharacter->GetObjHandle()))
	{
		return false;
	}

	if (BladeCharacter->GetObjId() == GfBladeId_Pneuma)
	{
		btl::BattleGlobal::SetAwakening(false);
	}

	if (FindProc(InDriverObjHandle))
	{
		return false;
	}

	if (FindProc(InBladeObjHandle))
	{
		return false;
	}

	if (btl::BladeArtsManager::IsRegister(InDriverObjHandle))
	{
		return false;
	}

	if (btl::BladeArtsManager::IsRegister(InBladeObjHandle))
	{
		return false;
	}

	if (btl::SpAttackManager::IsRegister(InDriverObjHandle))
	{
		return false;
	}

	if (btl::SpAttackManager::IsRegister(InBladeObjHandle))
	{
		return false;
	}

	if (This->Procs.IsFull())
	{
		return false;
	}

	if (InSlotIndex == GF_DRIVER_BLADE_SLOT_PNEUMA)
	{
		float RequiredPartyGauge = btl::BattleGlobal::GetDifficultyAwakeningPartyGauge();

		if (RequiredPartyGauge > 0.0f)
		{
			if (btl::DataManager::GetPartyGauge() < RequiredPartyGauge)
			{
				return false;
			}

			btl::DataManager::AddPartyGauge(-RequiredPartyGauge);
		}
	}

	btl::BladeChangeProc& Proc = This->Procs.Add();

	Proc.DriverObjHandle = InDriverObjHandle;
	Proc.BladeObjHandle = InBladeObjHandle;
	Proc.MomoObjHandle = InMomoObjHandle;
	Proc.SlotIndex = InSlotIndex;
	Proc.BladeId = BladeCharacter->GetObjId();
	Proc.Type = InType;
	Proc.bCanInterrupt = not bForcedGrailReturn;
	Proc.CoolRatio = BladeCharacter->SatisfyEnhanceCondition(btl::EnhanceType_BladeChangeReadyArtsCoolDown);
	Proc.bUseCooldown = bInUseCooldown and not btl::ChainAttackManager::IsProc(true);

	if (bForcedGrailReturn)
	{
		if (DriverCharacter)
		{
			DriverCharacter->EndBladeTimer(btl::BladeTimerMode_Awakening);
		}

		btl::BattleGlobal::SetPneuma(false);
	}

	return true;
}

void btl::BladeChangeManager::FinishBladeChange(GfObjHandle InObjHandle)
{
	if (btl::BladeChangeProc* Proc = FindProc(InObjHandle))
	{
		Proc->bFinish = true;
	}
}

btl::BladeChangeProc* btl::BladeChangeManager::FindProc(GfObjHandle InObjHandle)
{
	for (btl::BladeChangeProc& Proc : This->Procs)
	{
		if (Proc.DriverObjHandle == InObjHandle or Proc.BladeObjHandle == InObjHandle)
		{
			return &Proc;
		}
	}

	return nullptr;
}

bool btl::BladeChangeManager::IsDisableCancel(GfObjHandle InObjHandle)
{
	if (InObjHandle)
	{
		if (const btl::BladeChangeProc* Proc = FindProc(InObjHandle))
		{
			return not Proc->bCanInterrupt;
		}
	}
	else
	{
		for (const btl::BladeChangeProc& Proc : This->Procs)
		{
			if (not Proc.bCanInterrupt)
			{
				return true;
			}
		}
	}

	return false;
}

bool btl::BladeChangeManager::IsEnableFieldDead(GfObjHandle InObjHandle)
{
	if (IsRegister(InObjHandle))
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(InObjHandle))
		{
			if (Character->IsBlade())
			{
				return false;
			}
		}
	}

	return true;
}

bool btl::BladeChangeManager::IsProcPneuma()
{
	for (const btl::BladeChangeProc& Proc : This->Procs)
	{
		if (Proc.Type == btl::BladeChangeType_Grail and Proc.SlotIndex == GF_DRIVER_BLADE_SLOT_PNEUMA and not Proc.bBladeEnd)
		{
			return true;
		}
	}

	return false;
}

bool btl::BladeChangeManager::IsProcPneumaEnd()
{
	for (const btl::BladeChangeProc& Proc : This->Procs)
	{
		if (mm::OneOf(Proc.Type, btl::BladeChangeType_AwakeningEndBattle, btl::BladeChangeType_AwakeningEndField, btl::BladeChangeType_AwakeningEndReset)
			and not Proc.bCanInterrupt)
		{
			return true;
		}
	}

	return false;
}

btl::BladeChangeType btl::BladeChangeManager::GetBladeChangeType(GfObjHandle InObjHandle)
{
	if (const btl::BladeChangeProc* Proc = FindProc(InObjHandle))
	{
		return Proc->Type;
	}

	return btl::BladeChangeType_INVALID;
}

uint32 btl::BladeChangeManager::GetBladeChangeSlot(GfObjHandle InObjHandle)
{
	if (const btl::BladeChangeProc* Proc = FindProc(InObjHandle))
	{
		return Proc->SlotIndex;
	}

	return NO_INDEX;
}

uint32 btl::BladeChangeManager::GetBladeId(GfObjHandle InObjHandle)
{
	if (const btl::BladeChangeProc* Proc = FindProc(InObjHandle))
	{
		return Proc->BladeId;
	}

	return 0;
}

btl::BladeChangeManager::BladeChangeManager()
{
}

btl::BladeChangeManager::~BladeChangeManager()
{
}
