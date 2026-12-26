#include "BladeArtsManager.h"

#include "BattleGlobal.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "GroupData.h"
#include "SpAttackManager.h"
#include "Utility.h"

#include "gf/GfObjUtil.h"
#include "gf/GfSmallComMount.h"

enum State : uint8
{
	State_Start,
	State_Action,
	State_DriverWait,
	State_BladeWait,
	State_Attack,
	State_Return,
	State_Interrupt,
	State_ResultSetup,
};

void btl::BladeArtsManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = This->Procs.Iter(); Iter; ++Iter)
	{
		if (UpdateProc(*Iter))
		{
			Iter.RemoveCurrent();
		}
	}
}

bool btl::BladeArtsManager::UpdateProc(btl::BladeArtsProc& InProc)
{
	if (InProc.State < State_Return and not btl::BattleGlobal::IsEnableBattle())
	{
		InProc.State = State_Return;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (InProc.State < State_Return)
	{
		if (not DriverCharacter
			or not DriverCharacter->IsBattle()
			or DriverCharacter->IsReturnField()
			or DriverCharacter->IsDead()
			or (DriverCharacter->IsPlayer() and btl::ChainAttackManager::IsStartWait()))
		{
			if (not btl::BattleGlobal::IsElementalComboDirector() or btl::DataManager::GetPermitGroupIndex() != DriverCharacter->GetGroupIndex())
			{
				InProc.State = State_Return;
			}
		}
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (InProc.State < State_Return)
	{
		if (not BladeCharacter
			or not BladeCharacter->IsBattle()
			or BladeCharacter->IsReturnField()
			or BladeCharacter->IsDead())
		{
			InProc.State = State_Return;
		}
	}

	bool bDummyDriver = btl::Utility::IsDummyDriver(InProc.DriverObjHandle);

	switch (InProc.State)
	{
		case State_Start:
		{
			DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeArts, true);
			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeArts, true);

			InProc.State = State_Action;

			break;
		}
		case State_Action:
		{
			if (bDummyDriver)
			{
				GfSmallComMount::Create(InProc.BladeObjHandle, GfObjMountType_Blade);

				InProc.State = State_BladeWait;

				break;
			}

			if (not btl::ChainAttackManager::IsProc(true) or btl::ChainAttackManager::IsFullBurst())
			{
				if (not mm::OneOf(DriverCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts, btl::ActionType_BladeChange))
				{
					if (not DriverCharacter->IsPlayer())
					{
						break;
					}

					if (DriverCharacter->IsAction(btl::ActionType_Repelled))
					{
						break;
					}

					if (DriverCharacter->IsAction(btl::ActionType_Rescue))
					{
						break;
					}

					if (DriverCharacter->GetReactionType() != btl::ReactionType_None)
					{
						break;
					}

					if (not DriverCharacter->IsEnableArtsHeight(false))
					{
						break;
					}

					btl::GroupData* DriverGroup = DriverCharacter->GetGroup();

					if (not DriverGroup->IsNeedArtsPermit() or not DriverGroup->IsArtsPermit())
					{
						break;
					}
				}
			}

			DriverCharacter->SetAction(btl::ActionType_BladeArts, false, InProc.SlotIndex, InProc.bChainAttackBladeChange ? -1.0f : 0.0f);

			InProc.State = State_DriverWait;

			break;
		}
		case State_DriverWait:
		{
			break;
		}
		case State_BladeWait:
		{
			if (not mm::OneOf(BladeCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_KizunaMax, btl::ActionType_Support, btl::ActionType_BladeGuard))
			{
				break;
			}

			BladeCharacter->SetAction(btl::ActionType_BladeArts, false, InProc.SlotIndex, 0.0f);

			InProc.State = State_Attack;

			break;
		}
		case State_Attack:
		{
			if (BladeCharacter->IsAction(btl::ActionType_BladeArts))
			{
				if (BladeCharacter->GetActionState() < 100)
				{
					break;
				}
			}

			if (bDummyDriver)
			{
				InProc.State = State_ResultSetup;
			}
			else if (DriverCharacter->GetBladeActionType() != btl::BladeActionType_Arts or DriverCharacter->ProgressActionState(btl::ActionType_BladeArts, 1, false))
			{
				InProc.State = State_Return;
			}
			else
			{
				InProc.State = State_Interrupt;
			}

			break;
		}
		case State_Return:
		{
			if (DriverCharacter)
			{
				if (DriverCharacter->IsAction(btl::ActionType_BladeArts))
				{
					DriverCharacter->ProgressActionState(btl::ActionType_BladeArts, 1, false);

					break;
				}
			}

			if (BladeCharacter)
			{
				if (BladeCharacter->IsAction(btl::ActionType_BladeArts))
				{
					break;
				}
			}

			InProc.State = State_ResultSetup;

			break;
		}
		case State_Interrupt:
		{
			if (DriverCharacter->GetBladeActionType() != btl::BladeActionType_Arts or DriverCharacter->ProgressActionState(btl::ActionType_BladeArts, 1, false))
			{
				InProc.State = State_Return;
			}

			break;
		}
	}

	if (InProc.State != State_ResultSetup)
	{
		return false;
	}

	if (DriverCharacter)
	{
		DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeArts, false);
	}

	if (BladeCharacter)
	{
		BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_BladeArts, false);
	}

	if (DriverCharacter)
	{
		if (not DriverCharacter->IsBattle())
		{
			GfSmallComMount::Create(DriverCharacter->GetObjHandle(), GfObjMountType_In);
		}
		else if (not DriverCharacter->IsWeaponMount() and DriverCharacter->GetDriverType() != GfDriverType_Monster)
		{
			GfSmallComMount::Create(DriverCharacter->GetObjHandle(), GfObjMountType_Out);
		}

		DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(4.0f), false);
		DriverCharacter->ResetAlphaRate(DriverCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeArts));
	}

	if (BladeCharacter)
	{
		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponBladeArts, 1.0f, ml::FrameToTime(4.0f), false);
		BladeCharacter->ResetAlphaRate(BladeCharacter->GetAlphaSetType(btl::AlphaType_WeaponBladeArts));
	}

	if (InProc.ButtonChallengeHandle)
	{
		btl::ButtonChallenge::Cancel(InProc.ButtonChallengeHandle);

		InProc.ButtonChallengeHandle = btl::ButtonChallengeHandle();
	}

	return true;
}

