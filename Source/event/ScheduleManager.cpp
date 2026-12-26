#include "ScheduleManager.h"

#include "FrameManager.h"
#include "Manager.h"
#include "Scheduler.h"

#include "gf/GfGameParty.h"

event::ScheduleManager::ScheduleManager()
{
}

event::ScheduleManager::~ScheduleManager()
{
}

void event::ScheduleManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Init();
			Play(event::ScheduleOrder_Enter, GfObjHandle());

			Flags.Set(event::ScheduleManagerFlag_Enter);

			break;
		}
		case event::MessageType_StartScene:
		{
			if (not Flags.Test(event::ScheduleManagerFlag_Idle))
			{
				Play(event::ScheduleOrder_Idle, GfObjHandle());

				Flags.Set(event::ScheduleManagerFlag_Idle);
			}

			break;
		}
		case event::MessageType_ClearFirst:
		{
			if (not Flags.Test(event::ScheduleManagerFlag_Leave))
			{
				Play(event::ScheduleOrder_Leave, GfObjHandle());

				Flags.Set(event::ScheduleManagerFlag_Leave);
			}

			break;
		}
		case event::MessageType_UpdateAlways:
		{
			Update();

			break;
		}
	}
}

void event::ScheduleManager::Update()
{
	float RenderDeltaFrame = event::FrameManager::Get().GetFrameInfo().RenderDeltaFrame;

	if (RenderDeltaFrame > 0.0f)
	{
		for (event::Scheduler* Scheduler : Schedulers)
		{
			Scheduler->Update();
		}
	}

	for (auto Iter = Schedulers.Iter(); Iter; ++Iter)
	{
		event::Scheduler* IterScheduler = *Iter;

		if (IterScheduler->IsDestroy())
		{
			Iter.RemoveCurrent();

			mm::Delete(event::Mem_System, IterScheduler);
		}
	}
}

void event::ScheduleManager::Init()
{
	if (GfObjHandle TalkNpcObjHandle = event::Manager::Get().GetTalkNpcObjHandle())
	{
		Push(TalkNpcObjHandle, event::Manager::Get().GetTalkNpcTurnType());
	}

	if (GfObjHandle LeaderObjHandle = GfGameParty::GetLeader())
	{
		Push(LeaderObjHandle, 0);
	}

	Flags.Clear();
}

void event::ScheduleManager::Destroy()
{
	for (event::Scheduler* Scheduler : Schedulers)
	{
		mm::Delete(event::Mem_System, Scheduler);
	}

	Schedulers.Clear();
}

void event::ScheduleManager::Push(GfObjHandle InGameObjHandle, uint32 InTurnType)
{
	for (auto Iter = Schedulers.Iter(); Iter; ++Iter)
	{
		event::Scheduler* IterScheduler = *Iter;

		if (IterScheduler->GetGameObjHandle() == InGameObjHandle)
		{
			event::Scheduler* Scheduler = mm::New<event::Scheduler>(MM_TAG_ALLOC(event::Mem_System), IterScheduler, InTurnType);

			Iter.RemoveCurrent();

			Schedulers.Add(Scheduler);

			mm::Delete(event::Mem_System, IterScheduler);

			return;
		}
	}

	event::Scheduler* Scheduler = mm::New<event::Scheduler>(MM_TAG_ALLOC(event::Mem_System), InGameObjHandle, InTurnType);

	Schedulers.Add(Scheduler);
}

void event::ScheduleManager::Play(event::ScheduleOrder InOrder, GfObjHandle InGameObjHandle)
{
	if (InGameObjHandle)
	{
		if (event::Scheduler* Scheduler = FindScheduler(InGameObjHandle))
		{
			Scheduler->Play(InOrder);
		}
	}
	else
	{
		for (event::Scheduler* Scheduler : Schedulers)
		{
			Scheduler->Play(InOrder);
		}
	}
}

void event::ScheduleManager::SetUse(event::ScheduleUseFlag InFlag, bool bInEnable, GfObjHandle InGameObjHandle)
{
	if (event::Scheduler* Scheduler = FindScheduler(InGameObjHandle))
	{
		Scheduler->SetUse(InFlag, bInEnable);
	}
}

event::Scheduler* event::ScheduleManager::FindScheduler(GfObjHandle InGameObjHandle) const
{
	for (event::Scheduler* Scheduler : Schedulers)
	{
		if (Scheduler->GetGameObjHandle() == InGameObjHandle)
		{
			return Scheduler;
		}
	}

	return nullptr;
}

bool event::ScheduleManager::IsPlay(event::ScheduleOrder InOrder, GfObjHandle InGameObjHandle) const
{
	if (InGameObjHandle)
	{
		if (event::Scheduler* Scheduler = FindScheduler(InGameObjHandle))
		{
			if (Scheduler->IsPlay(InOrder))
			{
				return true;
			}
		}
	}
	else
	{
		for (event::Scheduler* Scheduler : Schedulers)
		{
			if (Scheduler->IsPlay(InOrder))
			{
				return true;
			}
		}
	}

	return false;
}
