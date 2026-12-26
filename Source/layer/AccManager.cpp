#include "AccManager.h"

#include "FontFamily.h"
#include "FontIconSet.h"
#include "FontManager.h"
#include "FontStyleSet.h"
#include "Manager.h"
#include "ObjManager.h"
#include "ObjTopLayout.h"
#include "ObjTopMask.h"
#include "ObjTopMem.h"
#include "ObjTopPoly.h"
#include "ObjTopTex.h"
#include "RenderManager.h"

layer::AccManager::AccManager()
{
}

layer::Obj* layer::AccManager::CreateObj(const void* InBinData)
{
	return layer::Manager::Get().GetObjManager().CreateObj(InBinData);
}

layer::Obj* layer::AccManager::CreateLayoutObj()
{
	return layer::Manager::Get().GetObjManager().CreateLayoutObj();
}

layer::Obj* layer::AccManager::CreateMaskObj(const void* InBinData)
{
	return layer::Manager::Get().GetObjManager().CreateMaskObj(InBinData);
}

layer::Obj* layer::AccManager::CreateMemObj(uint32 InMemWidth, uint32 InMemHeight)
{
	return layer::Manager::Get().GetObjManager().CreateMemObj(InMemWidth, InMemHeight);
}

layer::Obj* layer::AccManager::CreateTexObj(grlib::Texture* InTexture)
{
	return layer::Manager::Get().GetObjManager().CreateTexObj(InTexture);
}

layer::Obj* layer::AccManager::CreatePolyObj(const mm::Vec2i16& InPixelSize, uint16 InVertexCount, uint16 InIndexCount, layer::PolyPrimitive InPrimitive)
{
	return layer::Manager::Get().GetObjManager().CreatePolyObj(InPixelSize, InVertexCount, InIndexCount, InPrimitive);
}

layer::Base* layer::AccManager::CreateFontFamily(void* InBinData)
{
	return layer::Manager::Get().GetFontManager().CreateFamily(InBinData);
}

layer::Base* layer::AccManager::CreateFontStyleSet(void* InBinData)
{
	return layer::Manager::Get().GetFontManager().CreateStyleSet(InBinData);
}

layer::Base* layer::AccManager::CreateFontIconSet(void* InBinData)
{
	return layer::Manager::Get().GetFontManager().CreateIconSet(InBinData);
}

layer::Base* layer::AccManager::CreateFontColorMap(void* InBinData)
{
	return layer::Manager::Get().GetFontManager().CreateColorMap(InBinData);
}

void layer::AccManager::SetFrameRate(float InFrameRate)
{
	layer::Manager::Get().SetFrameRate(InFrameRate);
}

void layer::AccManager::SetGamma(float InGamma)
{
	layer::Manager::Get().GetRenderManager().SetGamma(InGamma);
}

mm::Vec2 layer::AccManager::GetInternalScreenSize() const
{
	return layer::Manager::Get().GetInternalScreenSize();
}

mm::Vec2 layer::AccManager::GetRenderScreenSize() const
{
	return layer::Manager::Get().GetRenderScreenSize();
}

float layer::AccManager::GetRenderScale() const
{
	return layer::Manager::Get().GetRenderScale();
}

float layer::AccManager::GetGamma() const
{
	return layer::Manager::Get().GetRenderManager().GetGamma();
}
