#pragma once

#include "ml.h"

#include "DrMdoCtl.h"
#include "DrMdoZSortObjGrp.h"

MM_NAMESPACE(ml)

class DrMdoCtlGrp : public ml::DrMdoCtl
{
public:
	explicit DrMdoCtlGrp(uint8 InGroupCount, ml::DrManager* InDrawManager, uint8 InViewIndex);
	virtual ~DrMdoCtlGrp() override;
	virtual void Update() override;
	virtual void UpdateDispOff() override;
	virtual void UpdateShadowCache(uint64 InDirtyTileBitmap) override;
	virtual void RenderShadow(ml::DrPixelShadowObj* InShadowObj) override;
	virtual void RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj) override;
	virtual void RenderShadowCacheOnly() override;
	virtual void RenderOcclusion() override;
	ml::DrMdoCtlObj* CreateModel(const void* InData, const char* InStreamingFilePath, uint8 InGroupIndex);
	ml::DrMdoCtlObj* CreateInstantModel(const void* InData, const char* InStreamingFilePath, uint8 InGroupIndex);
	void UpdateList();
	void SetupRender();
	void RenderDepthPrepass();
	void RenderThickness(bool bInFirstPass);
	void RenderOpacity();
	void RenderGBufferLast();
	void RenderRefraction();
	void RenderAlpha();
	void RenderSpAlpha();

private:
	uint32 GroupCount = 0;
	uint32 ActiveGroupCount = 0;
	mm::IntrusiveList<ml::DrMdoCtlObj>* ModelLists = nullptr;
	mm::IntrusiveList<ml::DrMdoCtlObj>** ActiveModelLists = nullptr;
	mm::IntrusiveList<ml::DrMdoCtlObj> PendingAddModelList_Dbl[2];
	mm::IntrusiveList<ml::DrMdoCtlObj> PendingDeleteModelList;
	ml::DrMdoZSortObjGrp SortObj;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
