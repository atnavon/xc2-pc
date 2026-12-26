#include "GfMenuTagPouch.h"

#include "GfBdat_BTL_PouchBuffSet.h"

#include "fw/Language.h"

#include "mm/InlineString.h"
#include "mm/Pair.h"

const char* GfMenuTagPouch::GetTag() const
{
	return "ML:PouchParam";
}

const char* GfMenuTagPouch::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	uint32 SetId = InUserParam >> 2;
	uint32 ParamIndex = InUserParam & 0x3;
	float Value = BTL_PouchBuffSet_PBuffParam(SetId, ParamIndex);

	static mm::Str256 Buffer;

	Buffer = mm::Str256::Format("%3.1f", Value);

	switch (fw::Language::GetTextLanguage())
	{
		case fw::LanguageType_FR:
		case fw::LanguageType_DE:
		case fw::LanguageType_IT:
		case fw::LanguageType_ES:
		{
			Buffer.Replace('.', ',');

			break;
		}
	}

	return Buffer;
}
