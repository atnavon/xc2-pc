#pragma once

#include "ml.h"

#include "DrMdoSeamResource.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoSeamGeometryList : public DrMdoSeamResource
{
public:
	explicit DrMdoSeamGeometryList(uint16 InIndex);
	virtual ~DrMdoSeamGeometryList();
	virtual void InitializeResource(const void* InBinResource, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer) override;
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(ml::DrMdoSeamReadMemManager& InReadMemManager);
	void Finalize();
	float IncreaseReleaseElapsed(float InDeltaFrame);
	void ResetReleaseElapsed();
	uint32 GetDataSize();
	ml::DrMdoGeometryData* GetGeometryData();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamGeometryList);
	float ReleaseElapsed = 0.0f;
	ml::DrMdoGeometryData* GeometryData = nullptr;
};

MM_NAMESPACE_END()
