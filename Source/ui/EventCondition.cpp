#include "EventCondition.h"

ui::EventCondition::EventCondition(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex)
	: mm::RefObj(InMemHandle)
{
	Id = InId;
	Index = InIndex;
}

ui::EventCondition::~EventCondition()
{
}

int32 ui::EventCondition::GetValue()
{
	return 0;
}

uint32 ui::EventCondition::GetId() const
{
	return Id;
}

uint32 ui::EventCondition::GetIndex() const
{
	return Index;
}
