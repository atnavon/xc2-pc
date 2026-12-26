#include "DrStreamingManager.h"

#include "DrManager.h"
#include "DrStreamingList.h"
#include "WorkCpu.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Path.h"

uint32 ml::DrStreamingManager::UpdateJobEntry(void* InParam1, void* InParam2)
{
	ml::DrStreamingManager* Inst = mm::Cast<ml::DrStreamingManager>(InParam1);

	Inst->Update();

	return 0;
}

ml::DrStreamingManager::DrStreamingManager()
{
}

ml::DrStreamingManager::~DrStreamingManager()
{
	ml::WorkCpu::ReleaseGroup(JobCpuGroup);

	StreamingLists.DeleteAll(ml::DrManager::Get().GetStreamMem());
	PendingAddStreamingLists_Dbl[0].DeleteAll(ml::DrManager::Get().GetStreamMem());
	PendingAddStreamingLists_Dbl[1].DeleteAll(ml::DrManager::Get().GetStreamMem());

	mm::DeleteN(ml::DrManager::Get().GetStreamMem(), BufferObjs, BufferObjCount);
	mm::DeleteMemSection(BufferMemHandle);
}

void ml::DrStreamingManager::Initialize(uint32 InBufferCount, uint32 InMemorySize)
{
	TotalSize = InMemorySize;
	UsedSize = 0;

	BufferMemHandle = mm::CreateMemSection(ml::Mem_System, InMemorySize, 8, "Streaming Buffer", mm::MemSectionFlag_BestEffort);
	BufferObjs = mm::NewN<ml::DrStreamingBuffer>(MM_TAG_ALLOC(ml::DrManager::Get().GetStreamMem()), InBufferCount);
	BufferObjCount = InBufferCount;

	for (uint32 i = 0; i < InBufferCount; ++i)
	{
		FreeBufferObjs.Add(&BufferObjs[i]);
	}

	JobCpuGroup = ml::WorkCpu::CreateGroup(1);

	ml::WorkCpu::AddJob(JobCpuGroup, UpdateJobEntry, 0xF, this, nullptr, ml::WorkCpu::GetWorkCpu());
}

void ml::DrStreamingManager::Begin()
{
	for (ml::DrStreamingList* StreamingList : TextureUpdateStreamingLists_Dbl[ml::DrDblNext])
	{
		StreamingList->UpdateTextures();
	}

	TextureUpdateStreamingLists_Dbl[ml::DrDblNext].Clear();
}

void ml::DrStreamingManager::Update()
{
	UpdateLists();

	PrevUseModeMin = UseModeMin;
	UseModeMin = ml::DrStreamingListUseMode_HighRes;
	UnfulfilledSize = 0;

	for (ml::DrStreamingList* StreamingList : StreamingLists)
	{
		StreamingList->Update();
	}

	float DeltaFrame = ml::DrManager::Get().GetSpeed();

	NoPauseEvictRemaining = mm::Math::Max(NoPauseEvictRemaining - DeltaFrame, 0.0f);
	ReadStopRemaining = mm::Math::Max(ReadStopRemaining - DeltaFrame, 0.0f);

	if (ReadStopRemaining == 0.0f)
	{
		Flags.Clear(ml::DrStreamingManagerFlag_ReadStop);
	}

	float UseRatio = mm::Math::FDiv(UsedSize, TotalSize);

	if (UseRatio >= 0.85f or StreamingLists.GetSize() > 200)
	{
		Flags.Set(ml::DrStreamingManagerFlag_FastEvict);
	}
	else
	{
		Flags.Clear(ml::DrStreamingManagerFlag_FastEvict);

		if (NoPauseEvictRemaining > 0.0f or UseRatio >= 0.7f)
		{
			Flags.Set(ml::DrStreamingManagerFlag_NoPauseEvict);
		}
		else
		{
			Flags.Clear(ml::DrStreamingManagerFlag_NoPauseEvict);
		}
	}

	if (UnfulfilledSize > 0)
	{
		Flags.Set(ml::DrStreamingManagerFlag_Unfulfilled);

		UnfulfilledElapsed += DeltaFrame;
	}
	else
	{
		Flags.Clear(ml::DrStreamingManagerFlag_Unfulfilled);

		UnfulfilledElapsed = 0.0f;
	}

	if (ForceEvictCounter > 0 or UnfulfilledElapsed > 30.0f)
	{
		Flags.Set(ml::DrStreamingManagerFlag_ForceEvict);
	}
	else
	{
		Flags.Clear(ml::DrStreamingManagerFlag_ForceEvict);
	}

	for (ml::DrStreamingList* StreamingList : StreamingLists)
	{
		StreamingList->AfterUpdate();
	}

	auto& TextureUpdateList = TextureUpdateStreamingLists_Dbl[ml::DrDblNow];

	for (ml::DrStreamingList* StreamingList : StreamingLists)
	{
		if (StreamingList->RequiresTextureUpdate())
		{
			TextureUpdateList.Add(StreamingList);

			if (TextureUpdateList.IsFull())
			{
				break;
			}
		}
	}
}

