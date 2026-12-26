#include "GfEventModelBlade.h"

#include "GfAppendHandles.h"
#include "GfComPackAnim.h"
#include "GfDataBlade.h"
#include "GfGameEvent.h"
#include "GfGameUtil.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupBlade.h"
#include "GfObjUtil.h"

GfEventModelBlade* GfEventModelBlade::Create(GfObjParamsBlade& InParams)
{
	if (InParams.Id == GfBladeId_Suzaku and GfGameEvent::GetPlayEventId() == 19002)
	{
		InParams.WeaponItemId = GfDataBlade::GetDefaultWeaponId(InParams.Id);
	}

	return mm::New<GfEventModelBlade>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelBlade::GfEventModelBlade(GfObjParamsBlade& InParams)
	: GfEventModel(GfEventModelType_Blade, InParams.Id)
	, StateMachine(GfMem_Program)
{
	if (IsChangeLayerUI())
	{
		InParams.Layer = ChangeLayerUI(InParams.Layer);
	}

	if (InParams.Id == GfBladeId_Hanabuster)
	{
		InParams.bVolumeFadeControl = true;
	}

	ObjHandle = GfObjFactory::CreateBlade(InParams);

	StateMachine.BeginSetup(this, GfEventModelBladeState_COUNT);
	StateMachine.AddState<StateFieldIdle>(GfEventModelBladeState_FieldIdle);
	StateMachine.AddState<StateBattleIdle>(GfEventModelBladeState_BattleIdle);
	StateMachine.AddState<StateBattleStart>(GfEventModelBladeState_BattleStart);
	StateMachine.AddState<StateBattleEnd>(GfEventModelBladeState_BattleEnd);
	StateMachine.EndSetup();
	StateMachine.SetState(GfEventModelBladeState_FieldIdle);
}

GfEventModelBlade::~GfEventModelBlade()
{
}

void GfEventModelBlade::Update(const fw::UpdateInfo& InUpdateInfo)
{
	StateMachine.Update(InUpdateInfo);
}

void GfEventModelBlade::SetDispWeapon(bool bInDisp)
{
	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		GfObjAcc ObjAcc(AppendHandles->GetObjHandle(i));

		ObjAcc.SetDisp(GfObjDispFlag_Game, bInDisp);
	}
}

void GfEventModelBlade::SetDispWeapon(uint8 InHand, bool bInDisp)
{
	if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(InHand))
	{
		GfObjAcc ObjAcc(WeaponObjHandle);

		ObjAcc.SetDisp(GfObjDispFlag_Game, bInDisp);
	}
}

void GfEventModelBlade::PlayWeaponAnim(uint8 InHand, const char* InName)
{
	if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(InHand))
	{
		if (GfObj* WeaponObj = GfObjUtil::GetObj(WeaponObjHandle))
		{
			if (GfComPackAnim* PackAnimComponent = WeaponObj->GetPackAnimComponent())
			{
				PackAnimComponent->Play(InName);
			}
		}
	}
}

GfObjHandle GfEventModelBlade::GetWeaponObjHandle(uint8 InHand)
{
	return GfMountManager::GetWeaponObjHandle(ObjHandle, InHand);
}

void GfEventModelBlade::SetWeaponBattleCommand()
{
	StateMachine.SetState(GfEventModelBladeState_BattleStart);
}

void GfEventModelBlade::SetWeaponFieldCommand()
{
	StateMachine.SetState(GfEventModelBladeState_BattleEnd);
}

void GfEventModelBlade::SetWeaponBattleState()
{
	SetWeaponBattleMount();

	mm::Str32 IdleState = GfGameUtil::MakeStateIdle(ObjHandle, true);

	SetAnimState(IdleState);
}

void GfEventModelBlade::SetWeaponFieldState()
{
	SetWeaponFieldMount();

	mm::Str32 IdleState = GfGameUtil::MakeStateIdle(ObjHandle, false);

	SetAnimState(IdleState);
}

void GfEventModelBlade::SetWeaponBattleMount()
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
}

void GfEventModelBlade::SetWeaponFieldMount()
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
}

void GfEventModelBlade::SetWeaponAnimSpeed(uint8 InHand, float InSpeed)
{
	if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(InHand))
	{
		if (GfObj* WeaponObj = GfObjUtil::GetObj(WeaponObjHandle))
		{
			if (GfComPackAnim* PackAnimComponent = WeaponObj->GetPackAnimComponent())
			{
				PackAnimComponent->SetSpeed(InSpeed);
			}
		}
	}
}

bool GfEventModelBlade::IsWeaponAnimPlayEnd(uint8 InHand)
{
	if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(InHand))
	{
		if (GfObj* WeaponObj = GfObjUtil::GetObj(WeaponObjHandle))
		{
			if (GfComPackAnim* PackAnimComponent = WeaponObj->GetPackAnimComponent())
			{
				return PackAnimComponent->IsPlayEnd();
			}
		}
	}

	return true;
}

void GfEventModelBlade::StateBattleStart::OnEnter(GfEventModelBlade* InEventModel, GfEventModelBladeStateBase* InPrevState)
{
	mm::Str32 BattleCommand = GfGameUtil::MakeCommandBattle(true);
	mm::Str32 BattleState = GfGameUtil::MakeStateBattle(InEventModel->ObjHandle, true);

	InEventModel->ExecAnimCommand(BattleCommand, BattleState);

	if (GfMountManager::GetMountType(InEventModel->ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_Out)
	{
		InEventModel->SetWeaponBattleMount();
	}
}

void GfEventModelBlade::StateBattleStart::OnUpdate(GfEventModelBlade* InEventModel, const fw::UpdateInfo& InUpdateInfo)
{
	if (InEventModel->IsAnimEnd())
	{
		InEventModel->ExecAnimCommand("C_btidle");

		SwitchState(GfEventModelBladeState_BattleIdle);
	}
}

void GfEventModelBlade::StateBattleEnd::OnEnter(GfEventModelBlade* InEventModel, GfEventModelBladeStateBase* InPrevState)
{
	if (GfMountManager::GetMountType(InEventModel->ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_In)
	{
		mm::Str32 BattleCommand = GfGameUtil::MakeCommandBattle(false);
		mm::Str32 BattleState = GfGameUtil::MakeStateBattle(InEventModel->ObjHandle, false);

		InEventModel->ExecAnimCommand(BattleCommand, BattleState);
	}
}

void GfEventModelBlade::StateBattleEnd::OnLeave(GfEventModelBlade* InEventModel, GfEventModelBladeStateBase* InNextState)
{
	InEventModel->SetWeaponFieldMount();
}

void GfEventModelBlade::StateBattleEnd::OnUpdate(GfEventModelBlade* InEventModel, const fw::UpdateInfo& InUpdateInfo)
{
	if (InEventModel->IsAnimEnd())
	{
		InEventModel->ExecAnimCommand("C_idle");

		SwitchState(GfEventModelBladeState_FieldIdle);
	}
}
