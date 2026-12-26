#include "StreamPackMemory.h"

#include "mm/MemManager.h"

event::StreamPackMemory::StreamPackMemory()
{
}

event::StreamPackMemory::~StreamPackMemory()
{
	mm::Free(event::Mem_Stream, Buffer);

	for (event::StreamPack* Pack : Packs)
	{
		mm::Delete(event::Mem_System, Pack);
	}
}

void event::StreamPackMemory::Update()
{
	if (not Flags.Test(event::StreamPackFlag_Open))
	{
		for (event::StreamPack* Pack : Packs)
		{
			if (Pack->Header.IsLoading())
			{
				return;
			}
		}

		event::StreamPack* Pack = Packs[RequestedPackIndex];

		if (not Pack->Data.Open())
		{
			return;
		}

		mm::MemInfo MemInfo;

		mm::MemManager::GetMemInfo(event::Mem_Stream, MemInfo);

		BlockCount = (MemInfo.MaxContiguous / BLOCK_SIZE) - 2;
		Buffer = mm::Malloc(MM_TAG_ALLOC(event::Mem_Stream), BlockCount * BLOCK_SIZE);
		Flags.Set(event::StreamPackFlag_Open);
	}

	if (not Flags.Test(event::StreamPackFlag_Open))
	{
		return;
	}

	if (not Resources.IsEmpty())
	{
		event::StreamPackResource& FirstResource = Resources[0];
		bool bFree = false;

		if (FirstResource.Flags.Test(event::StreamPackResourceFlag_Release) and FirstResource.RefCount <= 0)
		{
			if (FirstResource.ReleaseFrameCounter > 0)
			{
				--FirstResource.ReleaseFrameCounter;
			}

			if (not FirstResource.ReleaseFrameCounter)
			{
				bFree = true;
			}
		}

		if (FirstResource.PackIndex < RequestedPackIndex)
		{
			bFree = true;
		}

		if (bFree)
		{
			uint32 PrevBlockEnd = FirstResource.BlockEnd;

			Resources.RemoveAt(0);

			if (Resources.IsEmpty())
			{
				BlockRingBufferHead = PrevBlockEnd;
			}
			else
			{
				BlockRingBufferHead = Resources[0].BlockStart;
			}
		}
	}

	if (Flags.Test(event::StreamPackFlag_Load))
	{
		if (WaitCut())
		{
			Flags.Clear(event::StreamPackFlag_Load);
		}
	}
	else if (not Flags.Test(event::StreamPackFlag_Stop))
	{
		if (LoadCut())
		{
			Flags.Set(event::StreamPackFlag_Load);
		}
	}
}

void event::StreamPackMemory::Stop()
{
	Flags.Set(event::StreamPackFlag_Stop);
}

void event::StreamPackMemory::LoadStream(const char* InName, const char* InHeaderPath, const char* InDataPath)
{
	event::StreamPack* Pack = mm::New<event::StreamPack>(MM_TAG_ALLOC(event::Mem_System));

	Pack->Name = InName;
	Pack->Header.Load(InHeaderPath);
	Pack->Data.Load(InDataPath);

	Packs.Add(Pack);
}

void event::StreamPackMemory::ChangeStream(const char* InName)
{
	for (uint32 i = 0; i < Packs.GetSize(); ++i)
	{
		if (Packs[i]->Name.Equals(InName))
		{
			RequestedPackIndex = i;

			break;
		}
	}
}

bool event::StreamPackMemory::LoadCut()
{
	if (LoadFileIndex < Packs[LoadPackIndex]->Header.GetFileCount())
	{
		if (BlockRingBufferHead <= BlockRingBufferTail)
		{
			if (BlockRingBufferTail < BlockCount)
			{
				if (LoadCut(mm::Mem::Offset(Buffer, BlockRingBufferTail * BLOCK_SIZE), (BlockCount - BlockRingBufferTail) * BLOCK_SIZE, BlockRingBufferTail, BlockRingBufferTail))
				{
					return true;
				}
			}

			if (BlockRingBufferHead >= 1)
			{
				if (LoadCut(Buffer, (BlockRingBufferHead - 1) * BLOCK_SIZE, 0, BlockRingBufferTail))
				{
					return true;
				}
			}
		}
		else
		{
			if (LoadCut(mm::Mem::Offset(Buffer, BlockRingBufferTail * BLOCK_SIZE), (BlockRingBufferHead - BlockRingBufferTail - 1) * BLOCK_SIZE, BlockRingBufferTail, BlockRingBufferTail))
			{
				return true;
			}
		}
	}
	else
	{
		if (LoadPackIndex >= Packs.GetSize() - 1)
		{
			LoadCutFrame = CUT_FRAME_MAX;
		}
		else
		{
			Packs[LoadPackIndex]->Data.Close();

			LoadPackIndex++;
			LoadFileIndex = 0;
			LoadCutFrame = 0;

			return Packs[LoadPackIndex]->Data.Open();
		}
	}

	return false;
}