void ml::DrStreamingManager::UpdateLists()
{
	MM_SCOPED_LOCK(ListLock);

	for (auto Iter = PendingAddStreamingLists_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrStreamingList* StreamingList = *Iter;

		Iter.RemoveCurrent();

		StreamingLists.Add(StreamingList);
	}

	for (auto Iter = StreamingLists.Iter(); Iter; ++Iter)
	{
		ml::DrStreamingList* StreamingList = *Iter;

		if (StreamingList->IsRelease())
		{
			Iter.DeleteCurrent(ml::DrManager::Get().GetStreamMem());
		}
		else
		{
			StreamingList->UpdateDataRead();
		}
	}
}

void ml::DrStreamingManager::DispatchUpdateJob()
{
	ml::WorkCpu::WakeUp(JobCpuGroup);
}

void ml::DrStreamingManager::WaitUpdateJob()
{
	ml::WorkCpu::Sync(JobCpuGroup);
}

ml::DrStreamingList* ml::DrStreamingManager::CreateStreamingList(const char* InFilePath)
{
	MM_SCOPED_LOCK(ListLock);

	ml::DrStreamingList* StreamingList = nullptr;
	mm::Str256 Path;

	if (not mm::OneOf(InFilePath[0], '\0', '/') and InFilePath[1] != ':')
	{
		Path.Append("/");
	}

	Path.Append(InFilePath);

	mm::Path::RemoveExtension(Path);

	Path.Append(".wismt");

	uint32 PathHash = mm::String::Hash(Path);

	StreamingList = FindExistingStreamingList(Path, PathHash);

	if (not StreamingList)
	{
		StreamingList = mm::New<ml::DrStreamingList>(MM_TAG_ALLOC(ml::DrManager::Get().GetStreamMem()), Path, PathHash);

		PendingAddStreamingLists_Dbl[ml::DrDblNext].Add(StreamingList);
	}

	return StreamingList;
}

ml::DrStreamingList* ml::DrStreamingManager::CreateStreamingList(const char* InDataFilePath, const ml::bin::DrStreamingData* InBinStreamingData)
{
	MM_SCOPED_LOCK(ListLock);

	ml::DrStreamingList* StreamingList = nullptr;
	mm::Str256 Path;

	if (not mm::OneOf(InDataFilePath[0], '\0', '/') and InDataFilePath[1] != ':')
	{
		Path.Append("/");
	}

	Path.Append(InDataFilePath);

	uint32 PathHash = mm::String::Hash(Path);

	StreamingList = FindExistingStreamingList(Path, PathHash);

	if (not StreamingList)
	{
		StreamingList = mm::New<ml::DrStreamingList>(MM_TAG_ALLOC(ml::DrManager::Get().GetStreamMem()), Path, PathHash, InBinStreamingData);

		PendingAddStreamingLists_Dbl[ml::DrDblNext].Add(StreamingList);
	}
	else
	{
		StreamingList->SetData(InBinStreamingData);
	}

	return StreamingList;
}

