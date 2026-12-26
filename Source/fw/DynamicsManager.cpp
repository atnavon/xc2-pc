#include "DynamicsManager.h"

#include "DynamicsCollisionUpdater.h"
#include "DynamicsUpdater.h"
#include "Framework.h"

#include "mm/ThreadPool.h"

fw::DynamicsManager::DynamicsManager()
{
	JobQueue = mm::New<mm::JobQueue>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, 128);
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::DynamicsUpdateJob&)>(this, &fw::DynamicsManager::UpdateJobEntry));
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::DynamicsUpdateCollisionJob&)>(this, &fw::DynamicsManager::UpdateCollisionJobEntry));
}

fw::DynamicsManager::~DynamicsManager()
{
	mm::Delete(fw::Mem_Proc, JobQueue);
}

void fw::DynamicsManager::UpdateDynamics(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::IDynamicsUpdater* Updater : Layers[i].Updaters)
			{
				fw::DynamicsUpdateJob& Job = JobQueue->AddJob<fw::DynamicsUpdateJob>(Updater);

				Job.UpdateInfo = &InUpdateInfo;
			}
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::DynamicsManager::UpdateCollision(uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::IDynamicsCollisionUpdater* CollisionUpdater : Layers[i].CollisionUpdaters)
			{
				JobQueue->AddJob<fw::DynamicsUpdateCollisionJob>(CollisionUpdater);
			}
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::DynamicsManager::AddUpdater(uint8 InLayerIndex, fw::IDynamicsUpdater* InUpdater)
{
	Layers[InLayerIndex].Updaters.Add(InUpdater);
}

void fw::DynamicsManager::RemoveUpdater(uint8 InLayerIndex, fw::IDynamicsUpdater* InUpdater)
{
	Layers[InLayerIndex].Updaters.Remove(InUpdater);
}

void fw::DynamicsManager::AddCollisionUpdater(uint8 InLayerIndex, fw::IDynamicsCollisionUpdater* InCollisionUpdater)
{
	Layers[InLayerIndex].CollisionUpdaters.Add(InCollisionUpdater);
}

void fw::DynamicsManager::RemoveCollisionUpdater(uint8 InLayerIndex, fw::IDynamicsCollisionUpdater* InCollisionUpdater)
{
	Layers[InLayerIndex].CollisionUpdaters.Remove(InCollisionUpdater);
}

void fw::DynamicsManager::UpdateJobEntry(const fw::DynamicsUpdateJob& InJob)
{
	InJob.Item->IDynamicsUpdater_Update(*InJob.UpdateInfo);
}

void fw::DynamicsManager::UpdateCollisionJobEntry(const fw::DynamicsUpdateCollisionJob& InJob)
{
	InJob.Item->IDynamicsCollisionUpdater_Update();
}
