#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum TextCaptionFlag : uint8
{
	TextCaptionFlag_Active,
	TextCaptionFlag_COUNT,
};

MM_ENUM_BITMAP(TextCaptionFlag, TextCaptionFlags);

class TextCaption : public mm::NoCopy
{
public:
	TextCaption();
	~TextCaption();
	void Clear();
	void Write(const char* InText, const bdat::Sheet* InTextSheet, uint32 InTextId, uint32 InType);

private:
	event::TextCaptionFlags Flags;
	mm::Str256 Text;
};

MM_NAMESPACE_END()
