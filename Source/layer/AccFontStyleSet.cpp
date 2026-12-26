#include "AccFontStyleSet.h"

#include "FontStyleSet.h"

layer::AccFontStyleSet::AccFontStyleSet(layer::Base* InObj)
{
	MM_ASSERT(InObj);
	MM_ASSERT(InObj->GetType() == layer::Type_FontStyleSet);
	StyleSet = mm::BaseCast<layer::FontStyleSet>(InObj);
}

mm::Vector<layer::FontStyleColor>& layer::AccFontStyleSet::CreateColors(uint32 InColorCount)
{
	return StyleSet->CreateColors(InColorCount);
}

mm::Vector<layer::FontStyleIcon>& layer::AccFontStyleSet::CreateIcons(uint32 InIconCount)
{
	return StyleSet->CreateIcons(InIconCount);
}

const char* layer::AccFontStyleSet::GetFamilyName(uint32 InIndex) const
{
	return StyleSet->GetFamilyName(InIndex);
}

mm::Vec2 layer::AccFontStyleSet::GetScale(uint32 InIndex) const
{
	return StyleSet->GetScale(InIndex);
}

uint32 layer::AccFontStyleSet::GetStyleCount() const
{
	return StyleSet->GetStyleCount();
}
