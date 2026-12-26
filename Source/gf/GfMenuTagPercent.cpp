#include "GfMenuTagPercent.h"

#include "fw/Language.h"

const char* GfMenuTagPercent::GetTag() const
{
	return "ML:%";
}

const char* GfMenuTagPercent::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	switch (fw::Language::GetTextLanguage())
	{
		case fw::LanguageType_FR:
		case fw::LanguageType_DE:
		case fw::LanguageType_ES:
			return " %";
	}

	return "%";
}
