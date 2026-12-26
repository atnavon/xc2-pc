#pragma once

#include "fw.h"

#include "Manager.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

struct ModelLayer
{
	mm::IntrusiveList<fw::ModelObj> Models;
	mm::IntrusiveList<fw::VisibleObj> VisibleObjs;
};

class ModelManager : public fw::Manager, public mm::PtrSingleton<fw::ModelManager>
{
public:
	ModelManager();
	virtual ~ModelManager() override;
	void Update(const fw::UpdateInfo& InUpdateInfo, uint32 InLayerBitmap);
	void AddModelObj(uint8 InLayerIndex, fw::ModelObj* InModelObj);
	void RemoveModelObj(uint8 InLayerIndex, fw::ModelObj* InModelObj);
	void AddVisibleObj(uint8 InLayerIndex, fw::VisibleObj* InVisibleObj);
	void RemoveVisibleObj(uint8 InLayerIndex, fw::VisibleObj* InVisibleObj);

private:
	fw::ModelLayer Layers[fw::LAYER_MAX];
};

MM_NAMESPACE_END()
