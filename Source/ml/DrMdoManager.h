#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

struct DrMdoRenderInfo
{
	bool bVolume = false;
	bool bLightPrepass = false;
	bool bRefraction = false;
	bool bFullscreenShadow = false;
	bool bGlass = false;
	bool bSpGlass = false;
	bool bLightEmissive = false;
	bool bLightBloom = false;
	bool bModel = false;
};

class DrMdoManager : public mm::NoCopy
{
public:
	explicit DrMdoManager(ml::DrManager* InDrawManager);
	~DrMdoManager();
	ml::DrMdoZSortManager& GetZSortManager();
	ml::DrMdoTextureManager& GetTextureManager();
	ml::DrMdoSamplerManager& GetSamplerManager();
	ml::DrMdoGeometryManager& GetGeometryManager();
	ml::DrMdoEtcBufferManager& GetEtcBufferManager();
	ml::DrMdoOccMatrixManager& GetOccMatrixManager();
	ml::DrMdoQueryRenderer& GetQueryRenderer();
	ml::DrMdoMpfManager* GetMpfManager();
	ml::DrMdoRenderInfo& GetRenderInfo();
	ml::DrMdoCtlObj* CreateModel(const void* InData, const char* InStreamingFilePath, uint8 InViewIndex);
	ml::DrMdoCtlObj* CreateInstantModel(const void* InData, const char* InStreamingFilePath, uint8 InViewIndex);
	ml::DrMdoCtlGrp* CreateGroup(uint8 InGroupCount, uint8 InViewIndex);
	ml::DrMdoCtlGrp* CreateInstantGroup(uint8 InGroupCount, uint8 InViewIndex);
	ml::DrMdoQuery* CreateQuery(uint8 InViewIndex);
	ml::DrMdoQuery* CreateEffectQuery(uint8 InViewIndex);
	ml::DrMdoStreamObj* CreateStreamObj(const char* InPath);
	void SetDisplayGroup(uint8 InGroup, bool bEnabled);
	bool IsDisplayGroup(uint8 InGroup) const;
	void BeginUpdate();
	void EndUpdate();
	void Update();
	void UpdateView();
	void UpdateViewOffScreen();
	void ListAddDelete(uint8 InViewIndex);
	void ListUpdate(uint8 InViewIndex);
	void SetActiveView(uint8 InViewIndex);
	void AddView(uint8 InViewIndex);
	void RemoveView(uint8 InViewIndex);
	void SetupRender();
	void UpdateShadowCache(uint64 InDirtyTileBitmap);
	void RenderDepthPrepass();
	void RenderThicknessFirst();
	void RenderThicknessSecond();
	void RenderOpacity();
	void RenderGBufferLast();
	void RenderRefraction();
	void RenderAlpha();
	void RenderSpAlpha();
	bool RenderShadow(ml::DrPixelShadowObj* InShadowObj);
	void RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj);
	void RenderShadowCacheAdd(uint32 InTableIndex);
	void RenderShadowCacheOnly();
	void RenderOcclusion(bool bInFullResDepth);
	void RegisterMpfModel();
	void UnregisterMpfModel();

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrMdoTextureManager* TextureManager = nullptr;
	ml::DrMdoSamplerManager* SamplerManager = nullptr;
	ml::DrMdoGeometryManager* GeometryManager = nullptr;
	ml::DrMdoEtcBufferManager* EtcBufferManager = nullptr;
	ml::DrMdoOccMatrixManager* OccMatrixManager = nullptr;
	ml::DrMdoQueryRenderer* QueryRenderer = nullptr;
	ml::DrMdoMpfManager* MpfManager = nullptr;
	uint32 MpfModelCount = 0;
	uint8 ActiveViewIndex = NO_INDEX;
	uint32 DisplayGroupBitmap = UINT32_MAX;
	uint32 QueryViewBitmap = 0;
	mm::IntrusiveList<ml::DrMdoCtl>* ActiveModelList = nullptr;
	mm::IntrusiveList<ml::DrMdoQuery>* ActiveQueryList = nullptr;
	ml::DrMdoZSortManager* ActiveZSortManager = nullptr;
	ml::DrMdoRenderInfo* ActiveRenderInfo = nullptr;
	mm::IntrusiveList<ml::DrMdoCtl> ModelLists[ml::RENDER_VIEW_MAX];
	mm::IntrusiveList<ml::DrMdoQuery> QueryLists[ml::RENDER_VIEW_MAX];
	mm::IntrusiveList<ml::DrMdoStreamObj> StreamObjList;
	ml::DrMdoRenderInfo RenderInfos[ml::RENDER_VIEW_MAX];
	ml::DrMdoZSortManager* ZSortManagers[ml::RENDER_VIEW_MAX] = {};
	mm::IntrusiveList<ml::DrMdoCtl> PendingDeleteModelLists[ml::RENDER_VIEW_MAX];
	mm::IntrusiveList<ml::DrMdoCtl> PendingAddModelList_Dbl[2];
	mm::IntrusiveList<ml::DrMdoQuery> PendingDeleteQueryLists[ml::RENDER_VIEW_MAX];
	mm::IntrusiveList<ml::DrMdoQuery> PendingAddQueryList_Dbl[2];
	mm::IntrusiveList<ml::DrMdoStreamObj> PendingAddStreamObjList_Dbl[2];
};

MM_NAMESPACE_END()
