#include "ObjManager.h"

#include "Obj.h"
#include "ObjBinary.h"
#include "ObjTopDef.h"
#include "ObjTopFont.h"
#include "ObjTopLayout.h"
#include "ObjTopMask.h"
#include "ObjTopMem.h"
#include "ObjTopPoly.h"
#include "ObjTopTex.h"
#include "SortManager.h"

#include "ml/DrDrawWorkInfo.h"

mm::Lock& layer::ObjManager::GetLock()
{
	static mm::Lock Lock;

	return Lock;
}

layer::Obj* layer::ObjManager::CreateStaticObj(const void* InBinData)
{
	const layer::bin::Obj* BinObj = mm::Cast<layer::bin::Obj>(InBinData);

	if (BinObj->Magic == layer::bin::OBJ_LAYOUT_MAGIC)
	{
		if (BinObj->Version == layer::bin::OBJ_VERSION)
		{
			return mm::New<layer::ObjTopLayout>(MM_TAG_ALLOC(Mem_Work), InBinData);
		}
	}
	else if (BinObj->Magic == layer::bin::OBJ_DEF_MAGIC)
	{
		if (BinObj->Version == layer::bin::OBJ_VERSION)
		{
			return mm::New<layer::ObjTopDef>(MM_TAG_ALLOC(Mem_Work), InBinData);
		}
	}

	return nullptr;
}

layer::ObjTopLayout* layer::ObjManager::CreateStaticLayoutObj()
{
	return mm::New<layer::ObjTopLayout>(MM_TAG_ALLOC(Mem_Work));
}

layer::ObjTopMask* layer::ObjManager::CreateStaticMaskObj(const void* InBinData)
{
	const layer::bin::Obj* BinObj = mm::Cast<layer::bin::Obj>(InBinData);

	if (BinObj->Magic == layer::bin::OBJ_DEF_MAGIC)
	{
		if (BinObj->Version == layer::bin::OBJ_VERSION)
		{
			return mm::New<layer::ObjTopMask>(MM_TAG_ALLOC(Mem_Work), InBinData);
		}
	}

	return nullptr;
}

layer::ObjTopMem* layer::ObjManager::CreateStaticMemObj(uint32 InMemWidth, uint32 InMemHeight)
{
	return mm::New<layer::ObjTopMem>(MM_TAG_ALLOC(Mem_Work), InMemWidth, InMemHeight);
}

layer::ObjTopTex* layer::ObjManager::CreateStaticTexObj(grlib::Texture* InTexture)
{
	return mm::New<layer::ObjTopTex>(MM_TAG_ALLOC(Mem_Work), InTexture);
}

layer::ObjTopPoly* layer::ObjManager::CreateStaticPolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive)
{
	return mm::New<layer::ObjTopPoly>(MM_TAG_ALLOC(Mem_Work), InPixelSize, InVertexCount, InIndexCount, InPrimitive);
}

layer::ObjTopFont* layer::ObjManager::CreateStaticFontObj()
{
	return mm::New<layer::ObjTopFont>(MM_TAG_ALLOC(Mem_Work));
}

layer::ObjManager::ObjManager(layer::Manager* InManager)
{
	Manager = InManager;
	SortManager = mm::New<layer::SortManager>(MM_TAG_ALLOC(Mem_Work), 512, 256);
}

layer::ObjManager::~ObjManager()
{
	Objs.DeleteAll(Mem_Work);
	PendingAddObjs_Dbl[0].DeleteAll(Mem_Work);
	PendingAddObjs_Dbl[1].DeleteAll(Mem_Work);
	PendingDeleteObjs.DeleteAll(Mem_Work);

	mm::Delete(Mem_Work, SortManager);
}

void layer::ObjManager::Update(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	DrawWorkInfo = InDrawWorkInfo;

	SortManager->BeginUpdate();

	for (layer::Obj* Obj : Objs)
	{
		Obj->Update(*SortManager, nullptr);
	}

	SortManager->EndUpdate();
}

void layer::ObjManager::Begin()
{
	PendingDeleteObjs.DeleteAll(Mem_Work);

	for (auto Iter = PendingAddObjs_Dbl[layer::DblNow].Iter(); Iter; ++Iter)
	{
		layer::Obj* Obj = *Iter;

		Iter.RemoveCurrent();
		Obj->InitResources();

		Objs.Add(Obj);
	}

	for (auto Iter = Objs.Iter(); Iter; ++Iter)
	{
		layer::Obj* Obj = *Iter;

		if (Obj->IsRelease())
		{
			Iter.RemoveCurrent();

			PendingDeleteObjs.Add(Obj);
		}
	}
}

void layer::ObjManager::Render(const ml::DrDrawWorkInfo* InDrawWorkInfo)
{
	DrawWorkInfo = InDrawWorkInfo;
	SortManager->Render();
}

void layer::ObjManager::AddDeleteObj(layer::Obj* InObj)
{
	PendingDeleteObjs.Add(InObj);
}

layer::Obj* layer::ObjManager::CreateObj(const void* InBinData)
{
	MM_SCOPED_LOCK(GetLock());

	layer::Obj* Obj = CreateStaticObj(InBinData);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

layer::ObjTopLayout* layer::ObjManager::CreateLayoutObj()
{
	MM_SCOPED_LOCK(GetLock());

	layer::ObjTopLayout* Obj = CreateStaticLayoutObj();

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

layer::ObjTopMask* layer::ObjManager::CreateMaskObj(const void* InBinData)
{
	MM_SCOPED_LOCK(GetLock());

	layer::ObjTopMask* Obj = CreateStaticMaskObj(InBinData);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

layer::ObjTopMem* layer::ObjManager::CreateMemObj(uint32 InMemWidth, uint32 InMemHeight)
{
	MM_SCOPED_LOCK(GetLock());

	layer::ObjTopMem* Obj = CreateStaticMemObj(InMemWidth, InMemHeight);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

layer::ObjTopTex* layer::ObjManager::CreateTexObj(grlib::Texture* InTexture)
{
	MM_SCOPED_LOCK(GetLock());

	layer::ObjTopTex* Obj = CreateStaticTexObj(InTexture);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

layer::ObjTopPoly* layer::ObjManager::CreatePolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive)
{
	MM_SCOPED_LOCK(GetLock());

	layer::ObjTopPoly* Obj = CreateStaticPolyObj(InPixelSize, InVertexCount, InIndexCount, InPrimitive);

	PendingAddObjs_Dbl[layer::DblNext].Add(Obj);

	return Obj;
}

layer::SortManager& layer::ObjManager::GetSortManager()
{
	return *SortManager;
}
