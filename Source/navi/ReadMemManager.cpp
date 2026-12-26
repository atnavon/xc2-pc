#include "ReadMemManager.h"

#include "mm/MemManager.h"

navi::ReadMemManager::ReadMemManager(void* InBuffer, uint32 InBufferSize, mm::MemHandle InMemHandle)
{
	uint32 ReadBufferCount = 38;

	MemHandle = InMemHandle;
	BufferMemHandle = mm::MemManager::CreateSection(InMemHandle, InBuffer, InBufferSize, "NAVI READ", mm::MemSectionFlag_BestEffort);
	BufferObjs = mm::NewN<navi::ReadBuffer>(MM_TAG_ALLOC(InMemHandle), ReadBufferCount);
	BufferObjCount = ReadBufferCount;

	for (uint32 i = 0; i < ReadBufferCount; ++i)
	{
		FreeBufferObjs.Add(&BufferObjs[i]);
	}
}

navi::ReadMemManager::~ReadMemManager()
{
	mm::DeleteN(MemHandle, BufferObjs, BufferObjCount);
	mm::DeleteMemSection(BufferMemHandle);
}

navi::ReadBuffer* navi::ReadMemManager::GetBufferObject(uint32 InSize)
{
	if (FreeBufferObjs.IsEmpty())
	{
		return nullptr;
	}

	void* Buffer = mm::Malloc(MM_TAG_ALLOC(BufferMemHandle), InSize);

	if (not Buffer)
	{
		return nullptr;
	}

	navi::ReadBuffer* BufferObj = *FreeBufferObjs.Back();

	BufferObj->Buffer = Buffer;
	BufferObj->Size = InSize;

	FreeBufferObjs.Remove(BufferObj);
	UsedBufferObjs.Add(BufferObj);

	return BufferObj;
}

void navi::ReadMemManager::FreeBufferObject(navi::ReadBuffer* InBufferObj)
{
	mm::SafeFree(BufferMemHandle, InBufferObj->Buffer);

	InBufferObj->Size = 0;

	UsedBufferObjs.Remove(InBufferObj);
	FreeBufferObjs.Add(InBufferObj);
}
