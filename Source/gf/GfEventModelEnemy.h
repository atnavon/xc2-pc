#pragma once

#include "gf.h"

#include "GfEventModel.h"

#include "ai/Fsm.h"

MM_NAMESPACE(gf)

enum GfEventModelEnemyState : uint32
{
	GfEventModelEnemyState_FieldIdle,
	GfEventModelEnemyState_BattleIdle,
	GfEventModelEnemyState_BattleStart,
	GfEventModelEnemyState_BattleEnd,
	GfEventModelEnemyState_COUNT,
};

class GfEventModelEnemyStateBase : public ai::State<GfEventModelEnemyStateBase, GfEventModelEnemyState, GfEventModelEnemy*, const fw::UpdateInfo&, void*>
{
};

class GfEventModelEnemy : public GfEventModel
{
public:
	static GfEventModelEnemy* Create(GfObjParamsEnemy& InParams);

	explicit GfEventModelEnemy(GfObjParamsEnemy& InParams);
	virtual ~GfEventModelEnemy() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void SetDispWeapon(bool bInDisp) override;
	virtual void SetDispWeapon(uint8 InHand, bool bInDisp) override;
	virtual GfObjHandle GetWeaponObjHandle(uint8 InHand) override;
	virtual void SetWeaponBattleCommand() override;
	virtual void SetWeaponFieldCommand() override;
	virtual void SetWeaponBattleState() override;
	virtual void SetWeaponFieldState() override;
	virtual void SetWeaponBattleMount() override;
	virtual void SetWeaponFieldMount() override;

private:
	ai::Fsm<GfEventModelEnemyStateBase> StateMachine;

	class StateFieldIdle : public GfEventModelEnemyStateBase
	{
	};

	class StateBattleIdle : public GfEventModelEnemyStateBase
	{
	};

	class StateBattleStart : public GfEventModelEnemyStateBase
	{
		virtual void OnEnter(GfEventModelEnemy* InEventModel, GfEventModelEnemyStateBase* InPrevState) override;
		virtual void OnUpdate(GfEventModelEnemy* InEventModel, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleEnd : public GfEventModelEnemyStateBase
	{
		virtual void OnEnter(GfEventModelEnemy* InEventModel, GfEventModelEnemyStateBase* InPrevState) override;
		virtual void OnLeave(GfEventModelEnemy* InEventModel, GfEventModelEnemyStateBase* InNextState) override;
		virtual void OnUpdate(GfEventModelEnemy* InEventModel, const fw::UpdateInfo& InUpdateInfo) override;
	};
};

MM_NAMESPACE_END()
