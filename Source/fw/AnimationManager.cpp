#include "AnimationManager.h"

#include "AnimIkResolver.h"
#include "Framework.h"
#include "IAnimAfterModifier.h"
#include "IAnimControlUpdater.h"
#include "IAnimPoseModifier.h"
#include "IAnimPoseSampler.h"

#include "mm/ThreadPool.h"

fw::AnimationManager::AnimationManager()
{
	JobQueue = mm::New<mm::JobQueue>(MM_TAG_ALLOC(fw::Mem_Proc), fw::Mem_Proc, 128);
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::AnimSamplePoseJob&)>(this, &fw::AnimationManager::SamplePoseJobEntry));
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::AnimModifyPoseJob&)>(this, &fw::AnimationManager::ModifyPoseJobEntry));
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::AnimAfterModifyJob&)>(this, &fw::AnimationManager::AfterModifyJobEntry));
	JobQueue->RegisterJobType(mm::Delegate<void(const fw::AnimIkResolveJob&)>(this, &fw::AnimationManager::IkResolveJobEntry));
}

fw::AnimationManager::~AnimationManager()
{
	mm::Delete(fw::Mem_Proc, JobQueue);
}

void fw::AnimationManager::UpdateControls(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::IAnimControlUpdater* ControlUpdater : Layers[i].ControlUpdaters)
			{
				ControlUpdater->IAnimControlUpdater_Update(InUpdateInfo);
			}
		}
	}
}

void fw::AnimationManager::SamplePose(uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			JobQueue->AddBatchJobs<fw::AnimSamplePoseJob>(Layers[i].PoseSamplers);
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::AnimationManager::ApplyPose(uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			JobQueue->AddBatchJobs<fw::AnimModifyPoseJob>(Layers[i].PoseModifiers);
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::AnimationManager::ApplyAfterModifyPose(uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			JobQueue->AddBatchJobs<fw::AnimAfterModifyJob>(Layers[i].AfterModifiers);
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::AnimationManager::SolveIk(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	mm::ThreadPool* ThreadPool = fw::Framework::Get().GetThreadPool();

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::AnimIkResolver* IkResolver : Layers[i].IkResolvers)
			{
				fw::AnimIkResolveJob& Job = JobQueue->AddJob<fw::AnimIkResolveJob>(IkResolver);

				Job.UpdateInfo = &InUpdateInfo;
			}
		}
	}

	ThreadPool->ProcessAllJobs(JobQueue);
	ThreadPool->WaitForCompletion();
}

void fw::AnimationManager::AddControlUpdater(uint8 InLayerIndex, fw::IAnimControlUpdater* InControlUpdater)
{
	Layers[InLayerIndex].ControlUpdaters.Add(InControlUpdater);
}

void fw::AnimationManager::RemoveControlUpdater(uint8 InLayerIndex, fw::IAnimControlUpdater* InControlUpdater)
{
	Layers[InLayerIndex].ControlUpdaters.Remove(InControlUpdater);
}

void fw::AnimationManager::AddPoseSampler(uint8 InLayerIndex, fw::IAnimPoseSampler* InPoseSampler)
{
	Layers[InLayerIndex].PoseSamplers.Add(InPoseSampler);
}

void fw::AnimationManager::RemovePoseSampler(uint8 InLayerIndex, fw::IAnimPoseSampler* InPoseSampler)
{
	Layers[InLayerIndex].PoseSamplers.Remove(InPoseSampler);
}

void fw::AnimationManager::AddPoseModifier(uint8 InLayerIndex, fw::IAnimPoseModifier* InPoseModifier)
{
	Layers[InLayerIndex].PoseModifiers.Add(InPoseModifier);
}

void fw::AnimationManager::RemovePoseModifier(uint8 InLayerIndex, fw::IAnimPoseModifier* InPoseModifier)
{
	Layers[InLayerIndex].PoseModifiers.Remove(InPoseModifier);
}

void fw::AnimationManager::AddAfterModifier(uint8 InLayerIndex, fw::IAnimAfterModifier* InAfterModifier)
{
	Layers[InLayerIndex].AfterModifiers.Add(InAfterModifier);
}

void fw::AnimationManager::RemoveAfterModifier(uint8 InLayerIndex, fw::IAnimAfterModifier* InAfterModifier)
{
	Layers[InLayerIndex].AfterModifiers.Remove(InAfterModifier);
}

void fw::AnimationManager::AddIkResolver(uint8 InLayerIndex, fw::AnimIkResolver* InIkResolver)
{
	Layers[InLayerIndex].IkResolvers.Add(InIkResolver);
}

void fw::AnimationManager::RemoveIkResolver(uint8 InLayerIndex, fw::AnimIkResolver* InIkResolver)
{
	Layers[InLayerIndex].IkResolvers.Remove(InIkResolver);
}

void fw::AnimationManager::SamplePoseJobEntry(const fw::AnimSamplePoseJob& InJob)
{
	for (uint32 i = 0; i < InJob.ItemCount; ++i)
	{
		InJob.Items[i]->IAnimPoseSampler_Sample();
	}
}

void fw::AnimationManager::ModifyPoseJobEntry(const fw::AnimModifyPoseJob& InJob)
{
	for (uint32 i = 0; i < InJob.ItemCount; ++i)
	{
		InJob.Items[i]->IAnimPoseModifier_Apply();
	}
}

void fw::AnimationManager::AfterModifyJobEntry(const fw::AnimAfterModifyJob& InJob)
{
	for (uint32 i = 0; i < InJob.ItemCount; ++i)
	{
		InJob.Items[i]->IAnimAfterModifier_Apply();
	}
}

void fw::AnimationManager::IkResolveJobEntry(const fw::AnimIkResolveJob& InJob)
{
	InJob.Item->Resolve(*InJob.UpdateInfo);
}
