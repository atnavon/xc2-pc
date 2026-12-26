#include "GfMenuTagDash.h"

#include "GfBdat_MSG_menu_tag_ms.h"

#include "mm/InlineVector.h"
#include "mm/Pair.h"

const char* GfMenuTagDash::GetTag() const
{
	return "ML:Dash";
}

const char* GfMenuTagDash::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	return menu_tag_ms_name(1);
}