void btl::BladeArtsManager::NotifyMapChange()
{
	This->Procs.Clear();
}

bool btl::BladeArtsManager::Register(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle, GfObjHandle InTargetObjHandle, uint32 InSlotIndex, bool bInChainAttack, bool bInChainAttackBladeChange)
{
	if (not bInChainAttackBladeChange and not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (not GfObjUtil::IsValid(InDriverObjHandle))
	{
		return false;
	}

	if (not GfObjUtil::IsValid(InBladeObjHandle))
	{
		return false;
	}

	if (not GfObjUtil::IsValid(InTargetObjHandle))
	{
		return false;
	}

	if (FindProc(InDriverObjHandle))
	{
		return false;
	}

	if (FindProc(InBladeObjHandle))
	{
		return false;
	}

	if (not bInChainAttackBladeChange)
	{
		if ((btl::BladeChangeManager::IsRegister(InDriverObjHandle) or btl::BladeChangeManager::IsRegister(InBladeObjHandle))
			and not btl::CharacterManager::GetCharacter(InDriverObjHandle)->IsCancelComboEnable())
		{
			return false;
		}
	}

	if (btl::SpAttackManager::IsRegister(InDriverObjHandle))
	{
		return false;
	}

	if (btl::SpAttackManager::IsRegister(InBladeObjHandle))
	{
		return false;
	}

	InSlotIndex = btl::CharacterManager::GetCharacter(InBladeObjHandle)->IsActBladeArts(InSlotIndex, bInChainAttack);

	if (InSlotIndex == NO_INDEX)
	{
		return false;
	}

	if (This->Procs.IsFull())
	{
		return false;
	}

	btl::BladeArtsProc& Proc = This->Procs.Add();

	Proc.DriverObjHandle = InDriverObjHandle;
	Proc.BladeObjHandle = InBladeObjHandle;
	Proc.TargetObjHandle = InTargetObjHandle;
	Proc.State = State_Start;
	Proc.SlotIndex = InSlotIndex;
	Proc.ButtonChallengeHandle = btl::ButtonChallengeHandle();
	Proc.bChainAttackBladeChange = bInChainAttackBladeChange;

	return true;
}

bool btl::BladeArtsManager::NotifyProgress(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		if (Proc->State == State_DriverWait)
		{
			Proc->State = State_BladeWait;
		}
		else
		{
			Proc->State = State_Interrupt;
		}
	}

	return true;
}

