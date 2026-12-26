#include "WorkObj.h"

#include "WorkRootState.h"

ml::WorkObj::WorkObj(const char* InName, ml::WorkObj* InParent, uint32 InChildCount)
{
	Name = InName;
	WID = ml::WorkRootState::AllocWID(this);
	MemHandle = ml::WorkRootState::GetWorkMem();

	if (InChildCount >= 1)
	{
		Children.Initialize(MemHandle, InChildCount);
	}

	if (InParent)
	{
		if (InParent->WorkFlags.Test(ml::WorkFlag_NoUpdateWhenPaused))
		{
			WorkFlags.Set(ml::WorkFlag_NoUpdateWhenPaused);
		}

		if (InParent->WorkFlags.Test(ml::WorkFlag_Paused))
		{
			WorkFlags.Set(ml::WorkFlag_Paused);
		}

		if (InParent->WorkFlags.Test(ml::WorkFlag_SystemPaused))
		{
			WorkFlags.Set(ml::WorkFlag_SystemPaused);
		}

		if (InParent->WorkFlags.Test(ml::WorkFlag_SystemPauseExempt))
		{
			WorkFlags.Set(ml::WorkFlag_SystemPauseExempt);
		}

		if (InParent->IsShuttingDown())
		{
			WorkFlags.Set(ml::WorkFlag_ShuttingDown);
		}
	}
}

ml::WorkObj::~WorkObj()
{
	ml::WorkRootState::FreeWID(WID);
}

void ml::WorkObj::Standby()
{
	if (bShutdownRequested)
	{
		WorkFlags.Set(ml::WorkFlag_ShuttingDown);
		bShutdownRequested = false;
	}

	ml::WorkEvent Event;

	while (Events.TryPopFront(Event))
	{
		switch (Event.Type)
		{
			case ml::WorkEventType_SetTimeoutExempt:
			{
				WorkFlags.Set(ml::WorkFlag_TimeoutExempt);

				break;
			}
			case ml::WorkEventType_RaiseException:
			{
				WorkFlags.Set(ml::WorkFlag_HasException);
				ExceptionWID = Event.WID;

				break;
			}
			case ml::WorkEventType_SetNoUpdateWhenPaused:
			{
				WorkFlags.Set(ml::WorkFlag_NoUpdateWhenPaused);

				break;
			}
			case ml::WorkEventType_Pause:
			{
				WorkFlags.Set(ml::WorkFlag_Paused);
				OnPauseTrigger(true, Event.Reason);

				break;
			}
			case ml::WorkEventType_SystemPause:
			{
				if (not WorkFlags.Test(ml::WorkFlag_SystemPauseExempt))
				{
					WorkFlags.Set(ml::WorkFlag_SystemPaused);
				}

				break;
			}
			case ml::WorkEventType_SystemUnpause:
			{
				if (not WorkFlags.Test(ml::WorkFlag_SystemPauseExempt))
				{
					WorkFlags.Clear(ml::WorkFlag_SystemPaused);
				}

				break;
			}
			case ml::WorkEventType_SetSystemPauseExempt:
			{
				WorkFlags.Set(ml::WorkFlag_SystemPauseExempt);

				break;
			}
			case ml::WorkEventType_Unpause:
			{
				WorkFlags.Clear(ml::WorkFlag_Paused);
				OnPauseTrigger(false, Event.Reason);

				break;
			}
		}
	}

	if (HasException())
	{
		if (StandbyExceptionRetry(ExceptionWID))
		{
			if (ml::WorkObj* ExceptionWork = ml::WorkRootState::GetWork(ExceptionWID))
			{
				ExceptionWork->SetEvent(ml::WorkEventType_Shutdown);
			}

			ExceptionWID = ml::WID();
			WorkFlags.Clear(ml::WorkFlag_HasException);
		}
	}
	else
	{
		switch (StandbyState)
		{
			case ml::WorkStandbyState_Init:
			{
				if (not StandbyInit())
				{
					break;
				}
				else
				{
					[[fallthrough]];
				}
			}
			case ml::WorkStandbyState_Login:
			{
				if (not StandbyLogin())
				{
					break;
				}
				else
				{
					[[fallthrough]];
				}
			}
			case ml::WorkStandbyState_Run:
			{
				if (not StandbyRun())
				{
					break;
				}
				else
				{
					[[fallthrough]];
				}
			}
			case ml::WorkStandbyState_Logout:
			{
				if (not StandbyLogout())
				{
					break;
				}
				else
				{
					[[fallthrough]];
				}
			}
			case ml::WorkStandbyState_Shutdown:
			{
				if (not StandbyShutdown())
				{
					break;
				}
				else
				{
					[[fallthrough]];
				}
			}
			case ml::WorkStandbyState_Destruct:
			{
				if (not StandbyDestruct())
				{
					break;
				}
			}
		}
	}
}

