#include "GeometryManager.h"

#include "GeometryData.h"

layer::GeometryManager::GeometryManager(layer::Manager* InManager)
{
	Manager = InManager;
}

layer::GeometryManager::~GeometryManager()
{
	GeometryDatas.DeleteAll(Mem_Work);
}

layer::GeometryData* layer::GeometryManager::CreateGeometryData(const layer::bin::GeometryData* InBinData)
{
	for (layer::GeometryData* GeometryData : GeometryDatas)
	{
		if (GeometryData->GetBinData() == InBinData)
		{
			GeometryData->AddRef();

			return GeometryData;
		}
	}

	layer::GeometryData* GeometryData = mm::New<layer::GeometryData>(MM_TAG_ALLOC(Mem_Work), InBinData, this);

	GeometryDatas.Add(GeometryData);

	return GeometryData;
}

void layer::GeometryManager::ReleaseGeometryData(layer::GeometryData* InGeometryData)
{
	if (not InGeometryData->DecRef())
	{
		GeometryDatas.Delete(Mem_Work, InGeometryData);
	}
}
