#include "AccFontObj.h"

#include "FontFamily.h"
#include "FontIconSet.h"
#include "FontManager.h"
#include "FontStyleSet.h"
#include "Manager.h"
#include "ObjTopFont.h"

layer::AccFontObj::AccFontObj(layer::Obj* InObj)
{
	MM_ASSERT(InObj);
	MM_ASSERT(InObj->GetType() == layer::Type_Font);
	Obj = mm::BaseCast<layer::ObjTopFont>(InObj);
}

void layer::AccFontObj::SetText(const char* InText)
{
	layer::FontFamily* Family = Obj->GetFamily();
	layer::FontStyleSet* StyleSet = Obj->GetStyleSet();
	layer::FontIconSet* IconSet = Obj->GetIconSet();
	uint32 StyleIndex = Obj->GetStyleIndex();

	if (not Family)
	{
		Family = layer::Manager::Get().GetFontManager().GetDefaultFamily();
	}

	if (not StyleSet)
	{
		StyleSet = layer::Manager::Get().GetFontManager().GetDefaultStyleSet();
	}

	if (not IconSet)
	{
		IconSet = layer::Manager::Get().GetFontManager().GetDefaultIconSet();
	}

	Obj->SetText(InText, Family, StyleSet, IconSet, StyleIndex);
}

void layer::AccFontObj::SetText(const char* InText, layer::Base* InFamily, uint32 InStyleIndex)
{
	MM_ASSERT(InFamily);
	MM_ASSERT(InFamily->GetType() == layer::Type_FontFamily);

	layer::FontStyleSet* StyleSet = layer::Manager::Get().GetFontManager().GetDefaultStyleSet();
	layer::FontIconSet* IconSet = layer::Manager::Get().GetFontManager().GetDefaultIconSet();

	Obj->SetText(InText, mm::BaseCast<layer::FontFamily>(InFamily), StyleSet, IconSet, InStyleIndex);
}

void layer::AccFontObj::SetDirection(layer::FontDirection InDirection)
{
	Obj->SetDirection(InDirection);
}

void layer::AccFontObj::SetAlignHor(layer::FontAlignHor InAlign)
{
	Obj->SetAlignHor(InAlign);
}

void layer::AccFontObj::SetAlignVert(layer::FontAlignVert InAlign)
{
	Obj->SetAlignVert(InAlign);
}

void layer::AccFontObj::SetBorderWeight(float InWeight)
{
	Obj->SetBorderWeight(InWeight);
}

void layer::AccFontObj::SetSlopeRotation(float InRotation)
{
	Obj->SetSlopeRotation(InRotation);
}

void layer::AccFontObj::SetColorMap(layer::Base* InColorMap, uint32 InIndex)
{
	MM_ASSERT(InColorMap);
	MM_ASSERT(InColorMap->GetType() == layer::Type_FontColorMap);

	Obj->SetColorMap(mm::BaseCast<layer::FontIconSet>(InColorMap), InIndex);
}

layer::FontDirection layer::AccFontObj::GetDirection() const
{
	return Obj->GetDirection();
}

layer::FontAlignHor layer::AccFontObj::GetAlignHor() const
{
	return Obj->GetAlignHor();
}

layer::FontAlignVert layer::AccFontObj::GetAlignVert() const
{
	return Obj->GetAlignVert();
}

float layer::AccFontObj::GetBorderWeight() const
{
	return Obj->GetBorderWeight();
}

float layer::AccFontObj::GetSlopeRotation() const
{
	return Obj->GetSlopeRotation();
}

mm::Vec2i16 layer::AccFontObj::GetTextPixelPosition() const
{
	return Obj->GetTextPixelPosition();
}

mm::Vec2i16 layer::AccFontObj::GetTextPixelSize() const
{
	return Obj->GetTextPixelSize();
}
