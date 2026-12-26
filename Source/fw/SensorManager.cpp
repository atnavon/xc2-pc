#include "SensorManager.h"

#include "Framework.h"
#include "SensorUpdater.h"

#include "mm/ThreadPool.h"

fw::SensorManager::SensorManager()
{
	JobQueue = mm::New<mm::JobQueue>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, 128);
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::SensorUpdateJob&)>(this, &fw::SensorManager::UpdateJobEntry));
}

fw::SensorManager::~SensorManager()
{
	mm::Delete(fw::Mem_Proc, JobQueue);
}

void fw::SensorManager::UpdateBeforeGame(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			JobQueue->AddBatchJobs<fw::SensorUpdateJob>(Layers[i].BeforeGameUpdaters);
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::SensorManager::UpdateAfterAnimation(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			JobQueue->AddBatchJobs<fw::SensorUpdateJob>(Layers[i].AfterAnimationUpdaters);
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::SensorManager::AddBeforeGameUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater)
{
	MM_ASSERT(not InUpdater->bRegistered);

	Layers[InLayerIndex].BeforeGameUpdaters.Add(InUpdater);

	InUpdater->bRegistered = true;
}

void fw::SensorManager::RemoveBeforeGameUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater)
{
	MM_ASSERT(InUpdater->bRegistered);

	Layers[InLayerIndex].BeforeGameUpdaters.Remove(InUpdater);

	InUpdater->bRegistered = false;
}

void fw::SensorManager::AddAfterAnimationUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater)
{
	MM_ASSERT(not InUpdater->bRegistered);

	Layers[InLayerIndex].AfterAnimationUpdaters.Add(InUpdater);

	InUpdater->bRegistered = true;
}

void fw::SensorManager::RemoveAfterAnimationUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater)
{
	MM_ASSERT(InUpdater->bRegistered);

	Layers[InLayerIndex].AfterAnimationUpdaters.Remove(InUpdater);

	InUpdater->bRegistered = false;
}

void fw::SensorManager::UpdateJobEntry(const fw::SensorUpdateJob& InJob)
{
	for (uint32 i = 0; i < InJob.ItemCount; ++i)
	{
		InJob.Items[i]->Update();
	}
}
