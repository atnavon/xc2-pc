#include "MemoryManager.h"

#include "Manager.h"

#include "gf/GfGameEvent.h"

#include "mm/MemManager.h"

event::MemoryManager::MemoryManager()
{
}

event::MemoryManager::~MemoryManager()
{
}

void event::MemoryManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Login();

			break;
		}
		case event::MessageType_Logout:
		{
			Clear();

			break;
		}
	}
}

void event::MemoryManager::Create()
{
	event::Mem_Static = mm::CreateMemSection(GfGameEvent::GetMem(), 0x10000, "EvStatic", mm::MemSectionFlag_Multithread | mm::MemSectionFlag_BlockAllocator);
	event::Mem_System = mm::CreateMemSection(GfGameEvent::GetMem(), 0x4EB000, "EvSys", mm::MemSectionFlag_Multithread);
	event::Mem_Resource = mm::CreateMemSection(GfGameEvent::GetMem(), 0x1600000, "EvRes", mm::MemSectionFlag_Multithread | mm::MemSectionFlag_BlockAllocator);
	event::Mem_Stream = mm::CreateMemSection(GfGameEvent::GetMem(), 0xA00000, "EvMotstm", mm::MemSectionFlag_Multithread | mm::MemSectionFlag_BlockAllocator);
}

void event::MemoryManager::Destroy()
{
	mm::SafeDeleteMemSection(event::Mem_Stream);
	mm::SafeDeleteMemSection(event::Mem_Resource);
	mm::SafeDeleteMemSection(event::Mem_System);
	mm::SafeDeleteMemSection(event::Mem_Static);
}

void event::MemoryManager::Login()
{
	uint32 NewMode = 0;

	if (mm::String::Equals(event::Manager::Get().GetEventName(), "bf07380100"))
	{
		NewMode = 1;
	}

	if (Mode != NewMode)
	{
		mm::SafeDeleteMemSection(event::Mem_Stream);
		mm::SafeDeleteMemSection(event::Mem_Resource);

		uint32 ResourceMemSize = 0;
		uint32 MotionStreamMemSize = 0;

		switch (NewMode)
		{
			case 0:
				ResourceMemSize = 0x1600000;
				MotionStreamMemSize = 0xA00000;
				break;
			case 1:
				ResourceMemSize = 0xF00000;
				MotionStreamMemSize = 0x1100000;
				break;
		}

		event::Mem_Resource = mm::CreateMemSection(GfGameEvent::GetMem(), ResourceMemSize, "EvRes", mm::MemSectionFlag_Multithread | mm::MemSectionFlag_BlockAllocator);
		event::Mem_Stream = mm::CreateMemSection(GfGameEvent::GetMem(), MotionStreamMemSize, "EvMotstm", mm::MemSectionFlag_Multithread | mm::MemSectionFlag_BlockAllocator);
		Mode = NewMode;
	}

	Clear();
}

void event::MemoryManager::Clear()
{
	for (const char* PinnedString : PinnedStrings)
	{
		mm::Free(event::Mem_System, PinnedString);
	}

	PinnedStrings.Clear();
}

const char* event::MemoryManager::CreatePinnedString(const char* InString)
{
	if (not InString)
	{
		return nullptr;
	}

	if (mm::String::IsEmpty(InString))
	{
		return "";
	}

	uint32 Length = mm::String::Length(InString);
	char* PinnedString = mm::MallocN<char>(MM_TAG_ALLOC(event::Mem_System), Length + 1);

	mm::String::Copy(PinnedString, Length + 1, InString, Length);

	PinnedStrings.Add(PinnedString);

	return PinnedString;
}

void event::MemoryManager::DestroyPinnedString(const char* InString)
{
	if (not InString)
	{
		return;
	}

	if (mm::String::IsEmpty(InString))
	{
		return;
	}

	if (not PinnedStrings.Remove(InString))
	{
		return;
	}

	mm::Free(event::Mem_System, InString);
}

bool event::MemoryManager::IsActive() const
{
	if (event::Mem_Stream)
	{
		mm::MemInfo MemInfo;

		mm::MemManager::GetMemInfo(event::Mem_Stream, MemInfo);

		if (MemInfo.AllocCount > 0)
		{
			return true;
		}
	}

	if (event::Mem_Resource)
	{
		mm::MemInfo MemInfo;

		mm::MemManager::GetMemInfo(event::Mem_Resource, MemInfo);

		if (MemInfo.AllocCount > 0)
		{
			return true;
		}
	}

	return false;
}