bool event::StreamPackMemory::LoadCut(void* InBuffer, uint64 InBufferSize, uint32 InBlockCursor, uint32& OutBlockCursor)
{
	event::StreamPack* Pack = Packs[LoadPackIndex];

	if (not Pack->Data.IsLoaded())
	{
		return false;
	}

	uint32 CutFrame = Pack->Header.GetCutFrame(LoadFileIndex);
	uint32 DataOffset = Pack->Header.GetDataOffset(LoadFileIndex);
	uint32 DataSize = Pack->Header.GetDataSize(LoadFileIndex);

	if (DataSize >= InBufferSize)
	{
		return false;
	}

	uint32 FirstFileIndex = LoadFileIndex;
	uint32 FileCount = Pack->Header.GetFileCount();

	for (uint32 i = LoadFileIndex + 1; i < FileCount; ++i)
	{
		if (Pack->Header.GetCutFrame(i) != CutFrame)
		{
			break;
		}

		uint32 CombinedSize = Pack->Header.GetDataOffset(i) + Pack->Header.GetDataSize(i) - DataOffset;

		if (CombinedSize >= InBufferSize)
		{
			break;
		}

		DataSize = CombinedSize;
		LoadFileIndex++;
	}

	OutBlockCursor = InBlockCursor + (DataSize / BLOCK_SIZE) + 1;
	LoadCut(InBuffer, DataSize, FirstFileIndex, LoadFileIndex, InBlockCursor, OutBlockCursor, CutFrame);

	LoadFileIndex++;

	return true;
}

void event::StreamPackMemory::LoadCut(void* InReadBuffer, uint32 InReadSize, uint32 InFirstFileIndex, uint32 InLastFileIndex, uint32 InBlockStart, uint32 InBlockEnd, uint32 InFrame)
{
	event::StreamPack* Pack = Packs[LoadPackIndex];

	uint32 ReadOffset = Pack->Header.GetDataOffset(InFirstFileIndex);

	Pack->Data.Read(InReadBuffer, InReadSize, ReadOffset);

	event::StreamPackResource& Resource = Resources.Add();

	Resource.RefCount = 0;
	Resource.Flags.Set(event::StreamPackResourceFlag_Read);
	Resource.ReleaseFrameCounter = 2;
	Resource.PackIndex = LoadPackIndex;
	Resource.Frame = InFrame;
	Resource.ReadBuffer = InReadBuffer;
	Resource.ReadSize = InReadSize;
	Resource.ReadOffset = ReadOffset;
	Resource.FirstFileIndex = InFirstFileIndex;
	Resource.LastFileIndex = InLastFileIndex;
	Resource.BlockStart = InBlockStart;
	Resource.BlockEnd = InBlockEnd;
}

bool event::StreamPackMemory::WaitCut()
{
	event::StreamPack* Pack = Packs[LoadPackIndex];

	if (Pack->Data.IsBusy())
	{
		return false;
	}

	for (event::StreamPackResource& Resource : Resources)
	{
		Resource.Flags.Clear(event::StreamPackResourceFlag_Read);
	}

	if (LoadFileIndex >= Pack->Header.GetFileCount())
	{
		LoadCutFrame = CUT_FRAME_MAX;
	}
	else
	{
		LoadCutFrame = Pack->Header.GetCutFrame(LoadFileIndex);
	}

	return true;
}

const void* event::StreamPackMemory::Address(const char* InPath, uint32* OutSize)
{
	for (event::StreamPackResource& Resource : Resources)
	{
		if (Resource.Flags.Test(event::StreamPackResourceFlag_Read))
		{
			continue;
		}

		if (Resource.PackIndex != RequestedPackIndex)
		{
			continue;
		}

		event::StreamPack* Pack = Packs[Resource.PackIndex];

		for (uint32 i = Resource.FirstFileIndex; i <= Resource.LastFileIndex; ++i)
		{
			if (mm::String::Equals(InPath, Pack->Header.GetPath(i)))
			{
				Resource.RefCount++;

				if (OutSize)
				{
					*OutSize = Pack->Header.GetDataSize(i);
				}

				return mm::Mem::Offset(Resource.ReadBuffer, Pack->Header.GetDataOffset(i) - Resource.ReadOffset);
			}
		}
	}

	return nullptr;
}

void event::StreamPackMemory::Free(const void* InAddress)
{
	for (event::StreamPackResource& Resource : Resources)
	{
		if (Resource.Flags.Test(event::StreamPackResourceFlag_Read))
		{
			continue;
		}

		if (InAddress >= Resource.ReadBuffer and InAddress < mm::Mem::Offset(Resource.ReadBuffer, Resource.ReadSize))
		{
			Resource.Flags.Set(event::StreamPackResourceFlag_Release);

			MM_ASSERT(Resource.RefCount);

			--Resource.RefCount;

			break;
		}
	}
}

bool event::StreamPackMemory::IsBusy() const
{
	for (event::StreamPack* Pack : Packs)
	{
		if (Pack->Data.IsBusy())
		{
			return true;
		}
	}

	return false;
}

bool event::StreamPackMemory::IsLoadingCut(float InFrame) const
{
	return LoadPackIndex <= RequestedPackIndex and LoadCutFrame <= InFrame;
}
