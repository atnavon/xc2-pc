#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/IntrusiveList.h"
#include "mm/JobQueue.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

struct SensorLayer
{
	mm::IntrusiveList<fw::SensorUpdater> BeforeGameUpdaters;
	mm::IntrusiveList<fw::SensorUpdater> AfterAnimationUpdaters;
};

class SensorManager : public fw::Manager, public mm::PtrSingleton<fw::SensorManager>
{
public:
	SensorManager();
	virtual ~SensorManager() override;
	void UpdateBeforeGame(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void UpdateAfterAnimation(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void AddBeforeGameUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater);
	void RemoveBeforeGameUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater);
	void AddAfterAnimationUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater);
	void RemoveAfterAnimationUpdater(uint8 InLayerIndex, fw::SensorUpdater* InUpdater);
	void UpdateJobEntry(const fw::SensorUpdateJob& InJob);

private:
	fw::SensorLayer Layers[fw::LAYER_MAX];
	mm::JobQueue* JobQueue = nullptr;
};

struct SensorUpdateJob
{
	MM_BATCH_JOB("SensorUpdateJob", 0, fw::SensorUpdater*, 2);
};

MM_NAMESPACE_END()
