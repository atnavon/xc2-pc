#include "BehaviorNode.h"

ai::BehaviorNode::BehaviorNode(const char* InName)
{
	Name = InName;
}

ai::BehaviorNode::~BehaviorNode()
{
}

bool ai::BehaviorNode::CheckCondition(const ai::Blackboard& InBlackboard)
{
	return true;
}

bool ai::BehaviorNode::Execute(ai::Blackboard& InBlackboard)
{
	return true;
}

void ai::BehaviorNode::OnEvent(ai::Blackboard& InBlackboard, const ai::BehaviorNodeEvent& InEvent)
{
}

void ai::BehaviorNode::SetActiveNotifyChildren(ai::Blackboard& InBlackboard, bool bInActive)
{
	SetActive(InBlackboard, bInActive);
}

void ai::BehaviorNode::Setup(ai::Blackboard& InBlackboard)
{
	if (EventFlags.Test(ai::BehaviorNodeEventFlag_Setup))
	{
		ai::BehaviorNodeEvent Event;

		Event.Type = ai::BehaviorNodeEventType_Setup;

		OnEvent(InBlackboard, Event);
	}
}

void ai::BehaviorNode::Cleanup(ai::Blackboard& InBlackboard)
{
	if (EventFlags.Test(ai::BehaviorNodeEventFlag_Cleanup))
	{
		ai::BehaviorNodeEvent Event;

		Event.Type = ai::BehaviorNodeEventType_Cleanup;

		OnEvent(InBlackboard, Event);
	}
}

void ai::BehaviorNode::SetActive(ai::Blackboard& InBlackboard, bool bInActive)
{
	if (bActive != bInActive)
	{
		bActive = bInActive;

		if (EventFlags.Test(ai::BehaviorNodeEventFlag_ChangeActive))
		{
			ai::BehaviorNodeEvent Event;

			Event.Type = ai::BehaviorNodeEventType_ChangeActive;
			Event.ChangeActive.bActive = bInActive;

			OnEvent(InBlackboard, Event);
		}
	}
}

const char* ai::BehaviorNode::GetName() const
{
	return Name;
}

bool ai::BehaviorNode::IsActive() const
{
	return bActive;
}
