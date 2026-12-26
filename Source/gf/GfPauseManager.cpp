#include "GfPauseManager.h"

#include "GfEventManager.h"

void GfPauseManager::Update()
{
	if (not This)
	{
		return;
	}

	if (This->PendingAddHandles.IsEmpty() and This->PendingDestroyHandles.IsEmpty())
	{
		return;
	}

	for (GfPauseHandle Handle : This->PendingAddHandles)
	{
		This->Handles.Add(Handle);
	}

	This->PendingAddHandles.Clear();

	for (GfPauseHandle Handle : This->PendingDestroyHandles)
	{
		This->PausePool.Free(This->PausePool.GetItem(Handle.Index));
		This->Handles.Remove(Handle);
	}

	This->PendingDestroyHandles.Clear();
	This->PauseFlags = This->CalcPauseFlags();

	GfEventManager::CallPause((This->PauseFlags ^ This->PrevPauseFlags) & This->PrevPauseFlags, (This->PauseFlags ^ This->PrevPauseFlags) & This->PauseFlags);

	This->PrevPauseFlags = This->PauseFlags;
}

bool GfPauseManager::IsPause(GfPauseFlags InFlags)
{
	return (This->PauseFlags & InFlags) == InFlags;
}

GfPauseHandle GfPauseManager::ReqPause(GfPauseFlags InPauseFlags)
{
	GfPauseHandle Handle = CreateHandle(InPauseFlags);

	This->PendingAddHandles.Add(Handle);
	This->PauseFlags = This->CalcPauseFlags();

	return Handle;
}

void GfPauseManager::DestroyPause(GfPauseHandle InHandle)
{
	if (not InHandle)
	{
		return;
	}

	This->PendingDestroyHandles.Add(InHandle);
}

GfPauseHandle GfPauseManager::CreateHandle(GfPauseFlags InPauseFlags)
{
	GfPauseFlags* FlagsPtr = This->PausePool.Allocate();

	*FlagsPtr = InPauseFlags;

	return This->CreateHandleByIndex(This->PausePool.GetIndex(FlagsPtr));
}

GfPauseManager::GfPauseManager()
{
}

GfPauseManager::~GfPauseManager()
{
	while (not This->Handles.IsEmpty())
	{
		GfSleepTicks();
	}

	This->PauseFlags = GfPauseFlag_None;
}

GfPauseHandle GfPauseManager::CreateHandleByIndex(uint32 InIndex)
{
	GfPauseHandle Handle;

	Handle.Index = InIndex;
	Handle.Counter = HandleCounter.Next();

	return Handle;
}

GfPauseFlags GfPauseManager::CalcPauseFlags() const
{
	GfPauseFlags Flags = GfPauseFlag_None;

	for (GfPauseHandle Handle : Handles)
	{
		Flags |= *PausePool.GetItem(Handle.Index);
	}

	for (GfPauseHandle Handle : PendingAddHandles)
	{
		Flags |= *PausePool.GetItem(Handle.Index);
	}

	return Flags;
}
