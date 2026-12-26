#include "TextCaption.h"

#include "gf/GfMenuObjEventSubtitle.h"

event::TextCaption::TextCaption()
{
}

event::TextCaption::~TextCaption()
{
}

void event::TextCaption::Clear()
{
	if (Flags.Test(event::TextCaptionFlag_Active))
	{
		GfMenuObjEventSubtitle::HideText();
	}

	Text.Clear();
	Flags.Clear();
}

void event::TextCaption::Write(const char* InText, const bdat::Sheet* InTextSheet, uint32 InTextId, uint32 InType)
{
	if (InTextId and InTextSheet and not mm::String::IsEmpty(InText))
	{
		GfMenuObjEventSubtitle::DispText(InTextSheet, InTextId, InType);

		Text = InText;
		Flags.Set(event::TextCaptionFlag_Active);
	}
	else
	{
		GfMenuObjEventSubtitle::HideText();

		Text.Clear();
		Flags.Clear(event::TextCaptionFlag_Active);
	}
}
