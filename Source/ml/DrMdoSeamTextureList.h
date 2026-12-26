#pragma once

#include "ml.h"

#include "DrMdoSeamResource.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoSeamTextureList : public DrMdoSeamResource
{
public:
	explicit DrMdoSeamTextureList(uint16 InIndex);
	virtual ~DrMdoSeamTextureList();
	virtual void InitializeResource(const void* InBinResource, uint16 InResourceIndex, ml::DrMdoSeamReadBuffer* InReadBuffer) override;
	virtual void FinalizeResource(ml::DrMdoSeamReadMemManager& InReadMemManager) override;
	void Initialize(ml::DrMdoSeamReadMemManager& InReadMemManager);
	void Finalize();
	float IncreaseReleaseElapsed(float InDeltaFrame);
	void ResetReleaseElapsed();
	grlib::Texture* GetTexture(uint16 InIndex);
	uint32 GetDataSize();

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSeamTextureList);
	uint16 TextureCount = 0;
	grlib::Texture* Textures = nullptr;
	float ReleaseElapsed = 0.0f;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
