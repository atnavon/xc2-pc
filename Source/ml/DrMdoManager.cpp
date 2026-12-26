#include "DrMdoManager.h"

#include "DrManager.h"
#include "DrMdoCtlBinary.h"
#include "DrMdoCtlDummy.h"
#include "DrMdoCtlGrp.h"
#include "DrMdoCtlNom.h"
#include "DrMdoCtlSeamAll.h"
#include "DrMdoEtcBufferManager.h"
#include "DrMdoGeometryManager.h"
#include "DrMdoMpfManager.h"
#include "DrMdoOccMatrixManager.h"
#include "DrMdoQuery.h"
#include "DrMdoQueryRenderer.h"
#include "DrMdoSamplerManager.h"
#include "DrMdoStreamObj.h"
#include "DrMdoTextureManager.h"
#include "DrMdoZSortManager.h"
#include "DrPixelManager.h"
#include "DrPixelShadowObj.h"

#include "grlib/State.h"

#include "mm/Lock.h"

ml::DrMdoManager::DrMdoManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	TextureManager = mm::New<ml::DrMdoTextureManager>(MM_TAG_ALLOC(DrawManager->GetClassMem()));
	SamplerManager = mm::New<ml::DrMdoSamplerManager>(MM_TAG_ALLOC(DrawManager->GetClassMem()));
	GeometryManager = mm::New<ml::DrMdoGeometryManager>(MM_TAG_ALLOC(DrawManager->GetClassMem()));

	EtcBufferManager = mm::New<ml::DrMdoEtcBufferManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, 512, 0x80000);
	OccMatrixManager = mm::New<ml::DrMdoOccMatrixManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager, 255);

	QueryRenderer = mm::New<ml::DrMdoQueryRenderer>(MM_TAG_ALLOC(DrawManager->GetClassMem()), DrawManager);
}

ml::DrMdoManager::~DrMdoManager()
{
	PendingAddStreamObjList_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddStreamObjList_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	StreamObjList.DeleteAll(DrawManager->GetClassMem());

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		ModelLists[i].DeleteAll(DrawManager->GetClassMem());
		PendingDeleteModelLists[i].DeleteAll(DrawManager->GetClassMem());
	}

	PendingAddModelList_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddModelList_Dbl[1].DeleteAll(DrawManager->GetClassMem());

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		QueryLists[i].DeleteAll(DrawManager->GetClassMem());
		PendingDeleteQueryLists[i].DeleteAll(DrawManager->GetClassMem());
	}

	PendingAddQueryList_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddQueryList_Dbl[1].DeleteAll(DrawManager->GetClassMem());

	mm::Delete(DrawManager->GetSysMem(), OccMatrixManager);
	mm::Delete(DrawManager->GetSysMem(), EtcBufferManager);
	mm::Delete(DrawManager->GetClassMem(), QueryRenderer);
	mm::Delete(DrawManager->GetClassMem(), GeometryManager);
	mm::Delete(DrawManager->GetClassMem(), SamplerManager);
	mm::Delete(DrawManager->GetClassMem(), TextureManager);

	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		RemoveView(i);
	}

	mm::Delete(DrawManager->GetSysMem(), MpfManager);
}

ml::DrMdoZSortManager& ml::DrMdoManager::GetZSortManager()
{
	return *ActiveZSortManager;
}

ml::DrMdoTextureManager& ml::DrMdoManager::GetTextureManager()
{
	return *TextureManager;
}

ml::DrMdoSamplerManager& ml::DrMdoManager::GetSamplerManager()
{
	return *SamplerManager;
}

ml::DrMdoGeometryManager& ml::DrMdoManager::GetGeometryManager()
{
	return *GeometryManager;
}

ml::DrMdoEtcBufferManager& ml::DrMdoManager::GetEtcBufferManager()
{
	return *EtcBufferManager;
}

ml::DrMdoOccMatrixManager& ml::DrMdoManager::GetOccMatrixManager()
{
	return *OccMatrixManager;
}

ml::DrMdoQueryRenderer& ml::DrMdoManager::GetQueryRenderer()
{
	return *QueryRenderer;
}

ml::DrMdoMpfManager* ml::DrMdoManager::GetMpfManager()
{
	return MpfManager;
}

ml::DrMdoRenderInfo& ml::DrMdoManager::GetRenderInfo()
{
	return *ActiveRenderInfo;
}

