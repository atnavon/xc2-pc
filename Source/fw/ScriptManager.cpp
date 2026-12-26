#include "ScriptManager.h"

#include "IScriptEvent.h"

#include "mm/Path.h"

#include "vm/Script.h"

fw::ScriptManager::ScriptManager(uint32 InCapacity)
{
	vm::Init();

	Scripts.Initialize(fw::Mem_Proc, InCapacity);
}

fw::ScriptManager::~ScriptManager()
{
	Finalize();

	vm::Fini();
}

bool fw::ScriptManager::Initialize()
{
	return true;
}

bool fw::ScriptManager::Finalize()
{
	if (not IsFinalized())
	{
		for (uint32 i = 0; i < Scripts.GetSize(); ++i)
		{
			DestroyScript(i, true);
		}
	}

	return true;
}

void fw::ScriptManager::AddEvent(fw::IScriptEvent* InEvent)
{
	if (not Events.Contains(InEvent))
	{
		Events.Add(InEvent);
	}
}

void fw::ScriptManager::RemoveEvent(fw::IScriptEvent* InEvent)
{
	Events.Remove(InEvent);
}

void fw::ScriptManager::NotifyEvent(uint32 InIndex, fw::ScriptState InState)
{
	for (uint32 i = 0; i < Events.GetSize(); ++i)
	{
		Events[i]->IScriptEvent_ScriptEvent(InIndex, InState);
	}
}

void fw::ScriptManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsFinalized())
	{
		return;
	}

	vm::Exec();

	for (fw::Script& Script : Scripts)
	{
		Script.Execute();
	}
}

void fw::ScriptManager::SetScriptMemHandle(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
}

void fw::ScriptManager::CreateScript(uint32 InIndex, uint32 InSize)
{
	void* Buffer = mm::Malloc(MM_TAG_ALLOC(MemHandle), InSize);

	Scripts[InIndex].Initialize(this, InIndex, Buffer, InSize);
}

void fw::ScriptManager::DestroyScript(uint32 InIndex, bool bInFree)
{
	Scripts[InIndex].Finalize();

	if (bInFree)
	{
		if (void* Buffer = Scripts[InIndex].GetBuffer())
		{
			mm::Free(MemHandle, Buffer);

			Scripts[InIndex].ClearBuffer();
		}
	}
}

void fw::ScriptManager::LoadScript(uint32 InIndex, const char* InName, uint32 InPriority)
{
	mm::Str256 Path = MakeFullPath(InName);

	Scripts[InIndex].Load(Path, InPriority);
}

mm::Str256 fw::ScriptManager::MakeFullPath(const char* InName)
{
	mm::Str64 FileName = mm::Path::GetFileNameWithoutExtension(InName);
	mm::Str256 Path = mm::Str256::Format("%s%s.sb", RootPath, FileName);
	uint32 FileNameIndex = mm::Path::FindFileNameIndex(Path);

	if (FileNameIndex != NO_INDEX)
	{
		for (uint32 i = FileNameIndex; i < Path.GetLength(); ++i)
		{
			Path[i] = mm::String::Lower(Path[i]);
		}
	}

	return Path;
}

fw::Script& fw::ScriptManager::GetScript(uint32 InIndex)
{
	return Scripts[InIndex];
}
