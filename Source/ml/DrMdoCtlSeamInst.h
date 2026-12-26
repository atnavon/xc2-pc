#pragma once

#include "ml.h"

#include "DrMdoCtlSeamBase.h"

MM_NAMESPACE(ml)

class DrMdoCtlSeamInst : public ml::DrMdoCtlSeamBase
{
public:
	explicit DrMdoCtlSeamInst(uint8 InViewIndex);
	virtual ~DrMdoCtlSeamInst() override;
	void FinalizeInst();
	void UpdateInst();
	void UpdateInstRead();
	void UpdateInstRenderLists();
	void UpdateInstRenderFlags();
	void UpdateInstReadRequests();
	bool UpdateInstReadRequests(const mm::Vec3& InReadPos);
	void RenderInstShadow(ml::DrPixelShadowObj* InShadowObj);
	void UpdateInstShadowCache(uint64 InDirtyTileBitmap);
	void RenderInstShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj);
	void RenderInstOcclusion();
	void RenderInstShadowCacheAdd(uint32 InTableIndex);
	void RenderInstDepthPrepass();
	void RenderInstThickness(bool bInFirstPass);
	void RenderInstPass(ml::DrMdoRenderPass InPass);
	void RenderInstModelShadowCache(const ml::bin::DrMdoModel* InBinModel, const mm::Mat44& InWorldViewProjMatrix, uint32 InGeometryListResourceIndex);
	void RenderInstModelShadowCacheNodeAnim(const ml::bin::DrMdoModel* InBinModel, uint32 InGeometryListResourceIndex, uint32 InInstanceOffset, uint32 InInstanceCount, grlib::Buffer2* InShadowUniformBlock);
	ml::DrMdoSeamInstChunk* AllocInstChunk();
	void FreeInstChunk(ml::DrMdoSeamInstChunk* InChunk);
	void InitializeInstChunk(ml::DrMdoSeamInstChunk& InChunk);
};

MM_NAMESPACE_END()
