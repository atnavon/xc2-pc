#pragma once

#include "layer.h"

#include "ObjTopMem.h"

#include "fw/CommonResource.h"

MM_NAMESPACE(layer)

class AccManager : public mm::NoCopy
{
public:
	AccManager();
	layer::Obj* CreateObj(const void* InBinData);
	layer::Obj* CreateLayoutObj();
	layer::Obj* CreateMaskObj(const void* InBinData);
	layer::Obj* CreateMemObj(uint32 InMemWidth, uint32 InMemHeight);
	layer::Obj* CreateTexObj(grlib::Texture* InTexture);
	layer::Obj* CreatePolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive);
	layer::Base* CreateFontFamily(void* InBinData);
	layer::Base* CreateFontStyleSet(void* InBinData);
	layer::Base* CreateFontIconSet(void* InBinData);
	layer::Base* CreateFontColorMap(void* InBinData);
	void SetFrameRate(float InFrameRate);
	void SetGamma(float InGamma);
	mm::Vec2 GetInternalScreenSize() const;
	mm::Vec2 GetRenderScreenSize() const;
	float GetRenderScale() const;
	float GetGamma() const;
};

MM_NAMESPACE_END()
