#include "GfMenuTagTownFlag.h"

#include "GfDataFlags.h"
#include "GfFlags.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Pair.h"

const char* GfMenuTagTownFlag::GetTag() const
{
	return "ML:TownFlag";
}

const char* GfMenuTagTownFlag::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	uint32 DigitMode = 0;
	uint16 Index = 0;

	for (const auto& Pair : InProperties)
	{
		if (mm::String::Equals(Pair.Key, "digit"))
		{
			if (mm::String::Equals(Pair.Value, "F4"))
			{
				DigitMode = 0;
			}
			else if (mm::String::Equals(Pair.Value, "F8"))
			{
				DigitMode = 1;
			}
			else if (mm::String::Equals(Pair.Value, "F16"))
			{
				DigitMode = 2;
			}
		}
		else if (mm::String::Equals(Pair.Key, "value"))
		{
			Index = mm::String::ToInt(Pair.Value);
		}
	}

	static mm::Str16 Buffer;

	Buffer = "****";

	if (Index <= 9)
	{
		switch (DigitMode)
		{
			case 0:
				Buffer = mm::Str16::Format("%d", GfDataFlags::Get(GfFlag4_Town_Start, Index));
				break;
			case 1:
				Buffer = mm::Str16::Format("%d", GfDataFlags::Get(GfFlag8_Town_Start, Index));
				break;
			case 2:
				Buffer = mm::Str16::Format("%d", GfDataFlags::Get(GfFlag16_Generic_Start, Index));
				break;
		}
	}

	return Buffer;
}
