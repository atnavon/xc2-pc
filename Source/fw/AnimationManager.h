#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/IntrusiveList.h"
#include "mm/JobQueue.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

struct AnimationLayer
{
	mm::IntrusiveList<fw::IAnimControlUpdater> ControlUpdaters;
	mm::IntrusiveList<fw::IAnimPoseSampler> PoseSamplers;
	mm::IntrusiveList<fw::IAnimPoseModifier> PoseModifiers;
	mm::IntrusiveList<fw::IAnimAfterModifier> AfterModifiers;
	mm::IntrusiveList<fw::AnimIkResolver> IkResolvers;
};

class AnimationManager : public fw::Manager, public mm::PtrSingleton<fw::AnimationManager>
{
public:
	AnimationManager();
	virtual ~AnimationManager() override;
	void UpdateControls(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void SamplePose(uint32 InLayerBitmap);
	void ApplyPose(uint32 InLayerBitmap);
	void ApplyAfterModifyPose(uint32 InLayerBitmap);
	void SolveIk(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void AddControlUpdater(uint8 InLayerIndex, fw::IAnimControlUpdater* InControlUpdater);
	void RemoveControlUpdater(uint8 InLayerIndex, fw::IAnimControlUpdater* InControlUpdater);
	void AddPoseSampler(uint8 InLayerIndex, fw::IAnimPoseSampler* InPoseSampler);
	void RemovePoseSampler(uint8 InLayerIndex, fw::IAnimPoseSampler* InPoseSampler);
	void AddPoseModifier(uint8 InLayerIndex, fw::IAnimPoseModifier* InPoseModifier);
	void RemovePoseModifier(uint8 InLayerIndex, fw::IAnimPoseModifier* InPoseModifier);
	void AddAfterModifier(uint8 InLayerIndex, fw::IAnimAfterModifier* InAfterModifier);
	void RemoveAfterModifier(uint8 InLayerIndex, fw::IAnimAfterModifier* InAfterModifier);
	void AddIkResolver(uint8 InLayerIndex, fw::AnimIkResolver* InIkResolver);
	void RemoveIkResolver(uint8 InLayerIndex, fw::AnimIkResolver* InIkResolver);
	void SamplePoseJobEntry(const fw::AnimSamplePoseJob& InJob);
	void ModifyPoseJobEntry(const fw::AnimModifyPoseJob& InJob);
	void AfterModifyJobEntry(const fw::AnimAfterModifyJob& InJob);
	void IkResolveJobEntry(const fw::AnimIkResolveJob& InJob);

private:
	fw::AnimationLayer Layers[fw::LAYER_MAX];
	mm::JobQueue* JobQueue = nullptr;
};

struct AnimSamplePoseJob
{
	MM_BATCH_JOB("AnimSamplePoseJob", 0, fw::IAnimPoseSampler*, 4);
};

struct AnimModifyPoseJob
{
	MM_BATCH_JOB("AnimModifyPoseJob", 1, fw::IAnimPoseModifier*, 4);
};

struct AnimAfterModifyJob
{
	MM_BATCH_JOB("AnimAfterModifyJob", 2, fw::IAnimAfterModifier*, 4);
};

struct AnimIkResolveJob
{
	MM_SINGLE_JOB("AnimIkResolveJob", 3, fw::AnimIkResolver*);
	const fw::UpdateInfo* UpdateInfo = nullptr;
};

MM_NAMESPACE_END()
