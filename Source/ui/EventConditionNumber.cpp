#include "EventConditionNumber.h"

#include "ObjPluginNumber.h"

ui::EventConditionNumber* ui::EventConditionNumber::Create(uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin)
{
	return mm::New<ui::EventConditionNumber>(MM_TAG_ALLOC(ui::Mem_Proc), ui::Mem_Proc, InId, InIndex, InPlugin);
}

ui::EventConditionNumber* ui::EventConditionNumber::Create(uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin, float InThreshold)
{
	ui::EventConditionNumber* Condition = Create(InId, InIndex, InPlugin);

	Condition->ThresholdAlpha = InThreshold;
	Condition->bThreshold = true;

	return Condition;
}

ui::EventConditionNumber* ui::EventConditionNumber::Create(uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin, int32 InThresholdNumber)
{
	ui::EventConditionNumber* Condition = Create(InId, InIndex, InPlugin);

	int32 NumberMin = InPlugin->GetMin();
	int32 NumberMax = InPlugin->GetMax();

	if (mm::Math::IsWithinExc(InThresholdNumber, NumberMin, NumberMax))
	{
		Condition->ThresholdAlpha = mm::Math::Alpha(InThresholdNumber, NumberMin, NumberMax);
		Condition->bThreshold = true;
	}

	return Condition;
}

ui::EventConditionNumber::EventConditionNumber(mm::MemHandle InMemHandle, uint32 InId, uint32 InIndex, ui::ObjPluginNumber* InPlugin)
	: ui::EventCondition(InMemHandle, InId, InIndex)
{
	Plugin = InPlugin;
	CachedNumber = InPlugin->GetNumber();
}

ui::EventConditionNumber::~EventConditionNumber()
{
}

ui::EventConditionResult ui::EventConditionNumber::Update()
{
	int32 Number = Plugin->GetNumber();

	if (Number == CachedNumber and not bFirstUpdate)
	{
		return ui::EventConditionResult_None;
	}

	int32 PrevNumber = CachedNumber;

	CachedNumber = Number;
	bFirstUpdate = false;

	if (bThreshold)
	{
		int32 ThresholdNumber = mm::Math::Lerp(Plugin->GetMin(), Plugin->GetMax(), ThresholdAlpha);

		if (Number == ThresholdNumber)
		{
			return ui::EventConditionResult_NumberEqual;
		}
		else if (Number < ThresholdNumber and PrevNumber >= ThresholdNumber)
		{
			return ui::EventConditionResult_NumberLess;
		}
		else if (Number > ThresholdNumber and PrevNumber <= ThresholdNumber)
		{
			return ui::EventConditionResult_NumberGreater;
		}
		else
		{
			return ui::EventConditionResult_None;
		}
	}
	else
	{
		return ui::EventConditionResult_NumberChanged;
	}
}

int32 ui::EventConditionNumber::GetValue()
{
	return Plugin->GetNumber();
}
