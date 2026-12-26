#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

class TransformManager : public fw::Manager, public mm::PtrSingleton<fw::TransformManager>
{
public:
	TransformManager();
	virtual ~TransformManager() override;
	void Update(uint32 InLayerBitmap);
	void AddUpdater(uint8 InLayerIndex, fw::TransformUpdater* InUpdater);
	void RemoveUpdater(uint8 InLayerIndex, fw::TransformUpdater* InUpdater);

private:
	mm::IntrusiveList<fw::TransformUpdater> LayerUpdaters[fw::LAYER_MAX];
};

MM_NAMESPACE_END()
