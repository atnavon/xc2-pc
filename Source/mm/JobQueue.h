#pragma once

#include "mm.h"

#include "Function.h"
#include "Queue.h"

MM_NAMESPACE(mm)

#define MM_SINGLE_JOB(name, type, item_type) \
	static constexpr const char* JOB_NAME = name; \
	static constexpr uint32 JOB_TYPE = type; \
	item_type Item = nullptr;

#define MM_BATCH_JOB(name, type, item_type, batch_size) \
	static constexpr const char* JOB_NAME = name; \
	static constexpr uint32 JOB_TYPE = type; \
	static constexpr uint32 BATCH_MAX = batch_size; \
	uint32 ItemCount = 0; \
	item_type Items[BATCH_MAX];

#define MM_MAX_JOB_SIZE 240

struct JobEntry
{
	JobEntry()
	{
	}

	JobEntry(const mm::JobEntry& InOther)
	{
		MM_ASSERT(InOther.Size);

		mm::Mem::Copy(this, &InOther, InOther.Size);
	}

	mm::JobEntry& operator =(const mm::JobEntry& InOther)
	{
		MM_ASSERT(InOther.Size);

		if (&InOther != this)
		{
			mm::Mem::Copy(this, &InOther, InOther.Size);
		}

		return *this;
	}

	const char* Name = nullptr;
	uint32 Size = 0;
	uint32 Type = 0;
	uint32 Storage[MM_MAX_JOB_SIZE];
};

class JobQueue : public mm::NoCopy
{
public:
	explicit JobQueue(mm::MemHandle InMemHandle, uint32 InInitialCapacity);
	virtual ~JobQueue();
	mm::JobEntry TakeJob();
	bool HasJobs() const;
	uint32 GetJobCount() const;
	void ProcessJob(const mm::JobEntry& InJobEntry);

	template <typename TJobType>
	void RegisterJobType(const mm::Delegate<void(const TJobType& InJob)>& InDelegate)
	{
		static_assert(sizeof(TJobType) < MM_MAX_JOB_SIZE);

		MM_ASSERT(not Callbacks[TJobType::JOB_TYPE]);

		Callbacks[TJobType::JOB_TYPE] = *mm::PtrCast<mm::Delegate<void(const void*)>>(&InDelegate);
	}

	template <typename TJobType>
	TJobType& AddJob()
	{
		mm::JobEntry& Entry = JobEntries.PushBack();

		Entry.Name = TJobType::JOB_NAME;
		Entry.Type = TJobType::JOB_TYPE;
		Entry.Size = offsetof(JobEntry, Storage) + sizeof(TJobType);

		return *new (Entry.Storage) TJobType;
	}

	template <typename TJobType, typename TItemType>
	TJobType& AddJob(const TItemType& InItem)
	{
		TJobType& Job = AddJob<TJobType>();

		Job.Item = InItem;

		return Job;
	}

	template <typename TJobType, typename TItemType>
	void AddBatchJobs(const mm::IntrusiveList<TItemType>& InList)
	{
		TItemType* IterItem = InList.GetHead();
		uint32 BatchCount = InList.GetSize() / TJobType::BATCH_MAX;
		uint32 RestCount = InList.GetSize() % TJobType::BATCH_MAX;

		for (uint32 j = 0; j < BatchCount; ++j)
		{
			TJobType& Job = AddJob<TJobType>();

			for (uint32 k = 0; k < TJobType::BATCH_MAX; ++k)
			{
				Job.Items[Job.ItemCount++] = IterItem;

				IterItem = InList.GetNext(IterItem);
			}
		}

		if (RestCount > 0)
		{
			TJobType& Job = AddJob<TJobType>();

			for (uint32 j = 0; j < RestCount; ++j)
			{
				Job.Items[Job.ItemCount++] = IterItem;

				IterItem = InList.GetNext(IterItem);
			}
		}
	}

private:
	static constexpr uint32 JOB_TYPES_MAX = 32;

	mm::Queue<mm::JobEntry> JobEntries;
	mm::Delegate<void(const void*)> Callbacks[JOB_TYPES_MAX] = {};
};

MM_NAMESPACE_END()
