#pragma once

#include "ml.h"

#include "DrMdoAfterImage.h"
#include "DrMdoCtlObj.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ml)

class DrMdoCtlNom : public ml::DrMdoCtlObj
{
public:
	explicit DrMdoCtlNom(const void* InBinData, const char* InStreamingFilePath, ml::DrManager* InDrawManager, uint8 InViewIndex);
	virtual ~DrMdoCtlNom() override;
	virtual void Release() override;
	virtual void SetDisp(bool bInEnable) override;
	virtual void InitResource() override;
	virtual void Update() override;
	virtual void UpdateDispOff() override;
	virtual void UpdateShadowCache(uint64 InDirtyTileBitmap) override;
	virtual void RenderShadow(ml::DrPixelShadowObj* InShadowObj) override;
	virtual void RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj) override;
	virtual void RenderShadowCacheOnly() override;
	virtual void RenderOcclusion() override;
	void InitializeNom();
	void FinalizeNom();
	void SetupModelUniformBlock();
	void SetupRender();
	void RenderDepthPrepass();
	void RenderThickness(bool bInFirstPass);
	void RenderOpacity();
	void RenderGBufferLast();
	void RenderRefraction();
	void RenderAlpha();
	void RenderSpAlpha();
	void RenderEarlyAlpha();
	void RenderLateAlpha();
	void RenderCloudBackAlpha();
	void UpdateScreenShare(const ml::DrCalcViewManager& InViewManager);
	void UpdateStreaming();
	void UpdateOcclusion();
	void UpdateModelUniformBlock();
	void UpdateVolumeFadeUniformBlock();
	void UpdateRimBloomUniformBlock();
	void UpdateShaderParams();
	void UpdateAfterImage();
	bool UpdateRenderList();
	void UpdateShadowRender(bool bInAnyRender);
	void RenderPass(ml::DrMdoRenderPass InPass);
	void RenderEarlyAlphaPass();
	void RenderLateAlphaPass();
	void RenderCloudBackAlphaPass();
	void RenderDepthPass();
	void RenderThicknessPass(bool bInFirstPass);
	void RenderShadowMap();
	void RenderShadowPass();
	void RenderModel(const ml::bin::DrMdoModel* InBinModel, const ml::DrMdoRenderListItem* InRenderListHead);
	void CreateAfterImage(const ml::DrMdoAfterImageParams& InParams);
	void RemoveAfterImage();
	void Clone(ml::DrMdoCtlNom* InCloneModel);
	ml::DrMdoPartData* GetPartData() const;
	ml::DrMdoEtcParamData* GetEtcParamData() const;
	ml::DrMdoParticleMesh* GetParticleMesh() const;
	const char* GetStreamingFilePath() const;

private:
	void* NomWorkBuffer = nullptr;
	ml::DrMdoZSortObjNom* SortObj = nullptr;
	ml::DrMdoZSortObjNomEarlyAlpha* EarlyAlphaSortObj = nullptr;
	ml::DrMdoZSortObjNomLateAlpha* LateAlphaSortObj = nullptr;
	ml::DrMdoZSortObjNomCloudBackAlpha* CloudBackAlphaSortObj = nullptr;
	ml::DrMdoRenderListItem** EarlyAlphaRenderListHeads = nullptr;
	ml::DrMdoRenderListItem** LateAlphaRenderListHeads = nullptr;
	ml::DrMdoRenderListItem** CloudBackAlphaRenderListHeads = nullptr;
	ml::DrMdoAlphaTableData* AlphaTableData = nullptr;
	ml::DrMdoMorphParamsData* MorphParamsData = nullptr;
	ml::DrMdoShaderParamData* ShaderParamData = nullptr;
	ml::DrMdoParticleMesh* ParticleMesh = nullptr;
	ml::DrMdoLightData* LightData = nullptr;
	ml::DrMdoPartData* PartData = nullptr;
	ml::DrMdoLodData* LodData = nullptr;
	ml::DrMdoClipData* ClipData = nullptr;
	ml::DrMdoEtcParamData* EtcParamData = nullptr;
	ml::DrStreamingList* StreamingList = nullptr;
	ml::DrMdoAfterImage* PendingAfterImage_Dbl[2] = {};
	ml::DrMdoAfterImage* AfterImage = nullptr;
	uint64 ShadowCacheTileBitmap = 0;
	bool bShadowCacheModelRegistered = false;
	mm::Str256 StreamingFilePath;
};

MM_NAMESPACE_END()
