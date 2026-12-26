#include "DrMdoEtcBufferManager.h"

#include "DrManager.h"

#include "grlib/Buffer2.h"
#include "grlib/State.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoEtcBufferManager::DrMdoEtcBufferManager(ml::DrManager* InDrawManager, uint32 InBufferMax, uint32 InBufferSize)
{
	DrawManager = InDrawManager;
	EntryMax = InBufferMax;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::DrMdoEtcBufferManagerEntry>(InBufferMax);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(InDrawManager->GetWorkMem()));

	Entries = Builder.AddMany<ml::DrMdoEtcBufferManagerEntry>(InBufferMax);

	Buffer.Initialize(InBufferSize, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write);
	Buffer.SetDebugName("Etc buffer");
}

ml::DrMdoEtcBufferManager::~DrMdoEtcBufferManager()
{
	Buffer.Finalize();

	mm::Free(DrawManager->GetWorkMem(), WorkBuffer);
}

void ml::DrMdoEtcBufferManager::BeginUpdate()
{
	EntryCount = 0;
	UsedSize = 0;
}

void ml::DrMdoEtcBufferManager::EndUpdate()
{
	if (UsedSize)
	{
		Buffer.Flush(0, UsedSize);
	}
}

uint16 ml::DrMdoEtcBufferManager::AllocUniformBlock(uint32 InSize, void*& OutAddress)
{
	MM_ASSERT(EntryCount < EntryMax);

	uint16 Index = EntryCount;
	uint32 Alignment = grlib::State::GetUniformBlockAlignment();

	UsedSize = mm::Math::AlignUp(UsedSize, Alignment);

	OutAddress = mm::Mem::Offset(Buffer.GetBuffer(), UsedSize);

	ml::DrMdoEtcBufferManagerEntry& Entry = Entries[EntryCount++];

	Entry.Offset = UsedSize;
	Entry.Size = InSize;

	UsedSize += InSize;

	return Index;
}

uint16 ml::DrMdoEtcBufferManager::AllocStorageBuffer(uint32 InSize, void*& OutAddress)
{
	MM_ASSERT(EntryCount < EntryMax);

	uint16 Index = EntryCount;
	uint32 Alignment = grlib::State::GetStorageBufferAlignment();

	UsedSize = mm::Math::AlignUp(UsedSize, Alignment);

	OutAddress = mm::Mem::Offset(Buffer.GetBuffer(), UsedSize);

	ml::DrMdoEtcBufferManagerEntry& Entry = Entries[EntryCount++];

	Entry.Offset = UsedSize;
	Entry.Size = InSize;

	UsedSize += InSize;

	return Index;
}

void ml::DrMdoEtcBufferManager::BindUniformBlock(uint32 InIndex, uint32 InLocation)
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(InIndex < EntryCount);

	Buffer.BindUniformBlock(InLocation, Entries[InIndex].Offset, Entries[InIndex].Size);
}

void ml::DrMdoEtcBufferManager::BindStorageBuffer(uint32 InIndex, uint32 InLocation, uint32 InOffset, uint32 InSize)
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(InIndex < EntryCount);
	MM_ASSERT(InSize <= (Entries[InIndex].Size - InOffset));

	Buffer.BindStorageBuffer(InLocation, Entries[InIndex].Offset + InOffset, InSize);
}

uint16 ml::DrMdoEtcBufferManager::GetEntryCount() const
{
	return EntryCount;
}
