#include "DrMdoCtlGrp.h"

#include "DrManager.h"
#include "DrMdoCtlBinary.h"
#include "DrMdoCtlDummy.h"
#include "DrMdoCtlNom.h"
#include "DrMdoManager.h"
#include "DrMdoZSortManager.h"

ml::DrMdoCtlGrp::DrMdoCtlGrp(uint8 InGroupCount, ml::DrManager* InDrawManager, uint8 InViewIndex)
	: ml::DrMdoCtl(InViewIndex)
	, SortObj(this)
{
	DrawManager = InDrawManager;
	Type = ml::DrMdoCtlType_Grp;
	GroupCount = InGroupCount;

	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<mm::IntrusiveList<ml::DrMdoCtlObj>>(InGroupCount);
	WorkBuilder.Reserve<mm::IntrusiveList<ml::DrMdoCtlObj>*>(InGroupCount);

	WorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(DrawManager->GetClassMem()));

	ModelLists = WorkBuilder.AddMany<mm::IntrusiveList<ml::DrMdoCtlObj>>(InGroupCount);
	ActiveModelLists = WorkBuilder.AddMany<mm::IntrusiveList<ml::DrMdoCtlObj>*>(InGroupCount);
}

ml::DrMdoCtlGrp::~DrMdoCtlGrp()
{
	for (uint32 i = 0; i < GroupCount; ++i)
	{
		ModelLists[i].DeleteAll(DrawManager->GetClassMem());
	}

	mm::Free(DrawManager->GetClassMem(), WorkBuffer);

	PendingAddModelList_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddModelList_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	PendingDeleteModelList.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrMdoCtlGrp::Update()
{
	UpdateList();

	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();

	ActiveGroupCount = 0;

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		if (not ModelLists[i].IsEmpty())
		{
			ActiveModelLists[ActiveGroupCount++] = &ModelLists[i];

			for (ml::DrMdoCtlObj* Model : ModelLists[i])
			{
				if (Model->IsDisp() and ModelManager.IsDisplayGroup(Model->GetDisplayGroup()))
				{
					Model->Update();
				}
				else
				{
					Model->UpdateDispOff();
				}
			}
		}
	}

	bool bAnyRender = false;
	mm::Vec3 BoundsMin;
	mm::Vec3 BoundsMax;

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				if (bAnyRender)
				{
					BoundsMin = mm::Vec3::Min(BoundsMin, Model->GetBoundsMin());
					BoundsMax = mm::Vec3::Max(BoundsMax, Model->GetBoundsMax());
				}
				else
				{
					bAnyRender = true;
					BoundsMin = Model->GetBoundsMin();
					BoundsMax = Model->GetBoundsMax();
				}
			}
		}
	}

	if (bAnyRender)
	{
		ModelManager.GetZSortManager().AddObjWorld(&SortObj, mm::Vec3::Lerp(BoundsMin, BoundsMax, 0.5f));
	}
}

void ml::DrMdoCtlGrp::UpdateDispOff()
{
	UpdateList();

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			Model->UpdateDispOff();
		}
	}
}

void ml::DrMdoCtlGrp::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			Model->UpdateShadowCache(InDirtyTileBitmap);
		}
	}
}

void ml::DrMdoCtlGrp::RenderShadow(ml::DrPixelShadowObj* InShadowObj)
{
	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsDisp() and ModelManager.IsDisplayGroup(Model->GetDisplayGroup()))
			{
				Model->RenderShadow(InShadowObj);
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsDisp() and ModelManager.IsDisplayGroup(Model->GetDisplayGroup()))
			{
				Model->RenderShadowCache(InShadowCacheObj);
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderShadowCacheOnly()
{
	ml::DrMdoManager& ModelManager = DrawManager->GetModelManager();

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (ModelManager.IsDisplayGroup(Model->GetDisplayGroup()))
			{
				Model->RenderShadowCacheOnly();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderOcclusion()
{
	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				Model->RenderOcclusion();
			}
		}
	}
}

