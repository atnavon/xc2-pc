#include "WorkControl.h"

#include "App.h"
#include "Device.h"
#include "WorkCpu.h"
#include "WorkSystem.h"
#include "WorkUtil.h"

void ml::WorkControl::Create(ml::WorkObj* InParent)
{
	ml::WorkUtil::CreateWork<ml::WorkControl>("WorkControl", InParent);
}

void ml::WorkControl::Pause(bool bInPause, const char* InReason)
{
	MM_SCOPED_LOCK(PauseLock);

	ml::WorkPauseRequest Request;

	Request.bPause = bInPause;
	Request.Reason = InReason;

	PauseRequests.PushBack(Request);
}

void ml::WorkControl::SystemPause(bool bInPause)
{
	MM_SCOPED_LOCK(PauseLock);

	ml::WorkPauseRequest Request;

	Request.bPause = bInPause;

	SystemPauseRequests.PushBack(Request);
}

bool ml::WorkControl::IsPaused()
{
	MM_SCOPED_LOCK(PauseLock);

	return PauseCount != 0 or SystemPauseCount != 0;
}

ml::WorkControl::WorkControl(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 32)
{
	PauseCount = 0;
	SystemPauseCount = 0;
}

bool ml::WorkControl::StandbyLogin()
{
	if (not ml::WorkCpu::IsInitialized())
	{
		return false;
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::WorkControl::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::Device::GetPtr())
	{
		return false;
	}

	return ml::WorkObj::StandbyLogout();
}

void ml::WorkControl::EndFrame()
{
	MM_SCOPED_LOCK(PauseLock);

	ml::WorkPauseRequest Request;

	while (PauseRequests.TryPopFront(Request))
	{
		if (Request.bPause)
		{
			PauseCount++;
		}

		if (PauseCount == 1)
		{
			ml::WorkEvent Event(Request.bPause ? ml::WorkEventType_Pause : ml::WorkEventType_Unpause);

			Event.Reason = Request.Reason;

			for (ml::WorkObj* Child : Children)
			{
				Child->SetEvent(Event);
			}
		}

		if (not Request.bPause)
		{
			PauseCount--;
		}
	}

	while (SystemPauseRequests.TryPopFront(Request))
	{
		if (Request.bPause)
		{
			SystemPauseCount++;
		}

		if (SystemPauseCount == 1)
		{
			ml::WorkEvent Event(Request.bPause ? ml::WorkEventType_SystemPause : ml::WorkEventType_SystemUnpause);

			if (ml::WorkSystem* WorkSystem = ml::WorkSystem::GetPtr())
			{
				WorkSystem->SetEvent(Event);
			}

			if (ml::App* App = ml::App::GetPtr())
			{
				App->SetEvent(Event);
			}
		}

		if (not Request.bPause)
		{
			SystemPauseCount--;
		}
	}
}
