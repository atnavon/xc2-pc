#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrMdoSeamReadBufferFlag : uint8
{
	DrMdoSeamReadBufferFlag_Active,
	DrMdoSeamReadBufferFlag_Reading,
	DrMdoSeamReadBufferFlag_Unreferenced,
	DrMdoSeamReadBufferFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoSeamReadBufferFlag, DrMdoSeamReadBufferFlags);

struct DrMdoSeamReadBuffer
{
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamReadBuffer);
	void* Buffer;
	uint32 Size;
	ml::DrMdoSeamReadBufferFlags Flags;
};

class DrMdoSeamReadMemManager : public mm::NoCopy
{
public:
	DrMdoSeamReadMemManager();
	~DrMdoSeamReadMemManager();
	void Initialize(uint32 InBufferCount, mm::MemHandle InMemHandle, uint32 InBufferSize);
	void Finalize();
	ml::DrMdoSeamReadBuffer* GetBufferObj(uint32 InSize);
	void FreeBufferObj(ml::DrMdoSeamReadBuffer* InBufferObj);

private:
	mm::IntrusiveList<ml::DrMdoSeamReadBuffer> UsedBufferObjs;
	mm::IntrusiveList<ml::DrMdoSeamReadBuffer> FreeBufferObjs;
	ml::DrMdoSeamReadBuffer* BufferObjs = nullptr;
	uint32 BufferObjCount = 0;
	mm::MemHandle BufferMemHandle;
};

MM_NAMESPACE_END()