void btl::BladeArtsManager::FinishBladeArts(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		Proc->State = State_ResultSetup;
	}
}

void btl::BladeArtsManager::StartButtonChallenge(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(Proc->DriverObjHandle);

		if (not DriverCharacter
			or not DriverCharacter->IsBattle()
			or DriverCharacter->IsReturnField()
			or DriverCharacter->IsDead())
		{
			return;
		}

		btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(Proc->BladeObjHandle);

		if (not BladeCharacter
			or not BladeCharacter->IsBattle()
			or BladeCharacter->IsReturnField())
		{
			return;
		}

		const btl::ArtsData& ArtsData = BladeCharacter->GetArtsSlotData(Proc->SlotIndex);

		if (uint32 ChallengeId = ArtsData.GetBladeButtonChallengeId())
		{
			btl::ButtonChallengeParams Params;

			Params.Type = btl::ButtonChallengeType_Arts;
			Params.Id = ChallengeId;
			Params.Mode = ArtsData.GetBladeButtonChallengeMode();
			Params.ArtsType = ArtsData.GetArtsType();
			Params.bWeaponJustDistance = DriverCharacter->IsWeaponJustDistance();
			Params.CharacterHandle = DriverCharacter->GetHandle();
			Params.TargetCharacterHandle = btl::CharacterManager::GetCharacterHandle(DriverCharacter->GetAttackTargetObjHandle());

			if (DriverCharacter->GetGroup()->IsNeedArtsPermit() and DriverCharacter->GetGroup()->IsArtsPermit())
			{
				Params.Priority = 1;
			}

			Proc->ButtonChallengeHandle = btl::ButtonChallenge::Start(Params);
		}
	}
}

btl::BladeArtsProc* btl::BladeArtsManager::FindProc(GfObjHandle InObjHandle)
{
	for (btl::BladeArtsProc& Proc : This->Procs)
	{
		if (Proc.DriverObjHandle == InObjHandle or Proc.BladeObjHandle == InObjHandle)
		{
			return &Proc;
		}
	}

	return nullptr;
}

GfObjHandle btl::BladeArtsManager::GetTargetObjHandle(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		return Proc->TargetObjHandle;
	}

	return GfObjHandle();
}

btl::ButtonChallengeHandle btl::BladeArtsManager::GetButtonChallengeHandle(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		return Proc->ButtonChallengeHandle;
	}

	return btl::ButtonChallengeHandle();
}

bool btl::BladeArtsManager::IsProc()
{
	return not This->Procs.IsEmpty();
}

bool btl::BladeArtsManager::IsRegister(GfObjHandle InObjHandle)
{
	return FindProc(InObjHandle) != nullptr;
}

bool btl::BladeArtsManager::IsBladeStart(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		return Proc->State >= State_Attack;
	}

	return false;
}

bool btl::BladeArtsManager::IsBladeAttack(GfObjHandle InObjHandle)
{
	if (btl::BladeArtsProc* Proc = FindProc(InObjHandle))
	{
		return Proc->State == State_Attack;
	}

	return false;
}

btl::BladeArtsManager::BladeArtsManager()
{
}

btl::BladeArtsManager::~BladeArtsManager()
{
}
