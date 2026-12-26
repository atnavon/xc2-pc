#include "DrMdoSeamReadMemManager.h"

#include "DrManager.h"

ml::DrMdoSeamReadMemManager::DrMdoSeamReadMemManager()
{
}

ml::DrMdoSeamReadMemManager::~DrMdoSeamReadMemManager()
{
	Finalize();
}

void ml::DrMdoSeamReadMemManager::Initialize(uint32 InBufferCount, mm::MemHandle InMemHandle, uint32 InBufferSize)
{
	BufferMemHandle = mm::CreateMemSection(InMemHandle, InBufferSize, "Seam read Buffer", mm::MemSectionFlag_BestEffort);
	BufferObjs = mm::NewN<ml::DrMdoSeamReadBuffer>(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()), InBufferCount);
	BufferObjCount = InBufferCount;

	for (uint32 i = 0; i < InBufferCount; ++i)
	{
		FreeBufferObjs.Add(&BufferObjs[i]);
	}
}

void ml::DrMdoSeamReadMemManager::Finalize()
{
	mm::SafeDeleteN(ml::DrManager::Get().GetWorkMem(), BufferObjs, BufferObjCount);
	mm::SafeDeleteMemSection(BufferMemHandle);
}

ml::DrMdoSeamReadBuffer* ml::DrMdoSeamReadMemManager::GetBufferObj(uint32 InSize)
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

	ml::DrMdoSeamReadBuffer* BufferObj = *FreeBufferObjs.Back();

	BufferObj->Buffer = Buffer;
	BufferObj->Size = InSize;
	BufferObj->Flags = ml::DrMdoSeamReadBufferFlag_Active;

	FreeBufferObjs.Remove(BufferObj);
	UsedBufferObjs.Add(BufferObj);

	return BufferObj;
}

void ml::DrMdoSeamReadMemManager::FreeBufferObj(ml::DrMdoSeamReadBuffer* InBufferObj)
{
	mm::SafeFree(BufferMemHandle, InBufferObj->Buffer);

	InBufferObj->Size = 0;
	InBufferObj->Flags.Clear();

	UsedBufferObjs.Remove(InBufferObj);
	FreeBufferObjs.Add(InBufferObj);
}
