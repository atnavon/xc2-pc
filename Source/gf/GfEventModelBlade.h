#pragma once

#include "gf.h"

#include "GfEventModel.h"

#include "ai/Fsm.h"

MM_NAMESPACE(gf)

enum GfEventModelBladeState : uint32
{
	GfEventModelBladeState_FieldIdle,
	GfEventModelBladeState_BattleIdle,
	GfEventModelBladeState_BattleStart,
	GfEventModelBladeState_BattleEnd,
	GfEventModelBladeState_COUNT,
};

class GfEventModelBladeStateBase : public ai::State<GfEventModelBladeStateBase, GfEventModelBladeState, GfEventModelBlade*, const fw::UpdateInfo&, void*>
{
};

class GfEventModelBlade : public GfEventModel
{
public:
	static GfEventModelBlade* Create(GfObjParamsBlade& InParams);

	explicit GfEventModelBlade(GfObjParamsBlade& InParams);
	virtual ~GfEventModelBlade() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void SetDispWeapon(bool bInDisp) override;
	virtual void SetDispWeapon(uint8 InHand, bool bInDisp) override;
	virtual void PlayWeaponAnim(uint8 InHand, const char* InName) override;
	virtual GfObjHandle GetWeaponObjHandle(uint8 InHand) override;
	virtual void SetWeaponBattleCommand() override;
	virtual void SetWeaponFieldCommand() override;
	virtual void SetWeaponBattleState() override;
	virtual void SetWeaponFieldState() override;
	virtual void SetWeaponBattleMount() override;
	virtual void SetWeaponFieldMount() override;
	void SetWeaponAnimSpeed(uint8 InHand, float InSpeed);
	bool IsWeaponAnimPlayEnd(uint8 InHand);

private:
	ai::Fsm<GfEventModelBladeStateBase> StateMachine;

	class StateFieldIdle : public GfEventModelBladeStateBase
	{
	};

	class StateBattleIdle : public GfEventModelBladeStateBase
	{
	};

	class StateBattleStart : public GfEventModelBladeStateBase
	{
		virtual void OnEnter(GfEventModelBlade* InEventModel, GfEventModelBladeStateBase* InPrevState) override;
		virtual void OnUpdate(GfEventModelBlade* InEventModel, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleEnd : public GfEventModelBladeStateBase
	{
		virtual void OnEnter(GfEventModelBlade* InEventModel, GfEventModelBladeStateBase* InPrevState) override;
		virtual void OnLeave(GfEventModelBlade* InEventModel, GfEventModelBladeStateBase* InNextState) override;
		virtual void OnUpdate(GfEventModelBlade* InEventModel, const fw::UpdateInfo& InUpdateInfo) override;
	};
};

MM_NAMESPACE_END()
