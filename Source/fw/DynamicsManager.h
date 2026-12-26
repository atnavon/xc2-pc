#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/IntrusiveList.h"
#include "mm/JobQueue.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

struct DynamicsLayer
{
	mm::IntrusiveList<fw::IDynamicsUpdater> Updaters;
	mm::IntrusiveList<fw::IDynamicsCollisionUpdater> CollisionUpdaters;
};

class DynamicsManager : public fw::Manager, public mm::PtrSingleton<fw::DynamicsManager>
{
public:
	DynamicsManager();
	virtual ~DynamicsManager() override;
	void UpdateDynamics(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void UpdateCollision(uint32 InLayerBitmap);
	void AddUpdater(uint8 InLayerIndex, fw::IDynamicsUpdater* InUpdater);
	void RemoveUpdater(uint8 InLayerIndex, fw::IDynamicsUpdater* InUpdater);
	void AddCollisionUpdater(uint8 InLayerIndex, fw::IDynamicsCollisionUpdater* InCollisionUpdater);
	void RemoveCollisionUpdater(uint8 InLayerIndex, fw::IDynamicsCollisionUpdater* InCollisionUpdater);
	void UpdateJobEntry(const fw::DynamicsUpdateJob& InJob);
	void UpdateCollisionJobEntry(const fw::DynamicsUpdateCollisionJob& InJob);

private:
	fw::DynamicsLayer Layers[fw::LAYER_MAX];
	mm::JobQueue* JobQueue = nullptr;
};

struct DynamicsUpdateJob
{
	MM_SINGLE_JOB("DynamicsUpdateJob", 0, fw::IDynamicsUpdater*);
	const fw::UpdateInfo* UpdateInfo = nullptr;
};

struct DynamicsUpdateCollisionJob
{
	MM_SINGLE_JOB("DynamicsUpdateCollisionJob", 1, fw::IDynamicsCollisionUpdater*);
};

MM_NAMESPACE_END()
