#include "Script.h"

#include "ScriptManager.h"

#include "ml/DeviceFile.h"

#include "mm/Path.h"

#include "vm/Script.h"

void fw::Script::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.FileHandle != FileHandle)
	{
		return;
	}

	Flags.Clear(fw::ScriptFlag_Loading);

	if (InInfo.Result != ml::DeviceFileResult_ReadSuccess or not InInfo.Size)
	{
		Flags.Set(fw::ScriptFlag_LoadError);
	}
	else
	{
		Flags.Set(fw::ScriptFlag_Loaded);
	}

	FileHandle = nullptr;

	Manager->NotifyEvent(Index, Flags.Test(fw::ScriptFlag_Loaded) ? fw::ScriptState_Starting : fw::ScriptState_Empty);
}

void fw::Script::Initialize(fw::ScriptManager* InManager, uint32 InIndex, void* InBuffer, uint32 InBufferSize)
{
	Clear();

	Manager = InManager;
	Index = InIndex;
	Buffer = InBuffer;
	BufferSize = InBufferSize;
}

void fw::Script::Finalize()
{
	if (Flags.Test(fw::ScriptFlag_Linked) and Buffer)
	{
		vm::Script* Script = mm::Cast<vm::Script>(Buffer);

		vm::Unlink(Script);
	}
	else if (FileHandle)
	{
		ml::DeviceFile::CancelAsync(FileHandle);

		FileHandle = nullptr;
	}

	Clear();
}

void fw::Script::Update()
{
	vm::Script* Script = mm::Cast<vm::Script>(Buffer);

	if (vm::ThreadIsFinish(Script))
	{
		Flags.Clear(fw::ScriptFlag_Active);
		State = fw::ScriptState_Finished;

		Manager->NotifyEvent(Index, fw::ScriptState_Finished);
	}
}

void fw::Script::Clear()
{
	Path.Clear();
	FileName.Clear();
	State = fw::ScriptState_Empty;
	Flags.Clear();
	FileHandle = nullptr;
}

void fw::Script::Load(const char* InPath, uint32 InPriority)
{
	if (not Path.Equals(InPath))
	{
		Finalize();

		ml::DeviceFileReadParams ReadParams;

		ReadParams.Buffer = Buffer;
		ReadParams.BufferSize = BufferSize;

		FileHandle = ml::DeviceFile::ReadAsync(InPath, ReadParams, this, InPriority);

		if (FileHandle)
		{
			Path = InPath;
			FileName = mm::Path::FindFileName(InPath);
			Flags.Set(fw::ScriptFlag_Loading);
			State = fw::ScriptState_Starting;
		}
	}
	else
	{
		Relink();
	}
}

void fw::Script::ClearBuffer()
{
	Buffer = nullptr;
}

void fw::Script::WaitLoad()
{
	if (not Flags.Test(fw::ScriptFlag_Loaded))
	{
		return;
	}

	if (not Flags.Test(fw::ScriptFlag_Starting))
	{
		return;
	}

	if (not Flags.Test(fw::ScriptFlag_Linked))
	{
		vm::Script* Script = mm::Cast<vm::Script>(Buffer);

		if (vm::Link(Script, FileName))
		{
			vm::Start(Script);

			Flags.Set(fw::ScriptFlag_Linked);
			Flags.Set(fw::ScriptFlag_Active);

			Manager->NotifyEvent(Index, fw::ScriptState_Started);
		}
	}

	State = fw::ScriptState_Started;
}

void fw::Script::Relink()
{
	Unlink();

	Flags.Clear(fw::ScriptFlag_Loading);
	Flags.Clear(fw::ScriptFlag_Starting);
	Flags.Clear(fw::ScriptFlag_Linked);
	Flags.Clear(fw::ScriptFlag_LoadError);
	Flags.Set(fw::ScriptFlag_Loaded);
	State = fw::ScriptState_Starting;
}

void fw::Script::Unlink()
{
	if (not Flags.Test(fw::ScriptFlag_Linked))
	{
		return;
	}

	if (not Buffer)
	{
		return;
	}

	vm::Script* Script = mm::Cast<vm::Script>(Buffer);

	vm::Unlink(Script);
}

void fw::Script::Start()
{
	if (Flags.Test(fw::ScriptFlag_Starting))
	{
		return;
	}

	Flags.Set(fw::ScriptFlag_Starting);

	if (Flags.Test(fw::ScriptFlag_Loaded))
	{
		Execute();
	}
}

void fw::Script::Execute()
{
	if (not Buffer)
	{
		return;
	}

	if (State == fw::ScriptState_Started)
	{
		Update();
	}
	else if (State == fw::ScriptState_Starting)
	{
		WaitLoad();
	}
}

void* fw::Script::GetBuffer() const
{
	return Buffer;
}

bool fw::Script::IsLoading() const
{
	return Flags.Test(fw::ScriptFlag_Loading);
}

bool fw::Script::IsLoaded() const
{
	return Flags.Test(fw::ScriptFlag_Loaded);
}

bool fw::Script::IsLoadError() const
{
	return Flags.Test(fw::ScriptFlag_LoadError);
}

bool fw::Script::IsActive() const
{
	return Flags.Test(fw::ScriptFlag_Active);
}

bool fw::Script::IsFinish() const
{
	return State == fw::ScriptState_Finished;
}

bool fw::Script::IsEmpty() const
{
	return State == fw::ScriptState_Empty;
}