ml::DrMdoCtlObj* ml::DrMdoManager::CreateModel(const void* InData, const char* InStreamingFilePath, uint8 InViewIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	const ml::bin::DrMdoCtlData* CtlData = mm::Cast<ml::bin::DrMdoCtlData>(InData);
	ml::DrMdoCtlObj* ModelObj = nullptr;

	if (CtlData->Magic == ml::bin::DrMdoCtlMagic_Nom)
	{
		if (CtlData->Version == 10112)
		{
			ModelObj = mm::New<ml::DrMdoCtlNom>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, InStreamingFilePath, DrawManager, InViewIndex);
		}
		else
		{
			ModelObj = mm::New<ml::DrMdoCtlDummy>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, DrawManager, InViewIndex);
		}
	}
	else if (CtlData->Magic == ml::bin::DrMdoCtlMagic_Seam)
	{
		if (CtlData->Version == 10112)
		{
			ModelObj = mm::New<ml::DrMdoCtlSeamAll>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, InStreamingFilePath, DrawManager, InViewIndex);
		}
		else
		{
			ModelObj = mm::New<ml::DrMdoCtlDummy>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, DrawManager, InViewIndex);
		}
	}
	else
	{
		MM_UNREACHABLE();
	}

	PendingAddModelList_Dbl[ml::DrDblNext].Add(ModelObj);

	return ModelObj;
}

ml::DrMdoCtlObj* ml::DrMdoManager::CreateInstantModel(const void* InData, const char* InStreamingFilePath, uint8 InViewIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	const ml::bin::DrMdoCtlData* CtlData = mm::Cast<ml::bin::DrMdoCtlData>(InData);
	ml::DrMdoCtlObj* ModelObj = nullptr;

	if (CtlData->Magic == ml::bin::DrMdoCtlMagic_Nom)
	{
		if (CtlData->Version == 10112)
		{
			ModelObj = mm::New<ml::DrMdoCtlNom>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, InStreamingFilePath, DrawManager, InViewIndex);
		}
		else
		{
			ModelObj = mm::New<ml::DrMdoCtlDummy>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, DrawManager, InViewIndex);
		}
	}
	else if (CtlData->Magic == ml::bin::DrMdoCtlMagic_Seam)
	{
		if (CtlData->Version == 10112)
		{
			ModelObj = mm::New<ml::DrMdoCtlSeamAll>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, InStreamingFilePath, DrawManager, InViewIndex);
		}
		else
		{
			ModelObj = mm::New<ml::DrMdoCtlDummy>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, DrawManager, InViewIndex);
		}
	}
	else
	{
		MM_UNREACHABLE();
	}

	ModelObj->InitResource();
	ModelObj->SetVolumeClip(false);
	ModelObj->SetDoubleBufferAlpha(false);

	ModelLists[InViewIndex].Add(ModelObj);

	return ModelObj;
}

ml::DrMdoCtlGrp* ml::DrMdoManager::CreateGroup(uint8 InGroupCount, uint8 InViewIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrMdoCtlGrp* ModelGroup = mm::New<ml::DrMdoCtlGrp>(MM_TAG_ALLOC(DrawManager->GetClassMem()), InGroupCount, DrawManager, InViewIndex);

	PendingAddModelList_Dbl[ml::DrDblNext].Add(ModelGroup);

	return ModelGroup;
}

ml::DrMdoCtlGrp* ml::DrMdoManager::CreateInstantGroup(uint8 InGroupCount, uint8 InViewIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrMdoCtlGrp* ModelGroup = mm::New<ml::DrMdoCtlGrp>(MM_TAG_ALLOC(DrawManager->GetClassMem()), InGroupCount, DrawManager, InViewIndex);

	ModelGroup->InitResource();

	ModelLists[InViewIndex].Add(ModelGroup);

	return ModelGroup;
}

ml::DrMdoQuery* ml::DrMdoManager::CreateQuery(uint8 InViewIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrMdoQuery* Query = mm::New<ml::DrMdoQuery>(MM_TAG_ALLOC(DrawManager->GetClassMem()), InViewIndex, false);

	PendingAddQueryList_Dbl[ml::DrDblNext].Add(Query);

	return Query;
}

ml::DrMdoQuery* ml::DrMdoManager::CreateEffectQuery(uint8 InViewIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrMdoQuery* Query = mm::New<ml::DrMdoQuery>(MM_TAG_ALLOC(DrawManager->GetClassMem()), InViewIndex, true);

	QueryLists[InViewIndex].Add(Query);

	return Query;
}

ml::DrMdoStreamObj* ml::DrMdoManager::CreateStreamObj(const char* InPath)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrMdoStreamObj* StreamObj = mm::New<ml::DrMdoStreamObj>(MM_TAG_ALLOC(DrawManager->GetClassMem()), InPath);

	PendingAddStreamObjList_Dbl[ml::DrDblNext].Add(StreamObj);

	return StreamObj;
}

