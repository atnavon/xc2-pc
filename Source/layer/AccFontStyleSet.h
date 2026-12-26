#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccFontStyleSet : public mm::NoCopy
{
public:
	explicit AccFontStyleSet(layer::Base* InObj);
	mm::Vector<layer::FontStyleColor>& CreateColors(uint32 InColorCount);
	mm::Vector<layer::FontStyleIcon>& CreateIcons(uint32 InIconCount);
	const char* GetFamilyName(uint32 InIndex) const;
	mm::Vec2 GetScale(uint32 InIndex) const;
	uint32 GetStyleCount() const;

private:
	layer::FontStyleSet* StyleSet = nullptr;
};

MM_NAMESPACE_END()
