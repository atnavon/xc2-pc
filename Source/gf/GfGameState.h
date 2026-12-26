#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "ai/Fsm.h"

MM_NAMESPACE(gf)

enum GfGameStateFlag : uint8
{
	GfGameStateFlag_Control,
	GfGameStateFlag_Event,
	GfGameStateFlag_MapJump,
	GfGameStateFlag_Menu,
	GfGameStateFlag_Talk,
	GfGameStateFlag_Collect,
	GfGameStateFlag_TreasureBox,
	GfGameStateFlag_MapGimmick,
	GfGameStateFlag_Jump,
	GfGameStateFlag_Warp,
	GfGameStateFlag_GimmickTutorial,
	GfGameStateFlag_GimmickCamera,
	GfGameStateFlag_COUNT,
};

MM_ENUM_BITMAP(GfGameStateFlag, GfGameStateFlags);

enum GfGameStateType : uint32
{
	GfGameStateType_None,
	GfGameStateType_Initialize,
	GfGameStateType_Destroy,
	GfGameStateType_Control,
	GfGameStateType_Talk,
	GfGameStateType_Menu,
	GfGameStateType_WaitEvent,
	GfGameStateType_MapJump,
	GfGameStateType_SkipTravel,
	GfGameStateType_PlayerDead,
	GfGameStateType_Salvage,
	GfGameStateType_Collect,
	GfGameStateType_TreasureBox,
	GfGameStateType_MapGimmick,
	GfGameStateType_Grave,
	GfGameStateType_Jump,
	GfGameStateType_Warp,
	GfGameStateType_GimmickTutorial,
	GfGameStateType_GimmickCamera,
	GfGameStateType_Event,
	GfGameStateType_GimmickTask,
	GfGameStateType_ChainAttack,
	GfGameStateType_ArtsMovie,
	GfGameStateType_ResetBlade,
	GfGameStateType_COUNT,
};

class GfGameStateBase : public ai::State<GfGameStateBase, GfGameStateType, GfGameState*, const fw::UpdateInfo&, void*>
{
};

class GfGameState : public GfSingleton<GfGameState>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void SetState(GfGameStateType InState, bool bInKeepReserve);
	static void SetStateReserve(GfGameStateType InState);
	static void ClearStateFlags();
	static void SetStateFlag(GfGameStateFlag InFlags);
	static GfGameStateType GetState();
	static GfGameStateType GetStateReserve();
	static bool TestStateFlag(GfGameStateFlag InFlags);

	GfGameState();
	virtual ~GfGameState() override;

private:
	GfGameStateType StateReserve = GfGameStateType_Control;
	GfGameStateFlags StateFlags;
	ai::Fsm<GfGameStateBase> StateMachine;
	float ElapsedStateTime = 0.0f;

	class StateInitialize : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateDestroy : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateControl : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
		virtual void OnUpdate(GfGameState* InManager, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateTalk : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateMenu : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateWaitEvent : public GfGameStateBase
	{
	};

	class StateMapJump : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StatePlayerDead : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
		virtual void OnLeave(GfGameState* InManager, GfGameStateBase* InNextState) override;
	};

	class StateSalvage : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateCollect : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateTreasureBox : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateMapGimmick : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateGrave : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateJump : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateWarp : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateGimmickTutorial : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateGimmickCamera : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateEvent : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateGimmickTask : public GfGameStateBase
	{
		virtual void OnEnter(GfGameState* InManager, GfGameStateBase* InPrevState) override;
	};

	class StateChainAttack : public GfGameStateBase
	{
	};

	class StateArtsMovie : public GfGameStateBase
	{
	};

	class StateResetBlade : public GfGameStateBase
	{
	};
};

MM_NAMESPACE_END()