void ml::DrMdoManager::SetDisplayGroup(uint8 InGroup, bool bEnabled)
{
	mm::Bit::Set(DisplayGroupBitmap, InGroup, bEnabled);
}

bool ml::DrMdoManager::IsDisplayGroup(uint8 InGroup) const
{
	return mm::Bit::Test(DisplayGroupBitmap, InGroup);
}

void ml::DrMdoManager::BeginUpdate()
{
	if (MpfManager)
	{
		MpfManager->BeginUpdate();
	}

	GeometryManager->BeginUpdate();
	OccMatrixManager->BeginUpdate();
	EtcBufferManager->BeginUpdate();
	SamplerManager->BeginUpdate();
}

void ml::DrMdoManager::EndUpdate()
{
	if (MpfManager)
	{
		MpfManager->EndUpdate();
	}

	GeometryManager->EndUpdate();
	OccMatrixManager->EndUpdate();
	EtcBufferManager->EndUpdate();
}

void ml::DrMdoManager::Update()
{
	PendingAddModelList_Dbl[ml::DrDblNow].Clear();
	PendingAddQueryList_Dbl[ml::DrDblNow].Clear();

	TextureManager->Update();
	GeometryManager->Update();

	for (auto Iter = PendingAddStreamObjList_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrMdoStreamObj* StreamObj = *Iter;

		Iter.RemoveCurrent();

		StreamObjList.Add(StreamObj);
	}

	for (auto Iter = StreamObjList.Iter(); Iter; ++Iter)
	{
		ml::DrMdoStreamObj* StreamObj = *Iter;

		if (StreamObj->Update())
		{
			Iter.DeleteCurrent(DrawManager->GetClassMem());
		}
	}
}

void ml::DrMdoManager::UpdateView()
{
	*ActiveRenderInfo = ml::DrMdoRenderInfo();

	ActiveZSortManager->BeginUpdateView();

	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		if (Model->IsDisp() and IsDisplayGroup(Model->GetDisplayGroup()))
		{
			Model->Update();
		}
		else
		{
			Model->UpdateDispOff();
		}
	}

	mm::Bit::Clear(QueryViewBitmap, ActiveViewIndex);

	bool bAnyQuery = false;

	for (ml::DrMdoQuery* Query : *ActiveQueryList)
	{
		if (Query->Update())
		{
			bAnyQuery = true;
		}
	}

	if (bAnyQuery)
	{
		mm::Bit::Set(QueryViewBitmap, ActiveViewIndex);
	}

	if (ActiveViewIndex == 0)
	{
		DrawManager->GetCloudManager().UpdateView(&DrawManager->GetWorkInfo(), *ActiveZSortManager);
	}

	ActiveZSortManager->EndUpdateView();
}

void ml::DrMdoManager::UpdateViewOffScreen()
{
	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		Model->UpdateOffScreen();
	}

	for (ml::DrMdoQuery* Query : *ActiveQueryList)
	{
		Query->Update();
	}
}

void ml::DrMdoManager::ListAddDelete(uint8 InViewIndex)
{
	PendingDeleteModelLists[InViewIndex].DeleteAll(DrawManager->GetClassMem());
	PendingDeleteQueryLists[InViewIndex].DeleteAll(DrawManager->GetClassMem());

	for (auto Iter = PendingAddModelList_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrMdoCtl* Model = *Iter;

		if (Model->GetViewIndex() == InViewIndex)
		{
			Iter.RemoveCurrent();

			Model->InitResource();

			ModelLists[InViewIndex].Add(Model);
		}
	}

	for (auto Iter = PendingAddQueryList_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrMdoQuery* Query = *Iter;

		if (Query->GetViewIndex() == InViewIndex)
		{
			Iter.RemoveCurrent();

			QueryLists[InViewIndex].Add(Query);
		}
	}
}

void ml::DrMdoManager::ListUpdate(uint8 InViewIndex)
{
	for (auto Iter = ModelLists[InViewIndex].Iter(); Iter; ++Iter)
	{
		ml::DrMdoCtl* Model = *Iter;

		if (Model->IsPendingRelease())
		{
			Iter.RemoveCurrent();

			PendingDeleteModelLists[InViewIndex].Add(Model);
		}
	}

	for (auto Iter = QueryLists[InViewIndex].Iter(); Iter; ++Iter)
	{
		ml::DrMdoQuery* Query = *Iter;

		if (Query->IsPendingRelease())
		{
			Iter.RemoveCurrent();

			PendingDeleteQueryLists[InViewIndex].Add(Query);
		}
	}
}

