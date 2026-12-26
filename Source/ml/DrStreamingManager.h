#pragma once

#include "ml.h"

#include "DrStreamingList.h"

#include "mm/InlineVector.h"
#include "mm/IntrusiveList.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

enum DrStreamingManagerFlag : uint8
{
	DrStreamingManagerFlag_Unfulfilled,
	DrStreamingManagerFlag_NoPauseEvict,
	DrStreamingManagerFlag_FastEvict,
	DrStreamingManagerFlag_ForceEvict,
	DrStreamingManagerFlag_ReadStop,
	DrStreamingManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DrStreamingManagerFlag, DrStreamingManagerFlags);

class DrStreamingManager : public mm::PtrSingleton<ml::DrStreamingManager>
{
public:
	static uint32 UpdateJobEntry(void* InParam1, void* InParam2);

	DrStreamingManager();
	virtual ~DrStreamingManager() override;
	void Initialize(uint32 InBufferCount, uint32 InMemorySize);
	void Begin();
	void Update();
	void UpdateLists();
	void DispatchUpdateJob();
	void WaitUpdateJob();
	ml::DrStreamingList* CreateStreamingList(const char* InFilePath);
	ml::DrStreamingList* CreateStreamingList(const char* InDataFilePath, const ml::bin::DrStreamingData* InBinStreamingData);
	ml::DrStreamingList* FindExistingStreamingList(const char* InDataFilePath, uint32 InPathHash);
	ml::DrStreamingBuffer* GetBufferObj(uint32 InSize);
	void FreeBufferObj(ml::DrStreamingBuffer* InBufferObj);
	bool SetUseModeMin(ml::DrStreamingListUseMode InUseMode);
	void AddUnfulfilledSize(uint32 InSize);
	void SetNoPauseEvict();
	void SetForceEvict();
	void ReadStop();
	bool IsReadStop() const;
	bool IsUnfulfilled() const;
	bool IsFastEvict() const;
	bool IsForceEvict() const;
	bool IsPauseEvict() const;
	mm::Lock& GetListLock();

private:
	mm::Lock ListLock;
	mm::IntrusiveList<ml::DrStreamingList> StreamingLists;
	mm::IntrusiveList<ml::DrStreamingList> PendingAddStreamingLists_Dbl[2];
	mm::IntrusiveList<ml::DrStreamingBuffer> UsedBufferObjs;
	mm::IntrusiveList<ml::DrStreamingBuffer> FreeBufferObjs;
	ml::DrStreamingBuffer* BufferObjs = nullptr;
	uint32 BufferObjCount = 0;
	mm::MemHandle BufferMemHandle;
	mm::InlineVector<ml::DrStreamingList*, 512> TextureUpdateStreamingLists_Dbl[2];
	ml::DrStreamingManagerFlags Flags;
	uint32 UnfulfilledSize = 0;
	uint32 TotalSize = 0;
	uint32 UsedSize = 0;
	float NoPauseEvictRemaining = 0.0f;
	int16 ForceEvictCounter = 0;
	float ReadStopRemaining = 0.0f;
	float UnfulfilledElapsed = 0.0f;
	ml::DrStreamingListUseMode PrevUseModeMin = ml::DrStreamingListUseMode_HighRes;
	ml::DrStreamingListUseMode UseModeMin = ml::DrStreamingListUseMode_HighRes;
	ml::CPUGROUP JobCpuGroup;
};

struct DrStreamingBuffer
{
	MM_INTRUSIVE_LIST_OBJ(ml::DrStreamingBuffer);
	void* Buffer;
	uint32 Size;
};

MM_NAMESPACE_END()
