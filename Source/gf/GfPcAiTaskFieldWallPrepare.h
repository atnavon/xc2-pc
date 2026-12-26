#pragma once

#include "gf.h"

#include "GfPcAiTaskField.h"

#include "ai/Fsm.h"

#include "mm/UniquePtr.h"

MM_NAMESPACE(gf)

enum GfPcAiFieldWallState : uint32
{
	GfPcAiFieldWallState_Wait,
	GfPcAiFieldWallState_Prepare,
	GfPcAiFieldWallState_Adsorption,
	GfPcAiFieldWallState_COUNT,
};

class GfPcAiFieldWallStateBase : public ai::State<GfPcAiFieldWallStateBase, GfPcAiFieldWallState, GfPcAiBlackboardField**, const fw::UpdateInfo&, void*>
{
};

class GfPcAiTaskFieldWallPrepare : public GfPcAiTaskField<true, true, true>
{
public:
	MM_RTTI_CHILD(GfPcAiTaskFieldWallPrepare, ai::TaskNode);

	explicit GfPcAiTaskFieldWallPrepare(const char* InName);
	virtual ~GfPcAiTaskFieldWallPrepare() override;
	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard) override;
	virtual void Update(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive) override;
	virtual void OnSetup(GfPcAiBlackboardField& InBlackboard) override;
	virtual void OnCleanup(GfPcAiBlackboardField& InBlackboard) override;

private:
	mm::UniquePtr<ai::Fsm<GfPcAiFieldWallStateBase>> StateMachine;
	GfPcAiBlackboardField* Blackboard = nullptr;

	class StateWait : public GfPcAiFieldWallStateBase
	{
		virtual void OnUpdate(GfPcAiBlackboardField** InBlackboard, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StatePrepare : public GfPcAiFieldWallStateBase
	{
		virtual void OnEnter(GfPcAiBlackboardField** InBlackboard, GfPcAiFieldWallStateBase* InPrevState) override;
		virtual void OnUpdate(GfPcAiBlackboardField** InBlackboard, const fw::UpdateInfo& InUpdateInfo) override;
	};

	class StateAdsorption : public GfPcAiFieldWallStateBase
	{
		virtual void OnEnter(GfPcAiBlackboardField** InBlackboard, GfPcAiFieldWallStateBase* InPrevState) override;
		virtual void OnLeave(GfPcAiBlackboardField** InBlackboard, GfPcAiFieldWallStateBase* InNextState) override;
		virtual void OnUpdate(GfPcAiBlackboardField** InBlackboard, const fw::UpdateInfo& InUpdateInfo) override;
	};
};

MM_NAMESPACE_END()