void ml::DrMdoManager::SetActiveView(uint8 InViewIndex)
{
	ActiveViewIndex = InViewIndex;
	ActiveRenderInfo = &RenderInfos[InViewIndex];
	ActiveZSortManager = ZSortManagers[InViewIndex];
	ActiveModelList = &ModelLists[InViewIndex];
	ActiveQueryList = &QueryLists[InViewIndex];
}

void ml::DrMdoManager::AddView(uint8 InViewIndex)
{
	ZSortManagers[InViewIndex] = mm::New<ml::DrMdoZSortManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager);
}

void ml::DrMdoManager::RemoveView(uint8 InViewIndex)
{
	mm::SafeDelete(DrawManager->GetSysMem(), ZSortManagers[InViewIndex]);
}

void ml::DrMdoManager::SetupRender()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->SetupRender();
}

void ml::DrMdoManager::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		Model->UpdateShadowCache(InDirtyTileBitmap);
	}
}

void ml::DrMdoManager::RenderDepthPrepass()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderDepthPrepass();
}

void ml::DrMdoManager::RenderThicknessFirst()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderThicknessFirst();
}

void ml::DrMdoManager::RenderThicknessSecond()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderThicknessSecond();
}

void ml::DrMdoManager::RenderOpacity()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderOpacity();
}

void ml::DrMdoManager::RenderGBufferLast()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	grlib::State::BarrierOrderFragments();

	ActiveZSortManager->RenderGBufferLast();
}

void ml::DrMdoManager::RenderRefraction()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderRefraction();
}

void ml::DrMdoManager::RenderAlpha()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderAlpha();
}

void ml::DrMdoManager::RenderSpAlpha()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	ActiveZSortManager->RenderSpAlpha();
}

bool ml::DrMdoManager::RenderShadow(ml::DrPixelShadowObj* InShadowObj)
{
	InShadowObj->RenderReset();

	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		if (Model->IsDisp() and IsDisplayGroup(Model->GetDisplayGroup()))
		{
			Model->RenderShadow(InShadowObj);
		}
	}

	if (not InShadowObj->RenderEnd())
	{
		return false;
	}

	DrawManager->GetPixelManager().ResetRenderTarget();

	return true;
}

void ml::DrMdoManager::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		if (Model->IsDisp() and IsDisplayGroup(Model->GetDisplayGroup()))
		{
			Model->RenderShadowCache(InShadowCacheObj);
		}
	}
}

void ml::DrMdoManager::RenderShadowCacheAdd(uint32 InTableIndex)
{
	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		if (Model->IsDisp() and IsDisplayGroup(Model->GetDisplayGroup()))
		{
			Model->RenderShadowCacheAdd(InTableIndex);
		}
	}
}

void ml::DrMdoManager::RenderShadowCacheOnly()
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		if (Model->IsDisp() and IsDisplayGroup(Model->GetDisplayGroup()))
		{
			Model->RenderShadowCacheOnly();
		}
	}
}

void ml::DrMdoManager::RenderOcclusion(bool bInFullResDepth)
{
	if (DrawManager->IsViewRenderSkip(ActiveViewIndex))
	{
		return;
	}

	DrawManager->GetPixelManager().BeginRenderOcclusion(bInFullResDepth);

	for (ml::DrMdoCtl* Model : *ActiveModelList)
	{
		if (Model->IsDisp() and IsDisplayGroup(Model->GetDisplayGroup()))
		{
			Model->RenderOcclusion();
		}
	}

	DrawManager->GetPixelManager().EndRenderOcclusion();

	if (mm::Bit::Test(QueryViewBitmap, ActiveViewIndex))
	{
		QueryRenderer->BeginRender(bInFullResDepth);

		for (ml::DrMdoQuery* Query : *ActiveQueryList)
		{
			Query->Render();
		}

		QueryRenderer->EndRender();
	}
}

void ml::DrMdoManager::RegisterMpfModel()
{
	MpfModelCount++;

	if (MpfModelCount == 1)
	{
		MpfManager = mm::New<ml::DrMdoMpfManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), DrawManager);
	}
}

void ml::DrMdoManager::UnregisterMpfModel()
{
	MM_ASSERT(MpfModelCount > 0);

	--MpfModelCount;

	if (MpfModelCount == 0)
	{
		mm::SafeDelete(DrawManager->GetSysMem(), MpfManager);
	}
}
