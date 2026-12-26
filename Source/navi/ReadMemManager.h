#pragma once

#include "navi.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(navi)

struct ReadBuffer
{
	MM_INTRUSIVE_LIST_OBJ(navi::ReadBuffer);
	void* Buffer;
	uint32 Size;
};

class ReadMemManager : public mm::NoCopy
{
public:
	explicit ReadMemManager(void* InBuffer, uint32 InBufferSize, mm::MemHandle InMemHandle);
	~ReadMemManager();
	navi::ReadBuffer* GetBufferObject(uint32 InSize);
	void FreeBufferObject(navi::ReadBuffer* InBufferObj);

private:
	mm::IntrusiveList<navi::ReadBuffer> UsedBufferObjs;
	mm::IntrusiveList<navi::ReadBuffer> FreeBufferObjs;
	navi::ReadBuffer* BufferObjs = nullptr;
	uint32 BufferObjCount = 0;
	mm::MemHandle MemHandle;
	mm::MemHandle BufferMemHandle;
};

MM_NAMESPACE_END()
