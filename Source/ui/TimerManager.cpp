#include "TimerManager.h"

#include "EventManager.h"
#include "Timer.h"
#include "Util.h"

ui::TimerManager::TimerManager()
{
	PointerMap.Initialize(ui::Mem_Proc, 64);
}

ui::TimerManager::~TimerManager()
{
	for (ui::TimerInfo* TimerInfo : TimerInfos)
	{
		ui::Timer* Timer = GetTimer(TimerInfo->TimerHandle);

		PointerMap.Remove(TimerInfo->TimerHandle.Handle);

		mm::Delete(ui::Mem_Proc, Timer);
	}

	TimerInfos.DeleteAll(ui::Mem_Proc);
	PointerMap.Finalize();
}

void ui::TimerManager::Update(float InDeltaTime)
{
	if (bSuspend)
	{
		return;
	}

	for (auto Iter = TimerInfos.Iter(); Iter; ++Iter)
	{
		ui::TimerInfo* TimerInfo = *Iter;
		ui::Timer* Timer = GetTimer(TimerInfo->TimerHandle);
		bool bRemove = false;

		if (ui::Util::IsTerminateObj(TimerInfo->ObjHandle))
		{
			bRemove = true;
		}
		else
		{
			if (not TimerInfo->bSuspend)
			{
				Timer->Update(InDeltaTime);

				if (Timer->IsOver())
				{
					TimerInfo->RepeatCount++;

					ui::EventManager::Get().PushObjEvent(ui::ObjEvent_Timer(TimerInfo->Tag, TimerInfo->RepeatCount), TimerInfo->ObjHandle);

					if (TimerInfo->bRepeat)
					{
						Timer->Restart();
					}
					else
					{
						Timer->Stop();

						bRemove = true;
					}
				}
			}
		}

		if (bRemove)
		{
			PointerMap.Remove(TimerInfo->TimerHandle.Handle);

			mm::Delete(ui::Mem_Proc, Timer);

			Iter.DeleteCurrent(ui::Mem_Proc);
		}
	}
}

ui::TimerHandle ui::TimerManager::RegisterTimer(ui::ObjHandle InObjHandle, uint16 InTag, uint64 InDuration, bool bInRepeat)
{
	if (PointerMap.IsFull())
	{
		return ui::TimerHandle();
	}

	ui::Timer* Timer = mm::New<ui::Timer>(MM_TAG_ALLOC(ui::Mem_Proc));
	ui::TimerInfo* TimerInfo = mm::New<ui::TimerInfo>(MM_TAG_ALLOC(ui::Mem_Proc));

	Timer->Start(InDuration);

	TimerInfo->TimerHandle.Handle = PointerMap.Add(Timer);
	TimerInfo->ObjHandle = InObjHandle;
	TimerInfo->Tag = InTag;
	TimerInfo->bRepeat = bInRepeat;

	TimerInfos.Add(TimerInfo);

	return TimerInfo->TimerHandle;
}

void ui::TimerManager::ReleaseTimer(ui::TimerHandle InTimerHandle)
{
	for (auto Iter = TimerInfos.Iter(); Iter; ++Iter)
	{
		ui::TimerInfo* TimerInfo = *Iter;

		if (TimerInfo->TimerHandle == InTimerHandle)
		{
			ui::Timer* Timer = GetTimer(InTimerHandle);

			PointerMap.Remove(InTimerHandle.Handle);

			mm::Delete(ui::Mem_Proc, Timer);

			Iter.DeleteCurrent(ui::Mem_Proc);

			return;
		}
	}
}

void ui::TimerManager::SetTimerRepeat(ui::TimerHandle InTimerHandle, bool bInRepeat)
{
	if (ui::TimerInfo* TimerInfo = GetTimerInfo(InTimerHandle))
	{
		TimerInfo->bRepeat = bInRepeat;
	}
}

void ui::TimerManager::SetTimerSpeed(ui::TimerHandle InTimerHandle, float InSpeed)
{
	if (ui::Timer* Timer = GetTimer(InTimerHandle))
	{
		Timer->SetSpeed(InSpeed);
	}
}

void ui::TimerManager::SuspendTimer(ui::TimerHandle InTimerHandle)
{
	if (ui::TimerInfo* TimerInfo = GetTimerInfo(InTimerHandle))
	{
		TimerInfo->bSuspend = true;
	}
}

void ui::TimerManager::ResumeTimer(ui::TimerHandle InTimerHandle)
{
	if (ui::TimerInfo* TimerInfo = GetTimerInfo(InTimerHandle))
	{
		TimerInfo->bSuspend = false;
	}
}

void ui::TimerManager::Suspend()
{
	bSuspend = true;
}

void ui::TimerManager::Resume()
{
	bSuspend = false;
}

bool ui::TimerManager::IsValidTimer(ui::TimerHandle InTimerHandle) const
{
	return PointerMap.GetValue(InTimerHandle.Handle);
}

ui::Timer* ui::TimerManager::GetTimer(ui::TimerHandle InTimerHandle) const
{
	return PointerMap.GetValue<ui::Timer>(InTimerHandle.Handle);
}

ui::TimerInfo* ui::TimerManager::GetTimerInfo(ui::TimerHandle InTimerHandle) const
{
	if (GetTimer(InTimerHandle))
	{
		for (ui::TimerInfo* TimerInfo : TimerInfos)
		{
			if (TimerInfo->TimerHandle == InTimerHandle)
			{
				return TimerInfo;
			}
		}
	}

	return nullptr;
}

ui::TimerHandle ui::TimerManager::GetTimerHandle(ui::ObjHandle InObjHandle) const
{
	if (InObjHandle)
	{
		for (ui::TimerInfo* TimerInfo : TimerInfos)
		{
			if (TimerInfo->ObjHandle == InObjHandle)
			{
				return TimerInfo->TimerHandle;
			}
		}
	}

	return ui::TimerHandle();
}
