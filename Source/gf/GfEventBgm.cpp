#include "GfEventBgm.h"

#include "GfBgmTrackEvent.h"
#include "GfEventBgmTask.h"
#include "GfEventBgmTaskDelay.h"
#include "GfEventBgmTaskDelayStop.h"
#include "GfEventBgmTaskVolume.h"

void GfEventBgm::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (This->Tasks.IsEmpty())
	{
		return;
	}

	if (not This->ActiveTask)
	{
		This->ActiveTask = This->Tasks.PeekFront();
		This->ActiveTask->Start();
	}

	if (This->ActiveTask->Update(InUpdateInfo))
	{
		mm::SafeDelete(GfMem_Program, This->ActiveTask);

		This->Tasks.PopFront();
	}
}

void GfEventBgm::Clear()
{
	while (not This->Tasks.IsEmpty())
	{
		GfEventBgmTask* Task = *This->Tasks.Front();

		mm::Delete(GfMem_Program, Task);

		This->Tasks.PopFront();
	}

	This->ActiveTask = nullptr;
	This->PlayParams.Path.Clear();

	GfBgmTrackEvent::Get().Stop(1.0f);
}

void GfEventBgm::Play(const GfEventBgmParams& InParams)
{
	if (IsPlay())
	{
		if (This->PlayParams.DelayStopDuration > 0.0f)
		{
			This->Tasks.PushBack(GfEventBgmTaskDelayStop::Create(InParams));
		}
	}

	while (not This->Tasks.IsEmpty())
	{
		GfEventBgmTask* Task = *This->Tasks.Back();

		if (not Task->IsVolumeTask())
		{
			break;
		}

		mm::Delete(GfMem_Program, Task);

		This->Tasks.Remove(Task);

		if (Task == This->ActiveTask)
		{
			This->ActiveTask = nullptr;
		}
	}

	This->Tasks.PushBack(GfEventBgmTaskDelay::Create(InParams));
}

void GfEventBgm::Stop(const GfEventBgmParams& InParams)
{
	if (This->PlayParams.OvertimeDuration == 0.0f)
	{
		This->Tasks.PushBack(GfEventBgmTaskDelayStop::Create(InParams));
	}
}

void GfEventBgm::ChangeVolume(const GfEventBgmParams& InParams)
{
	This->Tasks.PushBack(GfEventBgmTaskVolume::Create(InParams));
}

void GfEventBgm::CancelOvertime()
{
	This->PlayParams.OvertimeDuration = 0.0f;

	GfBgmTrackEvent::Get().CancelOvertime();
}

void GfEventBgm::SetPlayState(GfEventBgmState InState)
{
	This->PlayState = InState;
}

void GfEventBgm::SetPlayParams(const GfEventBgmParams& InParams)
{
	This->PlayParams = InParams;

	if (This->PlayParams.Path.IsEmpty() and not InParams.bTakeOver and InParams.bSilent)
	{
		This->PlayParams.Path = "SilentBgm";
	}
}

void GfEventBgm::SetTakeOverPath(const char* InPath)
{
	This->PlayParams.Path = InPath;
}

void GfEventBgm::SetFadeOutVolume()
{
	if (This->PlayState == GfEventBgmState_Play and This->Tasks.IsEmpty())
	{
		This->PlayState = GfEventBgmState_None;
	}
}

float GfEventBgm::GetPlayTime()
{
	return GfBgmTrackEvent::Get().GetPlayTime();
}

float GfEventBgm::GetTotalTime()
{
	return GfBgmTrackEvent::Get().GetTotalTime();
}

bool GfEventBgm::IsPlay()
{
	if (GfBgmTrackEvent::Get().IsPlaying())
	{
		return true;
	}

	if (This->PlayState != GfEventBgmState_None)
	{
		return true;
	}

	for (GfEventBgmTask* Task : This->Tasks)
	{
		if (Task->IsPlayTask())
		{
			return true;
		}
	}

	return false;
}

bool GfEventBgm::IsEnable()
{
	return mm::OneOf(This->PlayState, GfEventBgmState_TakeOver, GfEventBgmState_Play, GfEventBgmState_DelayStop);
}

GfEventBgmParams& GfEventBgm::GetPlayParams()
{
	return This->PlayParams;
}

GfEventBgm::GfEventBgm()
{
}

GfEventBgm::~GfEventBgm()
{
}
