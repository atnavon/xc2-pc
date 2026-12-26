#include "GfEventModelEnemy.h"

#include "GfAppendHandles.h"
#include "GfGameUtil.h"
#include "GfMountManager.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjSetupEnemy.h"

GfEventModelEnemy* GfEventModelEnemy::Create(GfObjParamsEnemy& InParams)
{
	return mm::New<GfEventModelEnemy>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelEnemy::GfEventModelEnemy(GfObjParamsEnemy& InParams)
	: GfEventModel(GfEventModelType_Enemy, InParams.Id)
	, StateMachine(GfMem_Program)
{
	if (IsChangeLayerUI())
	{
		InParams.Layer = ChangeLayerUI(InParams.Layer);
	}

	ObjHandle = GfObjFactory::CreateEnemy(InParams);

	StateMachine.BeginSetup(this, GfEventModelEnemyState_COUNT);
	StateMachine.AddState<StateFieldIdle>(GfEventModelEnemyState_FieldIdle);
	StateMachine.AddState<StateBattleIdle>(GfEventModelEnemyState_BattleIdle);
	StateMachine.AddState<StateBattleStart>(GfEventModelEnemyState_BattleStart);
	StateMachine.AddState<StateBattleEnd>(GfEventModelEnemyState_BattleEnd);
	StateMachine.EndSetup();
	StateMachine.SetState(GfEventModelEnemyState_FieldIdle);
}

GfEventModelEnemy::~GfEventModelEnemy()
{
}

void GfEventModelEnemy::Update(const fw::UpdateInfo& InUpdateInfo)
{
	StateMachine.Update(InUpdateInfo);
}

void GfEventModelEnemy::SetDispWeapon(bool bInDisp)
{
	GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(ObjHandle, GfObjMountSlot_Weapon);

	for (uint32 i = 0; i < GF_APPEND_MAX; ++i)
	{
		GfObjAcc ObjAcc(AppendHandles->GetObjHandle(i));

		ObjAcc.SetDisp(GfObjDispFlag_Game, bInDisp);
	}
}

void GfEventModelEnemy::SetDispWeapon(uint8 InHand, bool bInDisp)
{
	if (GfObjHandle WeaponObjHandle = GetWeaponObjHandle(InHand))
	{
		GfObjAcc ObjAcc(WeaponObjHandle);

		ObjAcc.SetDisp(GfObjDispFlag_Game, bInDisp);
	}
}

GfObjHandle GfEventModelEnemy::GetWeaponObjHandle(uint8 InHand)
{
	return GfMountManager::GetWeaponObjHandle(ObjHandle, InHand);
}

void GfEventModelEnemy::SetWeaponBattleCommand()
{
	StateMachine.SetState(GfEventModelEnemyState_BattleStart);
}

void GfEventModelEnemy::SetWeaponFieldCommand()
{
	StateMachine.SetState(GfEventModelEnemyState_BattleEnd);
}

void GfEventModelEnemy::SetWeaponBattleState()
{
	SetWeaponBattleMount();

	mm::Str32 WeaponIdleState = GfGameUtil::MakeWeaponStateIdle(ObjHandle, true);
	mm::Str32 IdleState = GfGameUtil::MakeStateIdle(ObjHandle, true);

	SetAnimState(IdleState);
	SetWeaponAnimState(WeaponIdleState);
}

void GfEventModelEnemy::SetWeaponFieldState()
{
	SetWeaponFieldMount();

	mm::Str32 WeaponIdleState = GfGameUtil::MakeWeaponStateIdle(ObjHandle, false);
	mm::Str32 IdleState = GfGameUtil::MakeStateIdle(ObjHandle, false);

	SetAnimState(IdleState);
	SetWeaponAnimState(WeaponIdleState);
}

void GfEventModelEnemy::SetWeaponBattleMount()
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_Out);
}

void GfEventModelEnemy::SetWeaponFieldMount()
{
	GfMountManager::ExecMount(ObjHandle, GfObjMountSlot_Weapon, GfObjMountType_In);
}

void GfEventModelEnemy::StateBattleStart::OnEnter(GfEventModelEnemy* InEventModel, GfEventModelEnemyStateBase* InPrevState)
{
	mm::Str32 WeaponBattleCommand = GfGameUtil::MakeWeaponCommandBattle(InEventModel->ObjHandle, true, true);
	mm::Str32 BattleCommand = GfGameUtil::MakeCommandBattle(true);
	mm::Str32 BattleState = GfGameUtil::MakeStateBattle(InEventModel->ObjHandle, true);

	InEventModel->ExecAnimCommand(BattleCommand, BattleState);
	InEventModel->ExecWeaponAnimCommand(WeaponBattleCommand);

	if (GfMountManager::GetMountType(InEventModel->ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_Out)
	{
		InEventModel->SetWeaponBattleMount();
	}
}

void GfEventModelEnemy::StateBattleStart::OnUpdate(GfEventModelEnemy* InEventModel, const fw::UpdateInfo& InUpdateInfo)
{
	if (InEventModel->IsAnimEnd())
	{
		InEventModel->ExecAnimCommand("C_btidle");

		SwitchState(GfEventModelEnemyState_BattleIdle);
	}
}

void GfEventModelEnemy::StateBattleEnd::OnEnter(GfEventModelEnemy* InEventModel, GfEventModelEnemyStateBase* InPrevState)
{
	if (GfMountManager::GetMountType(InEventModel->ObjHandle, GfObjMountSlot_Weapon) != GfObjMountType_In)
	{
		mm::Str32 WeaponBattleCommand = GfGameUtil::MakeWeaponCommandBattle(InEventModel->ObjHandle, false, true);
		mm::Str32 BattleCommand = GfGameUtil::MakeCommandBattle(false);
		mm::Str32 BattleState = GfGameUtil::MakeStateBattle(InEventModel->ObjHandle, false);

		InEventModel->ExecAnimCommand(BattleCommand, BattleState);
		InEventModel->ExecWeaponAnimCommand(WeaponBattleCommand);
	}
}

void GfEventModelEnemy::StateBattleEnd::OnLeave(GfEventModelEnemy* InEventModel, GfEventModelEnemyStateBase* InNextState)
{
	InEventModel->SetWeaponFieldMount();
}

void GfEventModelEnemy::StateBattleEnd::OnUpdate(GfEventModelEnemy* InEventModel, const fw::UpdateInfo& InUpdateInfo)
{
	if (InEventModel->IsAnimEnd())
	{
		InEventModel->ExecAnimCommand("C_idle");

		SwitchState(GfEventModelEnemyState_FieldIdle);
	}
}
