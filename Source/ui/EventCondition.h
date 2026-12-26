#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(ui)

enum EventConditionResult : uint32
{
	EventConditionResult_None,
	EventConditionResult_NumberEqual,
	EventConditionResult_NumberLess,
	EventConditionResult_NumberGreater,
	EventConditionResult_NumberChanged,
	EventConditionResult_DispOn,
	EventConditionResult_DispOff,
	EventConditionResult_PosScreenOut,
	EventConditionResult_PosScreenIn,
};

class EventCondition : public mm::RefObj
{
public:
	MM_RTTI(ui::EventCondition);

	explicit EventCondition(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex);
	virtual ~EventCondition() override;
	virtual ui::EventConditionResult Update() = 0;
	virtual int32 GetValue();
	uint32 GetId() const;
	uint32 GetIndex() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(ui::EventCondition);
	uint32 Id = 0;
	uint32 Index = 0;
};

MM_NAMESPACE_END()
