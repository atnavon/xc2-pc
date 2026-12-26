#pragma once

#include "layer.h"

#include "Base.h"

#include "mm/InlineString.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class FontStyleSet : public layer::Base
{
public:
	explicit FontStyleSet(const void* InBinData);
	virtual ~FontStyleSet() override;
	virtual void Release() override;
	mm::Vector<layer::FontStyleColor>& CreateColors(uint32 InColorCount);
	mm::Vector<layer::FontStyleIcon>& CreateIcons(uint32 InIconCount);
	const layer::bin::FontStyle* GetBinStyle(uint32 InIndex) const;
	const char* GetFamilyName(uint32 InIndex) const;
	mm::Vec2 GetScale(uint32 InIndex) const;
	bool GetColor(const char* InName, mm::Col3& OutColor) const;
	bool GetIcon(const char* InName, uint32& OutIndex) const;
	float GetRubyScale() const;
	uint32 GetStyleCount() const;

private:
	MM_INTRUSIVE_LIST_OBJ(layer::FontStyleSet);
	const layer::bin::FontStyleSet* BinData = nullptr;
	const layer::bin::FontStyle* BinStyles = nullptr;
	uint32 StyleCount = 0;
	float RubyScale = 0.4f;
	mm::Vector<layer::FontStyleColor>* Colors = nullptr;
	mm::Vector<layer::FontStyleIcon>* Icons = nullptr;
};

struct FontStyleColor
{
	mm::Col3 Value;
	mm::Str16 Name;
};

struct FontStyleIcon
{
	uint32 Index;
	mm::Str16 Name;
};

MM_NAMESPACE_END()
