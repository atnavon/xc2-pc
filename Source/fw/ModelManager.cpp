#include "ModelManager.h"

#include "ModelObj.h"
#include "VisibleObj.h"

fw::ModelManager::ModelManager()
{
}

fw::ModelManager::~ModelManager()
{
}

void fw::ModelManager::Update(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap)
{
	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		if (mm::Bit::Test(InLayerBitmap, i))
		{
			for (fw::ModelObj* ModelObj : Layers[i].Models)
			{
				ModelObj->Update(InUpdateInfo);
			}

			for (fw::VisibleObj* VisibleObj : Layers[i].VisibleObjs)
			{
				VisibleObj->Update(InUpdateInfo);
			}
		}
	}
}

void fw::ModelManager::AddModelObj(uint8 InLayerIndex, fw::ModelObj* InModelObj)
{
	MM_ASSERT(InLayerIndex < fw::LAYER_MAX);

	if (not Layers[InLayerIndex].Models.Contains(InModelObj))
	{
		Layers[InLayerIndex].Models.Add(InModelObj);
	}
}

void fw::ModelManager::RemoveModelObj(uint8 InLayerIndex, fw::ModelObj* InModelObj)
{
	MM_ASSERT(InLayerIndex < fw::LAYER_MAX);

	Layers[InLayerIndex].Models.Remove(InModelObj);
}

void fw::ModelManager::AddVisibleObj(uint8 InLayerIndex, fw::VisibleObj* InVisibleObj)
{
	MM_ASSERT(InLayerIndex < fw::LAYER_MAX);

	if (not Layers[InLayerIndex].VisibleObjs.Contains(InVisibleObj))
	{
		Layers[InLayerIndex].VisibleObjs.Add(InVisibleObj);
	}
}

void fw::ModelManager::RemoveVisibleObj(uint8 InLayerIndex, fw::VisibleObj* InVisibleObj)
{
	MM_ASSERT(InLayerIndex < fw::LAYER_MAX);

	Layers[InLayerIndex].VisibleObjs.Remove(InVisibleObj);
}
