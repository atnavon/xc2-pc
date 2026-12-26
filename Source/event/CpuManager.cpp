#include "CpuManager.h"

event::CpuManager::CpuManager()
{
	Timer.Start();
}

event::CpuManager::~CpuManager()
{
}

void event::CpuManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			End();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
		case event::MessageType_TailAlways:
		{
			Tail();

			break;
		}
	}
}

void event::CpuManager::Update()
{
	if (IsPause())
	{
		return;
	}

	if (not Flags.Test(event::CpuManagerFlag_Start))
	{
		return;
	}

	NextFrame = mm::Math::Max(CalcCpuFrame() - StartFrame, 0.0);
}

void event::CpuManager::Tail()
{
	if (IsPause())
	{
		return;
	}

	if (not Flags.Test(event::CpuManagerFlag_Start))
	{
		return;
	}

	Frame = NextFrame;
}

void event::CpuManager::Start()
{
	Frame = 0.0f;
	NextFrame = 0.0f;
	Flags.Set(event::CpuManagerFlag_Start);
	StartFrame = CalcCpuFrame();
}

void event::CpuManager::End()
{
	Flags.Clear();
	Frame = 0.0f;
	NextFrame = 0.0f;
}

void event::CpuManager::Pause(bool bInEnable)
{
	if (not Flags.Test(event::CpuManagerFlag_Start))
	{
		return;
	}

	if (Flags.Set(event::CpuManagerFlag_Pause, bInEnable))
	{
		if (IsPause())
		{
			PauseFrame = CalcCpuFrame();
		}
		else
		{
			StartFrame = mm::Math::Max(StartFrame + (CalcCpuFrame() - PauseFrame), 0.0f);
		}
	}
}

void event::CpuManager::SetBackground(bool bInEnable)
{
	if (not Flags.Test(event::CpuManagerFlag_Start))
	{
		return;
	}

	if (Flags.Set(event::CpuManagerFlag_Background, bInEnable))
	{
		if (IsPause())
		{
			PauseFrame = CalcCpuFrame();
		}
		else
		{
			StartFrame = mm::Math::Max(StartFrame + (CalcCpuFrame() - PauseFrame), 0.0f);
		}
	}
}

float event::CpuManager::CalcCpuFrame() const
{
	return mm::Math::Trunc(Timer.GetElapsedSec() * ml::FRAME_RATE);
}

float event::CpuManager::GetFrame() const
{
	return Frame;
}

bool event::CpuManager::IsPause() const
{
	return Flags.Test(event::CpuManagerFlag_Pause) or Flags.Test(event::CpuManagerFlag_Background);
}
