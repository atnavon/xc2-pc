#include "ObjManager.h"

#include "Obj.h"
#include "ResourceManager.h"

#include "ml/WorkCpu.h"

#include "mm/PackedBufferBuilder.h"

navi::ObjManager::ObjManager(mm::MemHandle InMemHandle, navi::Manager* InManager, navi::ResourceManager* InResourceManager)
{
	MemHandle = InMemHandle;
	ResourceManager = InResourceManager;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<navi::Obj>(navi::OBJ_MAX);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(InMemHandle));

	void* PathBuffer = InResourceManager->GetPathBuffer();
	uint32 PathBufferSize = InResourceManager->GetPathBufferSize();
	uint32 PathBufferStride = mm::Math::AlignDown(PathBufferSize / navi::OBJ_MAX, 4);

	Builder.AddManyFunc<navi::Obj>(navi::OBJ_MAX, [this, PathBuffer, PathBufferStride](navi::Obj* InItem, uint32 InIndex)
	{
		ObjBuffer[InIndex] = InItem;

		InItem->SetPathBuffer(mm::Mem::Stride(PathBuffer, PathBufferStride, InIndex), PathBufferStride);
	});
}

navi::ObjManager::~ObjManager()
{
	for (uint32 i = 0; i < mm::CountOf(ObjBuffer); ++i)
	{
		mm::Destruct(ObjBuffer[i]);
	}

	mm::Free(MemHandle, WorkBuffer);
}

void navi::ObjManager::Update()
{
	UpdateListAdd();
	UpdateListDelete();
	UpdateObjects();
}

void navi::ObjManager::UpdateListAdd()
{
	for (auto Iter = PendingObjList.Iter(); Iter; ++Iter)
	{
		navi::Obj* Obj = *Iter;

		Iter.RemoveCurrent();

		ObjList.Add(Obj);
	}
}

void navi::ObjManager::UpdateListDelete()
{
	for (auto Iter = ObjList.Iter(); Iter; ++Iter)
	{
		navi::Obj* Obj = *Iter;

		if (Obj->IsRelease())
		{
			Iter.RemoveCurrent();

			Obj->Finalize();
		}
	}
}

void navi::ObjManager::UpdateObjects()
{
	if (ResourceManager->IsReset())
	{
		for (navi::Obj* Obj : ObjList)
		{
			Obj->ResetCache();
		}
	}

	float DeltaFrame = ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());
	uint32 CacheMissCount = 0;

	for (navi::Obj* Obj : ObjList)
	{
		bool bCacheMiss = false;

		Obj->Update(ResourceManager, DeltaFrame, CacheMissCount < 23, bCacheMiss);

		if (bCacheMiss)
		{
			CacheMissCount++;
		}
	}
}

navi::Obj* navi::ObjManager::CreateObj()
{
	navi::Obj* Obj = nullptr;

	for (uint32 i = 0; i < mm::CountOf(ObjBuffer); ++i)
	{
		if (not ObjBuffer[i]->IsValid())
		{
			Obj = ObjBuffer[i];

			break;
		}
	}

	if (not Obj)
	{
		return nullptr;
	}

	Obj->Initialize();

	PendingObjList.Add(Obj);

	return Obj;
}

void navi::ObjManager::ReleaseObj(navi::Obj* InObj)
{
	InObj->Release();
}
