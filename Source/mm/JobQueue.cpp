#include "JobQueue.h"

mm::JobQueue::JobQueue(mm::MemHandle InMemHandle, uint32 InInitialCapacity)
{
	JobEntries.Initialize(InMemHandle, InInitialCapacity);
}

mm::JobQueue::~JobQueue()
{
}

mm::JobEntry mm::JobQueue::TakeJob()
{
	return JobEntries.PopFront();
}

bool mm::JobQueue::HasJobs() const
{
	return not JobEntries.IsEmpty();
}

uint32 mm::JobQueue::GetJobCount() const
{
	return JobEntries.GetSize();
}

void mm::JobQueue::ProcessJob(const mm::JobEntry& InJobEntry)
{
	Callbacks[InJobEntry.Type](InJobEntry.Storage);
}
