#include "EventManager.h"

#include "EventCondition.h"
#include "Obj.h"
#include "Util.h"

ui::EventManager::EventManager()
{
}

ui::EventManager::~EventManager()
{
	for (auto Iter = ObjInfos.Iter(); Iter; ++Iter)
	{
		ui::EventObjInfo* ObjInfo = *Iter;

		mm::SafeRelease(ObjInfo->Listener);

		for (auto CondIter = ObjInfo->Conditions.Iter(); CondIter; ++CondIter)
		{
			ui::EventCondition* Condition = *CondIter;

			CondIter.RemoveCurrent();

			Condition->Release();
		}

		Iter.DeleteCurrent(ui::Mem_Proc);
	}
}

void ui::EventManager::Update(float InDeltaTime)
{
	if (not ObjInfos.IsEmpty())
	{
		for (ui::EventObjInfo* ObjInfo : ObjInfos)
		{
			for (ui::EventCondition* Condition : ObjInfo->Conditions)
			{
				if (ui::EventConditionResult Result = Condition->Update())
				{
					PushObjEvent(ui::ObjEvent_Condition(Result, Condition->GetId(), Condition->GetIndex(), Condition->GetValue()), ObjInfo->ObjHandle);
				}
			}
		}

		for (uint32 i = 0; i < ObjEvents.GetSize(); ++i)
		{
			ui::ObjEventInfo& EventInfo = ObjEvents[i];

			if (EventInfo.DelayTime != 0.0f)
			{
				EventInfo.DelayTime = mm::Math::Max(EventInfo.DelayTime - InDeltaTime, 0.0f);
			}
			else
			{
				for (ui::EventObjInfo* ObjInfo : ObjInfos)
				{
					if (ObjInfo->ObjHandle == EventInfo.ObjHandle)
					{
						if (not ui::Util::IsTerminateObj(EventInfo.ObjHandle))
						{
							ObjInfo->Listener->ReceiveEvent(EventInfo.Event, EventInfo.ObjHandle);
						}

						break;
					}
				}

				ObjEvents.RemoveAt(i);

				--i;
			}
		}
	}

	if (GameListener)
	{
		for (auto Iter = GameEvents.Iter(); Iter; ++Iter)
		{
			ui::QueuedGameEvent& EventInfo = *Iter;

			if (EventInfo.DelayTime != 0.0f)
			{
				EventInfo.DelayTime = mm::Math::Max(EventInfo.DelayTime - InDeltaTime, 0.0f);
			}
			else
			{
				GameListener->IGameEventListener_ReceiveEvent(EventInfo.Event, EventInfo.ObjHandle);

				Iter.RemoveCurrent();
			}
		}
	}
}

void ui::EventManager::SetGameEventListener(ui::IGameEventListener* InListener)
{
	GameListener = InListener;
}

void ui::EventManager::AddObjListener(ui::ObjHandle InObjHandle, ui::ObjEventListener* InListener)
{
	if (not ui::Util::IsValidObj(InObjHandle))
	{
		return;
	}

	for (ui::EventObjInfo* ObjInfo : ObjInfos)
	{
		if (ObjInfo->ObjHandle == InObjHandle)
		{
			return;
		}
	}

	ui::EventObjInfo* ObjInfo = mm::New<ui::EventObjInfo>(MM_TAG_ALLOC(ui::Mem_Proc));

	ObjInfo->ObjHandle = InObjHandle;
	ObjInfo->Listener = InListener;

	ObjInfos.Add(ObjInfo);

	ui::Util::GetObj(InObjHandle)->SetEvent(true);

	PushObjEvent(ui::ObjEvent_Initialize(), InObjHandle);
}

void ui::EventManager::RemoveObjListeners(ui::ObjHandle InObjHandle)
{
	if (not ui::Util::IsValidObj(InObjHandle))
	{
		return;
	}

	for (auto Iter = ObjInfos.Iter(); Iter; ++Iter)
	{
		ui::EventObjInfo* ObjInfo = *Iter;

		if (ObjInfo->ObjHandle == InObjHandle)
		{
			mm::SafeRelease(ObjInfo->Listener);

			for (auto CondIter = ObjInfo->Conditions.Iter(); CondIter; ++CondIter)
			{
				ui::EventCondition* Condition = *CondIter;

				CondIter.RemoveCurrent();

				Condition->Release();
			}

			ui::Util::GetObj(InObjHandle)->SetEvent(false);

			Iter.DeleteCurrent(ui::Mem_Proc);
		}
	}
}

void ui::EventManager::PushGameEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle, float InDelayTime)
{
	if (not GameListener)
	{
		return;
	}

	ui::QueuedGameEvent& EventInfo = GameEvents.Add();

	EventInfo.ObjHandle = InObjHandle;
	EventInfo.DelayTime = InDelayTime;
	EventInfo.Event = InEvent;
}

void ui::EventManager::PushObjEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle, float InDelayTime)
{
	ui::ObjEventInfo& EventInfo = ObjEvents.Add();

	EventInfo.ObjHandle = InObjHandle;
	EventInfo.DelayTime = InDelayTime;
	EventInfo.Event = InEvent;
}

void ui::EventManager::AddCondition(ui::ObjHandle InObjHandle, ui::EventCondition* InCondition)
{
	if (not ui::Util::IsValidObj(InObjHandle))
	{
		return;
	}

	for (ui::EventObjInfo* ObjInfo : ObjInfos)
	{
		if (ObjInfo->ObjHandle == InObjHandle)
		{
			ObjInfo->Conditions.Insert(ObjInfo->Conditions.GetHead(), InCondition);

			InCondition->AddRef();
		}
	}
}
