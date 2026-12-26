#pragma once

#include "gf.h"

#include "GfPcAiBlackboardField.h"

#include "ai/TaskNode.h"

MM_NAMESPACE(gf)

template <bool TChangeActiveEvent, bool TSetupEvent, bool TCleanupEvent>
class GfPcAiTaskField : public ai::TaskNode
{
public:
	explicit GfPcAiTaskField(const char* InName)
		: ai::TaskNode(InName)
	{
		EventFlags.Set(ai::BehaviorNodeEventFlag_ChangeActive, TChangeActiveEvent);
		EventFlags.Set(ai::BehaviorNodeEventFlag_Setup, TSetupEvent);
		EventFlags.Set(ai::BehaviorNodeEventFlag_Cleanup, TCleanupEvent);
	}

	virtual ~GfPcAiTaskField() override
	{
	}

	virtual bool CheckCondition(const ai::Blackboard& InBlackboard) override
	{
		return TestCondition(mm::RTTI::CastCheck<GfPcAiBlackboardField>(InBlackboard));
	}

	virtual bool Execute(ai::Blackboard& InBlackboard) override
	{
		Update(mm::RTTI::CastCheck<GfPcAiBlackboardField>(InBlackboard));

		return true;
	}

	virtual void OnEvent(ai::Blackboard& InBlackboard, const ai::BehaviorNodeEvent& InEvent) override
	{
		if constexpr (TChangeActiveEvent)
		{
			if (InEvent.Type == ai::BehaviorNodeEventType_ChangeActive)
			{
				OnChangeActive(mm::RTTI::CastCheck<GfPcAiBlackboardField>(InBlackboard), InEvent.ChangeActive.bActive);
			}
		}

		if constexpr (TSetupEvent)
		{
			if (InEvent.Type == ai::BehaviorNodeEventType_Setup)
			{
				OnSetup(mm::RTTI::CastCheck<GfPcAiBlackboardField>(InBlackboard));
			}
		}

		if constexpr (TCleanupEvent)
		{
			if (InEvent.Type == ai::BehaviorNodeEventType_Cleanup)
			{
				OnCleanup(mm::RTTI::CastCheck<GfPcAiBlackboardField>(InBlackboard));
			}
		}
	}

	virtual bool TestCondition(const GfPcAiBlackboardField& InBlackboard)
	{
		return true;
	}

	virtual void Update(GfPcAiBlackboardField& InBlackboard)
	{
	}

	virtual void OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
	{
	}

	virtual void OnSetup(GfPcAiBlackboardField& InBlackboard)
	{
	}

	virtual void OnCleanup(GfPcAiBlackboardField& InBlackboard)
	{
	}
};

MM_NAMESPACE_END()
