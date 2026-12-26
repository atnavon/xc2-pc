#include "AccLayoutObj.h"

#include "ObjManager.h"
#include "ObjTopFont.h"
#include "ObjTopLayout.h"
#include "ObjTopMask.h"
#include "ObjTopMem.h"
#include "ObjTopPoly.h"
#include "ObjTopTex.h"

layer::AccLayoutObj::AccLayoutObj(layer::Obj* InObj)
{
	MM_ASSERT(InObj->GetType() == layer::Type_Layout);
	LayoutObj = mm::BaseCast<layer::ObjTopLayout>(InObj);
}

layer::Obj* layer::AccLayoutObj::CreateObj(const void* InBinData)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::Obj* Obj = layer::ObjManager::CreateStaticObj(InBinData);

	LayoutObj->AddObj(Obj);

	return Obj;
}

layer::Obj* layer::AccLayoutObj::CreateLayoutObj()
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::ObjTopLayout* Obj = layer::ObjManager::CreateStaticLayoutObj();

	LayoutObj->AddObj(Obj);

	return Obj;
}

layer::Obj* layer::AccLayoutObj::CreateMaskObj(const void* InBinData)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::Obj* Obj = layer::ObjManager::CreateStaticMaskObj(InBinData);

	LayoutObj->AddObj(Obj);

	return Obj;
}

layer::Obj* layer::AccLayoutObj::CreateMemObj(uint32 InMemWidth, uint32 InMemHeight)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::Obj* Obj = layer::ObjManager::CreateStaticMemObj(InMemWidth, InMemHeight);

	LayoutObj->AddObj(Obj);

	return Obj;
}

layer::Obj* layer::AccLayoutObj::CreateTexObj(grlib::Texture* InTexture)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::Obj* Obj = layer::ObjManager::CreateStaticTexObj(InTexture);

	LayoutObj->AddObj(Obj);

	return Obj;
}

layer::Obj* layer::AccLayoutObj::CreatePolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive)
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::Obj* Obj = layer::ObjManager::CreateStaticPolyObj(InPixelSize, InVertexCount, InIndexCount, InPrimitive);

	LayoutObj->AddObj(Obj);

	return Obj;
}

layer::Obj* layer::AccLayoutObj::CreateFontObj()
{
	MM_SCOPED_LOCK(layer::ObjManager::GetLock());

	layer::Obj* Obj = layer::ObjManager::CreateStaticFontObj();

	LayoutObj->AddObj(Obj);

	return Obj;
}

void layer::AccLayoutObj::CreatePriorityTable(uint32 InSize)
{
	LayoutObj->CreatePriorityTable(InSize);
}

void layer::AccLayoutObj::ReleasePriorityTable()
{
	LayoutObj->ReleasePriorityTable();
}

void layer::AccLayoutObj::SetAnchorMode(layer::LayoutAnchorMode InMode)
{
	LayoutObj->SetAnchorMode(InMode);
}

void layer::AccLayoutObj::SetViewport(const mm::Recti16 InRect)
{
	LayoutObj->SetViewport(InRect);
}

void layer::AccLayoutObj::SetViewportMode(bool bInEnable)
{
	LayoutObj->SetViewportMode(bInEnable);
}

layer::LayoutAnchorMode layer::AccLayoutObj::GetAnchorMode() const
{
	return LayoutObj->GetAnchorMode();
}