void ml::WorkObj::Update()
{
}

void ml::WorkObj::Render()
{
}

void ml::WorkObj::RenderAfter()
{
}

void ml::WorkObj::Tail()
{
}

void ml::WorkObj::EndFrame()
{
}

bool ml::WorkObj::StandbyInit()
{
	mm::Log::Debug(Name, "Standby Init");

	StandbyState = ml::WorkStandbyState_Login;

	ResetTimeout();

	return true;
}

bool ml::WorkObj::StandbyLogin()
{
	mm::Log::Debug(Name, "Standby Login");

	StandbyState = ml::WorkStandbyState_Run;

	ResetTimeout();

	return true;
}

bool ml::WorkObj::StandbyRun()
{
	if (not WorkFlags.Test(ml::WorkFlag_ShuttingDown))
	{
		return false;
	}

	StandbyState = ml::WorkStandbyState_Logout;

	ResetTimeout();

	return true;
}

bool ml::WorkObj::StandbyLogout()
{
	mm::Log::Debug(Name, "Standby Logout");

	StandbyState = ml::WorkStandbyState_Shutdown;

	ResetTimeout();

	return true;
}

bool ml::WorkObj::StandbyShutdown()
{
	mm::Log::Debug(Name, "Standby Shutdown");

	StandbyState = ml::WorkStandbyState_Destruct;

	ResetTimeout();

	return true;
}

bool ml::WorkObj::StandbyDestruct()
{
	mm::Log::Debug(Name, "Standby Destruct");

	return false;
}

bool ml::WorkObj::StandbyExceptionRetry(ml::WID InExceptionWID)
{
	return true;
}

void ml::WorkObj::OnPauseTrigger(bool bInPause, const char* InReason)
{
}

ml::WorkStandbyState ml::WorkObj::GetStandbyState() const
{
	return StandbyState;
}

ml::WID ml::WorkObj::GetWID() const
{
	return WID;
}

const char* ml::WorkObj::GetName() const
{
	return Name;
}

bool ml::WorkObj::HasException() const
{
	if (WorkFlags.Test(ml::WorkFlag_HasException))
	{
		return true;
	}

	for (const ml::WorkEvent& Event : Events)
	{
		if (Event.Type == ml::WorkEventType_RaiseException)
		{
			return true;
		}
	}

	return false;
}

bool ml::WorkObj::IsShuttingDown() const
{
	return bShutdownRequested or WorkFlags.Test(ml::WorkFlag_ShuttingDown);
}

bool ml::WorkObj::IsRunning() const
{
	if (HasException())
	{
		return false;
	}

	return StandbyState == ml::WorkStandbyState_Run or StandbyState == ml::WorkStandbyState_Logout;
}

bool ml::WorkObj::ShouldUpdate() const
{
	if (not IsRunning())
	{
		return false;
	}

	if (WorkFlags.Test(ml::WorkFlag_SystemPaused))
	{
		return false;
	}

	if (WorkFlags.TestAll(ml::WorkFlag_NoUpdateWhenPaused, ml::WorkFlag_Paused))
	{
		return false;
	}

	if (not WorkFlags.Test(ml::WorkFlag_UpdateWhenShuttingDown))
	{
		if (bShutdownRequested or WorkFlags.Test(ml::WorkFlag_ShuttingDown))
		{
			return false;
		}
	}

	return true;
}

void ml::WorkObj::ResetTimeout()
{
	TimeoutClock = mm::Time::GetNowTicks();
}

ml::WorkObj* ml::WorkObj::GetParent() const
{
	return Parent;
}

mm::FixedList<ml::WorkObj*>& ml::WorkObj::GetChildren()
{
	return Children;
}

const mm::FixedList<ml::WorkObj*>& ml::WorkObj::GetChildren() const
{
	return Children;
}

void ml::WorkObj::AddChild(ml::WorkObj* InChild, bool bInTopPriority)
{
	if (bInTopPriority)
	{
		Children.AddFront(InChild);
	}
	else
	{
		Children.InsertWhere([ChildPriority = InChild->Priority](const ml::WorkObj* IterWork)
		{
			return ChildPriority >= IterWork->Priority;
		}, InChild);
	}

	InChild->Parent = this;
}

void ml::WorkObj::RemoveChild(ml::WorkObj* InChild)
{
	Children.Remove(InChild);
}

void ml::WorkObj::SetEvent(ml::WorkEvent InEvent, bool bSetSelf, bool bSetChildren)
{
	if (bSetSelf)
	{
		if (InEvent.Type == ml::WorkEventType_Shutdown)
		{
			WorkFlags.Set(ml::WorkFlag_ShuttingDown);
		}
		else
		{
			Events.PushBack(InEvent);
		}
	}

	if (bSetChildren)
	{
		for (ml::WorkObj* Child : Children)
		{
			Child->SetEvent(InEvent);
		}
	}
}
