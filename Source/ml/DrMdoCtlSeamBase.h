#pragma once

#include "ml.h"

#include "DrMdoCtlSeamEnv.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamBase : public ml::DrMdoCtlSeamEnv
{
public:
	explicit DrMdoCtlSeamBase(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamBase() override;
	void FinalizeBase();
	void UpdateBase();
	void UpdateBaseRead();
	void UpdateBaseRenderLists();
	void UpdateBaseReadRequests();
	bool UpdateBaseReadRequests(const mm::Vec3& InReadPos);
	void UpdateBaseShadowCache(uint64 InDirtyTileBitmap);
	void RenderBaseShadow(ml::DrPixelShadowObj* InShadowObj);
	void RenderBaseShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj);
	void RenderBaseDepthPrepass();
	void RenderBaseThickness(bool bInFirstPass);
	void RenderBasePass(ml::DrMdoRenderPass InPass);
	ml::DrMdoSeamBaseChunk* AllocBaseChunk();
	void FreeBaseChunk(ml::DrMdoSeamBaseChunk* InChunk);
	void InitializeBaseChunk(ml::DrMdoSeamBaseChunk& InChunk);
};

MM_NAMESPACE_END()