ml::DrMdoCtlObj* ml::DrMdoCtlGrp::CreateModel(const void* InData, const char* InStreamingFilePath, uint8 InGroupIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	const ml::bin::DrMdoCtlData* CtlData = mm::Cast<ml::bin::DrMdoCtlData>(InData);
	ml::DrMdoCtlObj* ModelObj = nullptr;

	if (CtlData->Magic == ml::bin::DrMdoCtlMagic_Nom)
	{
		if (CtlData->Version == 10112)
		{
			ModelObj = mm::New<ml::DrMdoCtlNom>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, InStreamingFilePath, DrawManager, ViewIndex);
		}
		else
		{
			ModelObj = mm::New<ml::DrMdoCtlDummy>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, DrawManager, ViewIndex);
		}
	}
	else
	{
		MM_UNREACHABLE();
	}

	InGroupIndex = mm::Math::Min(InGroupIndex, GroupCount - 1);

	ModelObj->SetGroup(InGroupIndex);
	ModelObj->SetVolumeClip(false);

	PendingAddModelList_Dbl[ml::DrDblNext].Add(ModelObj);

	return ModelObj;
}

ml::DrMdoCtlObj* ml::DrMdoCtlGrp::CreateInstantModel(const void* InData, const char* InStreamingFilePath, uint8 InGroupIndex)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	const ml::bin::DrMdoCtlData* CtlData = mm::Cast<ml::bin::DrMdoCtlData>(InData);
	ml::DrMdoCtlObj* ModelObj = nullptr;

	if (CtlData->Magic == ml::bin::DrMdoCtlMagic_Nom)
	{
		if (CtlData->Version == 10112)
		{
			ModelObj = mm::New<ml::DrMdoCtlNom>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, InStreamingFilePath, DrawManager, ViewIndex);
		}
		else
		{
			ModelObj = mm::New<ml::DrMdoCtlDummy>(MM_TAG_ALLOC(DrawManager->GetClassMem()), CtlData, DrawManager, ViewIndex);
		}
	}
	else
	{
		MM_UNREACHABLE();
	}

	InGroupIndex = mm::Math::Min(InGroupIndex, GroupCount - 1);

	ModelObj->InitResource();
	ModelObj->SetGroup(InGroupIndex);
	ModelObj->SetVolumeClip(false);

	ModelLists[InGroupIndex].Add(ModelObj);

	return ModelObj;
}

void ml::DrMdoCtlGrp::UpdateList()
{
	PendingDeleteModelList.DeleteAll(DrawManager->GetClassMem());

	for (auto Iter = PendingAddModelList_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrMdoCtlObj* Model = *Iter;

		Iter.RemoveCurrent();

		Model->InitResource();

		ModelLists[Model->GetGroupIndex()].Add(Model);
	}

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		for (auto Iter = ModelLists[i].Iter(); Iter; ++Iter)
		{
			ml::DrMdoCtlObj* Model = *Iter;

			if (Model->IsPendingRelease())
			{
				Iter.RemoveCurrent();

				PendingDeleteModelList.Add(Model);
			}
		}
	}
}

void ml::DrMdoCtlGrp::SetupRender()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->SetupRender();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderDepthPrepass()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderDepthPrepass();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderThickness(bool bInFirstPass)
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderThickness(bInFirstPass);
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderOpacity()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderOpacity();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderGBufferLast()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderGBufferLast();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderRefraction()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderRefraction();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderAlpha()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderAlpha();
			}
		}
	}
}

void ml::DrMdoCtlGrp::RenderSpAlpha()
{
	if (not ActiveGroupCount)
	{
		return;
	}

	GRL_DRAW_SCOPE(Name);

	for (uint32 i = 0; i < ActiveGroupCount; ++i)
	{
		for (ml::DrMdoCtlObj* Model : *ActiveModelLists[i])
		{
			if (Model->IsRenderList())
			{
				mm::BaseCast<ml::DrMdoCtlNom>(Model)->RenderSpAlpha();
			}
		}
	}
}