ml::DrStreamingList* ml::DrStreamingManager::FindExistingStreamingList(const char* InDataFilePath, uint32 InPathHash)
{
	for (ml::DrStreamingList* StreamingList : StreamingLists)
	{
		if (not StreamingList->IsRelease() and not StreamingList->IsPendingRelease() and StreamingList->IsMatch(InDataFilePath, InPathHash))
		{
			StreamingList->AddRef();

			return StreamingList;
		}
	}

	for (ml::DrStreamingList* StreamingList : PendingAddStreamingLists_Dbl[ml::DrDblNext])
	{
		if (not StreamingList->IsRelease() and not StreamingList->IsPendingRelease() and StreamingList->IsMatch(InDataFilePath, InPathHash))
		{
			StreamingList->AddRef();

			return StreamingList;
		}
	}

	for (ml::DrStreamingList* StreamingList : PendingAddStreamingLists_Dbl[ml::DrDblNow])
	{
		if (not StreamingList->IsRelease() and not StreamingList->IsPendingRelease() and StreamingList->IsMatch(InDataFilePath, InPathHash))
		{
			StreamingList->AddRef();

			return StreamingList;
		}
	}

	return nullptr;
}

ml::DrStreamingBuffer* ml::DrStreamingManager::GetBufferObj(uint32 InSize)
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

	UsedSize += InSize;

	ml::DrStreamingBuffer* BufferObj = *FreeBufferObjs.Back();

	BufferObj->Buffer = Buffer;
	BufferObj->Size = InSize;

	FreeBufferObjs.Remove(BufferObj);
	UsedBufferObjs.Add(BufferObj);

	return BufferObj;
}

void ml::DrStreamingManager::FreeBufferObj(ml::DrStreamingBuffer* InBufferObj)
{
	UsedSize -= InBufferObj->Size;

	mm::SafeFree(BufferMemHandle, InBufferObj->Buffer);

	InBufferObj->Size = 0;

	UsedBufferObjs.Remove(InBufferObj);
	FreeBufferObjs.Add(InBufferObj);
}

bool ml::DrStreamingManager::SetUseModeMin(ml::DrStreamingListUseMode InUseMode)
{
	if (InUseMode > UseModeMin)
	{
		return false;
	}

	UseModeMin = InUseMode;

	return InUseMode <= PrevUseModeMin;
}

void ml::DrStreamingManager::AddUnfulfilledSize(uint32 InSize)
{
	UnfulfilledSize += InSize;
}

void ml::DrStreamingManager::SetNoPauseEvict()
{
	NoPauseEvictRemaining = 160.0f;
}

void ml::DrStreamingManager::SetForceEvict()
{
	ForceEvictCounter = 160;
}

void ml::DrStreamingManager::ReadStop()
{
	NoPauseEvictRemaining = 160.0f;
	ReadStopRemaining = 10.0f;
	Flags.Set(ml::DrStreamingManagerFlag_ReadStop);
}

bool ml::DrStreamingManager::IsReadStop() const
{
	return Flags.Test(ml::DrStreamingManagerFlag_ReadStop);
}

bool ml::DrStreamingManager::IsUnfulfilled() const
{
	return Flags.Test(ml::DrStreamingManagerFlag_Unfulfilled);
}

bool ml::DrStreamingManager::IsFastEvict() const
{
	return Flags.Test(ml::DrStreamingManagerFlag_FastEvict);
}

bool ml::DrStreamingManager::IsForceEvict() const
{
	return Flags.Test(ml::DrStreamingManagerFlag_ForceEvict);
}

bool ml::DrStreamingManager::IsPauseEvict() const
{
	return not Flags.TestAny(ml::DrStreamingManagerFlag_Unfulfilled, ml::DrStreamingManagerFlag_NoPauseEvict, ml::DrStreamingManagerFlag_FastEvict, ml::DrStreamingManagerFlag_ForceEvict);
}

mm::Lock& ml::DrStreamingManager::GetListLock()
{
	return ListLock;
}
