#pragma once

#include "ml.h"

#include "DrMdoCtlSeamRead.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamAll : public ml::DrMdoCtlSeamRead
{
public:
	explicit DrMdoCtlSeamAll(const void* InBinData, const char* InStreamingFilePath, ml::DrManager* InDrawManager, uint8 InViewIndex);
	virtual ~DrMdoCtlSeamAll() override;
	virtual void Release() override;
	virtual void InitResource() override;
	virtual void Update() override;
	virtual void UpdateDispOff() override;
	virtual void UpdateOffScreen() override;
	virtual void UpdateShadowCache(uint64 InDirtyTileBitmap) override;
	virtual void RenderShadow(ml::DrPixelShadowObj* InShadowObj) override;
	virtual void RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj) override;
	virtual void RenderShadowCacheAdd(uint32 InTableIndex) override;
	virtual void RenderOcclusion() override;
	void FinalizeSeamAll();
	void UpdateRelease();
	void RenderDepthPrepass();
	void RenderThickness(bool bInFirstPass);
	void RenderOpacity();
	void RenderGBufferLast();
	void RenderRefraction();
	void RenderAlpha();
	void RenderSpAlpha();
	void RenderEnvOpacity();
	void RenderEnvGBufferLast();
	void RenderEnvRefraction();
	void RenderEnvAlpha();
	void RenderEnvSpAlpha();
	bool IsReadSafe() const;
	bool IsRenderSafe() const;
};

MM_NAMESPACE_END()
