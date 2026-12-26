#include "GfEventModelDriver.h"

#include "GfAppendHandles.h"
#include "GfComPackAnim.h"
#include "GfDataObjAcc.h"
#include "GfGameUtil.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupDriver.h"
#include "GfObjUtil.h"

GfEventModelDriver* GfEventModelDriver::Create(GfObjParamsDriver& InParams)
{
	return mm::New<GfEventModelDriver>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelDriver::GfEventModelDriver(GfObjParamsDriver& InParams)
	: GfEventModel(GfEventModelType_Driver, InParams.Id)
	, StateMachine(GfMem_Program)
{
	BladeId = InParams.BladeId;

	if (IsChangeLayerUI())
	{
		InParams.Layer = ChangeLayerUI(InParams.Layer);
	}

	ObjHandle = GfObjFactory::CreateDriver(InParams);

	StateMachine.BeginSetup(this, GfEventModelDriverState_COUNT);
	StateMachine.AddState<StateFieldIdle>(GfEventModelDriverState_FieldIdle);
	StateMachine.AddState<StateBattleIdle>(GfEventModelDriverState_BattleIdle);
	StateMachine.AddState<StateBattleStart>(GfEventModelDriverState_BattleStart);
	StateMachine.AddState<StateBattleEnd>(GfEventModelDriverState_BattleEnd);
	StateMachine.EndSetup();
	StateMachine.SetState(GfEventModelDriverState_FieldIdle);

	if (not BladeId)
	{
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, InParams.Id);

		BladeId = DriverDataAcc.GetBladeId();
	}
}

GfEventModelDriver::~GfEventModelDriver()
{
}

void GfEventModelDriver::Update(const fw::UpdateInfo& InUpdateInfo)
{
	StateMachine.Update(InUpdateInfo);
}

void GfEventModelDriver::SetDispWeapon(bool bInDisp)
{
	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		GfObjAcc ObjAcc(AppendHandles->GetObjHandle(i));

		ObjAcc.SetDisp(GfObjDispFlag_Game, bInDisp);
	}
}

void GfEventModelDriver::SetDispWeapon(uint8 InHand, bool bInDisp)
{
	if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(InHand))
	{
		GfObjAcc ObjAcc(WeaponObjHandle);

		ObjAcc.SetDisp(GfObjDispFlag_Game, bInDisp);
	}
}

void GfEventModelDriver::PlayWeaponAnim(uint8 InHand, const char* InName)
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

GfObjHandle GfEventModelDriver::GetWeaponObjHandle(uint8 InHand)
{
	return GfMountManager::GetWeaponObjHandle(ObjHandle, InHand);
}

void GfEventModelDriver::SetWeaponBattleCommand()
{
	StateMachine.SetState(GfEventModelDriverState_BattleStart);
}

void GfEventModelDriver::SetWeaponFieldCommand()
{
	StateMachine.SetState(GfEventModelDriverState_BattleEnd);
}

void GfEventModelDriver::SetWeaponBattleState()
{
	SetWeaponBattleMount();

	mm::Str32 WeaponIdleState = GfGameUtil::MakeWeaponStateIdle(ObjHandle, true);
	mm::Str32 IdleState = GfGameUtil::MakeStateIdleByBlade(BladeId, true);

	SetAnimState(IdleState);
	SetWeaponAnimState(WeaponIdleState);
}

void GfEventModelDriver::SetWeaponFieldState()
{
	SetWeaponFieldMount();

	mm::Str32 WeaponIdleState = GfGameUtil::MakeWeaponStateIdle(ObjHandle, false);
	mm::Str32 IdleState = GfGameUtil::MakeStateIdleByBlade(BladeId, false);

	SetAnimState(IdleState);
	SetWeaponAnimState(WeaponIdleState);
}

void GfEventModelDriver::SetWeaponBattleMount()
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
}

void GfEventModelDriver::SetWeaponFieldMount()
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
}

void GfEventModelDriver::SetWeaponAnimSpeed(uint8 InHand, float InSpeed)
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

bool GfEventModelDriver::IsWeaponAnimPlayEnd(uint8 InHand)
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

void GfEventModelDriver::SetDispJiji(bool bInEnable)
{
	if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Extra))
	{
		AppendHandles->SetAlpha(bInEnable ? 1.0f : 0.0f);
	}
}

void GfEventModelDriver::StateBattleStart::OnEnter(GfEventModelDriver* InEventModel, GfEventModelDriverStateBase* InPrevState)
{
	if (GfMountManager::GetMountType(InEventModel->ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_Out)
	{
		InEventModel->SetWeaponBattleMount();
	}

	mm::Str32 WeaponBattleCommand = GfGameUtil::MakeWeaponCommandBattle(InEventModel->ObjHandle, true, false);
	mm::Str32 BattleCommand = GfGameUtil::MakeCommandBattle(true);
	mm::Str32 BattleState = GfGameUtil::MakeStateBattleByBlade(InEventModel->BladeId, true);

	InEventModel->ExecAnimCommand(BattleCommand, BattleState);
	InEventModel->ExecWeaponAnimCommand(WeaponBattleCommand);
}

void GfEventModelDriver::StateBattleStart::OnUpdate(GfEventModelDriver* InEventModel, const fw::UpdateInfo& InUpdateInfo)
{
	if (InEventModel->IsAnimEnd())
	{
		InEventModel->ExecAnimCommand("C_btidle");

		SwitchState(GfEventModelDriverState_BattleIdle);
	}
}

void GfEventModelDriver::StateBattleEnd::OnEnter(GfEventModelDriver* InEventModel, GfEventModelDriverStateBase* InPrevState)
{
	if (GfMountManager::GetMountType(InEventModel->ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_In)
	{
		mm::Str32 WeaponBattleCommand = GfGameUtil::MakeWeaponCommandBattle(InEventModel->ObjHandle, false, false);
		mm::Str32 BattleCommand = GfGameUtil::MakeCommandBattle(false);
		mm::Str32 BattleState = GfGameUtil::MakeStateBattleByBlade(InEventModel->BladeId, false);

		InEventModel->ExecAnimCommand(BattleCommand, BattleState);
		InEventModel->ExecWeaponAnimCommand(WeaponBattleCommand);
	}
}

void GfEventModelDriver::StateBattleEnd::OnLeave(GfEventModelDriver* InEventModel, GfEventModelDriverStateBase* InNextState)
{
	InEventModel->SetWeaponFieldMount();
}

void GfEventModelDriver::StateBattleEnd::OnUpdate(GfEventModelDriver* InEventModel, const fw::UpdateInfo& InUpdateInfo)
{
	if (InEventModel->IsAnimEnd())
	{
		InEventModel->ExecAnimCommand("C_idle");

		mm::Str32 WeaponIdleState = GfGameUtil::MakeWeaponStateIdle(InEventModel->ObjHandle, false);

		InEventModel->SetWeaponAnimState(WeaponIdleState);

		SwitchState(GfEventModelDriverState_FieldIdle);
	}
}
