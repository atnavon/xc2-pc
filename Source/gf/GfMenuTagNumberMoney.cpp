#include "GfMenuTagNumberMoney.h"

#include "fw/Language.h"

#include "mm/InlineString.h"
#include "mm/Pair.h"

#include "ui/Util.h"

const char* GfMenuTagNumberMoney::GetTag() const
{
	return "ML:number_money";
}

const char* GfMenuTagNumberMoney::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	static mm::Str16 Buffer;

	if (ui::Util::GetMoneySeparator(fw::Language::GetTextLanguage()))
	{
		Buffer = "%s";
	}
	else
	{
		Buffer = "%d";
	}

	return Buffer;
}
