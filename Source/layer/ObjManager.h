#pragma once

#include "layer.h"

#include "mm/IntrusiveList.h"
#include "mm/Lock.h"

MM_NAMESPACE(layer)

class ObjManager
{
public:
	static mm::Lock& GetLock();
	static layer::Obj* CreateStaticObj(const void* InBinData);
	static layer::ObjTopLayout* CreateStaticLayoutObj();
	static layer::ObjTopMask* CreateStaticMaskObj(const void* InBinData);
	static layer::ObjTopMem* CreateStaticMemObj(uint32 InMemWidth, uint32 InMemHeight);
	static layer::ObjTopTex* CreateStaticTexObj(grlib::Texture* InTexture);
	static layer::ObjTopPoly* CreateStaticPolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive);
	static layer::ObjTopFont* CreateStaticFontObj();

	explicit ObjManager(layer::Manager* InManager);
	~ObjManager();
	void Update(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void Begin();
	void Render(const ml::DrDrawWorkInfo* InDrawWorkInfo);
	void AddDeleteObj(layer::Obj* InObj);
	layer::Obj* CreateObj(const void* InBinData);
	layer::ObjTopLayout* CreateLayoutObj();
	layer::ObjTopMask* CreateMaskObj(const void* InBinData);
	layer::ObjTopMem* CreateMemObj(uint32 InMemWidth, uint32 InMemHeight);
	layer::ObjTopTex* CreateTexObj(grlib::Texture* InTexture);
	layer::ObjTopPoly* CreatePolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive);
	layer::SortManager& GetSortManager();

private:
	layer::Manager* Manager = nullptr;
	layer::SortManager* SortManager = nullptr;
	const ml::DrDrawWorkInfo* DrawWorkInfo = nullptr;
	mm::IntrusiveList<layer::Obj> Objs;
	mm::IntrusiveList<layer::Obj> PendingAddObjs_Dbl[2];
	mm::IntrusiveList<layer::Obj> PendingDeleteObjs;
};

MM_NAMESPACE_END()
