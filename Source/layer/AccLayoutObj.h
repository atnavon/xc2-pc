#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccLayoutObj : public mm::NoCopy
{
public:
	explicit AccLayoutObj(layer::Obj* InObj);
	layer::Obj* CreateObj(const void* InBinData);
	layer::Obj* CreateLayoutObj();
	layer::Obj* CreateMaskObj(const void* InBinData);
	layer::Obj* CreateMemObj(uint32 InMemWidth, uint32 InMemHeight);
	layer::Obj* CreateTexObj(grlib::Texture* InTexture);
	layer::Obj* CreatePolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive);
	layer::Obj* CreateFontObj();
	void CreatePriorityTable(uint32 InSize);
	void ReleasePriorityTable();
	void SetAnchorMode(layer::LayoutAnchorMode InMode);
	void SetViewport(const mm::Recti16 InRect);
	void SetViewportMode(bool bInEnable);
	layer::LayoutAnchorMode GetAnchorMode() const;

private:
	layer::ObjTopLayout* LayoutObj = nullptr;
};

MM_NAMESPACE_END()
