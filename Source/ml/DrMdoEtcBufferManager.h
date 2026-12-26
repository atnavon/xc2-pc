#pragma once

#include "ml.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(ml)

class DrMdoEtcBufferManager : public mm::NoCopy
{
public:
	explicit DrMdoEtcBufferManager(ml::DrManager* InDrawManager, uint32 InBufferMax, uint32 InBufferSize);
	~DrMdoEtcBufferManager();
	void BeginUpdate();
	void EndUpdate();
	uint16 AllocUniformBlock(uint32 InSize, void*& OutAddress);
	uint16 AllocStorageBuffer(uint32 InSize, void*& OutAddress);
	void BindUniformBlock(uint32 InIndex, uint32 InLocation);
	void BindStorageBuffer(uint32 InIndex, uint32 InLocation, uint32 InOffset, uint32 InSize);
	uint16 GetEntryCount() const;

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrMdoEtcBufferManagerEntry* Entries = nullptr;
	uint32 EntryCount = 0;
	uint32 EntryMax = 0;
	uint32 UsedSize = 0;
	grlib::Buffer2 Buffer;
	void* WorkBuffer = nullptr;
};

struct DrMdoEtcBufferManagerEntry
{
	uint32 Offset;
	uint32 Size;
};

MM_NAMESPACE_END()
