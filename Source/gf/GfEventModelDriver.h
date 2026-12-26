#pragma once

#include "gf.h"

#include "GfEventModel.h"

#include "ai/Fsm.h"

MM_NAMESPACE(gf)

enum GfEventModelDriverState : uint32
{
	GfEventModelDriverState_FieldIdle,
	GfEventModelDriverState_BattleIdle,
	GfEventModelDriverState_BattleStart,
	GfEventModelDriverState_BattleEnd,
	GfEventModelDriverState_COUNT,
};

class GfEventModelDriverStateBase : public ai::State<GfEventModelDriverStateBase, GfEventModelDriverState, GfEventModelDriver*, const fw::UpdateInfo&, void*>
{
};

class GfEventModelDriver : public GfEventModel
{
public:
	static GfEventModelDriver* Create(GfObjParamsDriver& InParams);

	explicit GfEventModelDriver(GfObjParamsDriver& InParams);
	virtual ~GfEventModelDriver() override;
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
	void SetDispJiji(bool bInEnable);

private:
	uint32 BladeId = 0;
	ai::Fsm<GfEventModelDriverStateBase> StateMachine;

	class StateFieldIdle : public GfEventModelDriverStateBase
	{
	};

	class StateBattleIdle : public GfEventModelDriverStateBase
	{
	};

	class StateBattleStart : public GfEventModelDriverStateBase
	{
		virtual void OnEnter(GfEventModelDriver* InEventModel, GfEventModelDriverStateBase* InPrevState) override;
		virtual void OnUpdate(GfEventModelDriver* InEventModel, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateBattleEnd : public GfEventModelDriverStateBase
	{
		virtual void OnEnter(GfEventModelDriver* InEventModel, GfEventModelDriverStateBase* InPrevState) override;
		virtual void OnLeave(GfEventModelDriver* InEventModel, GfEventModelDriverStateBase* InNextState) override;
		virtual void OnUpdate(GfEventModelDriver* InEventModel, const fw::UpdateInfo& InUpdateInfo) override;
	};
};

MM_NAMESPACE_END()
