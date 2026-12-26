#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class GeometryManager
{
public:
	explicit GeometryManager(layer::Manager* InManager);
	~GeometryManager();
	layer::GeometryData* CreateGeometryData(const layer::bin::GeometryData* InBinData);
	void ReleaseGeometryData(layer::GeometryData* InGeometryData);

private:
	layer::Manager* Manager = nullptr;
	mm::IntrusiveList<layer::GeometryData> GeometryDatas;
};

MM_NAMESPACE_END()
