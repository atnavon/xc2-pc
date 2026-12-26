#pragma once

#include "ai.h"

#include "mm/InlineString.h"
#include "mm/RTTI.h"

MM_NAMESPACE(ai)

enum BehaviorNodeEventType : uint8
{
	BehaviorNodeEventType_ChangeActive,
	BehaviorNodeEventType_Setup,
	BehaviorNodeEventType_Cleanup,
};

struct BehaviorNodeEvent
{
	ai::BehaviorNodeEventType Type;
	union
	{
		struct
		{
			bool bActive;
		} ChangeActive;
	};
};

enum BehaviorNodeEventFlag : uint8
{
	BehaviorNodeEventFlag_ChangeActive,
	BehaviorNodeEventFlag_Setup,
	BehaviorNodeEventFlag_Cleanup,
	BehaviorNodeEventFlag_COUNT,
};

MM_ENUM_BITMAP(BehaviorNodeEventFlag, BehaviorNodeEventFlags);

class BehaviorNode : public mm::NoCopy
{
public:
	MM_RTTI(ai::BehaviorNode);

	explicit BehaviorNode(const char* InName);
	virtual ~BehaviorNode();
	virtual bool CheckCondition(const ai::Blackboard& InBlackboard);
	virtual bool Execute(ai::Blackboard& InBlackboard);
	virtual void OnEvent(ai::Blackboard& InBlackboard, const ai::BehaviorNodeEvent& InEvent);
	virtual void SetActiveNotifyChildren(ai::Blackboard& InBlackboard, bool bInActive);
	void Setup(ai::Blackboard& InBlackboard);
	void Cleanup(ai::Blackboard& InBlackboard);
	void SetActive(ai::Blackboard& InBlackboard, bool bInActive);
	const char* GetName() const;
	bool IsActive() const;

protected:
	mm::Str32 Name;
	ai::BehaviorNodeEventFlags EventFlags;
	bool bActive = false;
};

MM_NAMESPACE_END()
