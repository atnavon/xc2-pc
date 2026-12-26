#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoSamplerManager
{
public:
	DrMdoSamplerManager();
	~DrMdoSamplerManager();
	void BeginUpdate();
	ml::DrMdoSamplerData* CreateSamplerData(const void* InBinSamplerData, uint8 InViewIndex);
	void ReleaseSamplerData(ml::DrMdoSamplerData* InSamplerData, uint8 InViewIndex);

private:
	mm::IntrusiveList<ml::DrMdoSamplerData> SamplerDataList[ml::RENDER_VIEW_MAX];
	float ViewLodBias[ml::RENDER_VIEW_MAX];
};

MM_NAMESPACE_END()
