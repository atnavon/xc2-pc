#include "MotionStreamManager.h"

#include "MemoryManager.h"
#include "SkipManager.h"
#include "StreamPackMemory.h"

#include "mm/InlineString.h"

event::MotionStreamManager::MotionStreamManager()
{
}

event::MotionStreamManager::~MotionStreamManager()
{
	mm::SafeDelete(event::Mem_System, PackMemory);
}

void event::MotionStreamManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::MotionStreamManager::Clear()
{
	mm::SafeDelete(event::Mem_System, PackMemory);

	Flags.Clear();
}

void event::MotionStreamManager::Update()
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	if (not PackMemory)
	{
		return;
	}

	bool bPause = Flags.Test(event::MotionStreamManagerFlag_Pause);
	bool bStart = Flags.Test(event::MotionStreamManagerFlag_Start);

	if (bPause == bStart)
	{
		if (bStart)
		{
			Flags.Clear(event::MotionStreamManagerFlag_Pause);
		}
		else
		{
			Flags.Set(event::MotionStreamManagerFlag_Pause);
		}
	}

	if (not Flags.Test(event::MotionStreamManagerFlag_Pause))
	{
		PackMemory->Update();
	}
}

void event::MotionStreamManager::Setup()
{
	PackMemory = mm::New<event::StreamPackMemory>(MM_TAG_ALLOC(event::Mem_System));

	Flags.Set(event::MotionStreamManagerFlag_Pause);
}

void event::MotionStreamManager::Start()
{
	if (PackMemory)
	{
		Flags.Set(event::MotionStreamManagerFlag_Start);
	}
}

void event::MotionStreamManager::Stop()
{
	if (PackMemory)
	{
		PackMemory->Stop();
	}
}

void event::MotionStreamManager::LoadStream(const char* InName)
{
	if (PackMemory)
	{
		mm::Str128 HeaderPath = mm::Str128::Format("/event/stm/%s.motstm", InName);
		mm::Str128 DataPath = mm::Str128::Format("/event/stm/%s.motstm_data", InName);

		PackMemory->LoadStream(InName, HeaderPath, DataPath);
	}
}

void event::MotionStreamManager::ChangeStream(const char* InName)
{
	if (PackMemory)
	{
		PackMemory->ChangeStream(InName);
	}
}

const void* event::MotionStreamManager::Address(const char* InPath, uint32* OutSize) const
{
	if (PackMemory)
	{
		return PackMemory->Address(InPath, OutSize);
	}

	return nullptr;
}

void event::MotionStreamManager::Free(const void* InAddress) const
{
	if (PackMemory)
	{
		PackMemory->Free(InAddress);
	}
}

bool event::MotionStreamManager::IsLoadingCut(float InFrame) const
{
	if (PackMemory)
	{
		return PackMemory->IsLoadingCut(InFrame);
	}

	return false;
}

bool event::MotionStreamManager::IsBusy() const
{
	if (PackMemory)
	{
		return PackMemory->IsBusy();
	}

	return false;
}
