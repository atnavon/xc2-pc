#include "TransformManager.h"

#include "TransformUpdater.h"

fw::TransformManager::TransformManager()
{
}

fw::TransformManager::~TransformManager()
{
}

void fw::TransformManager::Update(uint32 InLayerBitmap)
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::TransformUpdater* Updater : LayerUpdaters[i])
			{
				Updater->ResolveWorldTransform();
			}
		}
	}
}

void fw::TransformManager::AddUpdater(uint8 InLayerIndex, fw::TransformUpdater* InUpdater)
{
	LayerUpdaters[InLayerIndex].Add(InUpdater);
}

void fw::TransformManager::RemoveUpdater(uint8 InLayerIndex, fw::TransformUpdater* InUpdater)
{
	LayerUpdaters[InLayerIndex].Remove(InUpdater);
}
