#include "DrMdoGeometryManager.h"

#include "DrManager.h"
#include "DrMdoGeometryData.h"

ml::DrMdoGeometryManager::DrMdoGeometryManager()
{
	InstanceBuffer.Initialize(0x1800000, grlib::BufferAccessFlag_Write);
	InstanceBuffer.SetDebugName("Instances");
}

ml::DrMdoGeometryManager::~DrMdoGeometryManager()
{
	GeometryDataList.DeleteAll(ml::DrManager::Get().GetClassMem());
}

void ml::DrMdoGeometryManager::BeginUpdate()
{
	InstanceBuffer.Begin();
}

void ml::DrMdoGeometryManager::EndUpdate()
{
	InstanceBuffer.Flush();
}

void ml::DrMdoGeometryManager::Update()
{
	for (ml::DrMdoGeometryData* GeometryData : GeometryDataList)
	{
		GeometryData->Update();
	}
}

ml::DrMdoGeometryData* ml::DrMdoGeometryManager::CreateGeometryData(const ml::bin::DrMdoGeometryData* InBinGeometryData)
{
	for (ml::DrMdoGeometryData* GeometryData : GeometryDataList)
	{
		if (GeometryData->GetBinGeometryData() == InBinGeometryData)
		{
			GeometryData->AddRef();

			return GeometryData;
		}
	}

	ml::DrMdoGeometryData* GeometryData = mm::New<ml::DrMdoGeometryData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InBinGeometryData);

	GeometryDataList.Add(GeometryData);

	return GeometryData;
}

ml::DrMdoGeometryData* ml::DrMdoGeometryManager::CreateGeometryData(ml::DrStreamingList* InStreamingList)
{
	for (ml::DrMdoGeometryData* GeometryData : GeometryDataList)
	{
		if (GeometryData->GetStreamingList() == InStreamingList)
		{
			GeometryData->AddRef();

			return GeometryData;
		}
	}

	ml::DrMdoGeometryData* GeometryData = mm::New<ml::DrMdoGeometryData>(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()), InStreamingList);

	GeometryDataList.Add(GeometryData);

	return GeometryData;
}

void ml::DrMdoGeometryManager::ReleaseGeometryData(ml::DrMdoGeometryData* InGeometryData)
{
	if (not InGeometryData->DecRef())
	{
		GeometryDataList.Delete(ml::DrManager::Get().GetClassMem(), InGeometryData);
	}
}

grlib::InstanceBuffer2* ml::DrMdoGeometryManager::GetInstanceBuffer()
{
	return &InstanceBuffer;
}
