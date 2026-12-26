#pragma once

#include "ml.h"

#include "grlib/InstanceBuffer2.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoGeometryManager
{
public:
	DrMdoGeometryManager();
	~DrMdoGeometryManager();
	void BeginUpdate();
	void EndUpdate();
	void Update();
	ml::DrMdoGeometryData* CreateGeometryData(const ml::bin::DrMdoGeometryData* InBinGeometryData);
	ml::DrMdoGeometryData* CreateGeometryData(ml::DrStreamingList* InStreamingList);
	void ReleaseGeometryData(ml::DrMdoGeometryData* InGeometryData);
	grlib::InstanceBuffer2* GetInstanceBuffer();

private:
	mm::IntrusiveList<ml::DrMdoGeometryData> GeometryDataList;
	grlib::InstanceBuffer2 InstanceBuffer;
};

MM_NAMESPACE_END()
