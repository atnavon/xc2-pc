#include "GfMenuTagNumber.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Pair.h"

const char* GfMenuTagNumber::GetTag() const
{
	return "ML:number";
}

const char* GfMenuTagNumber::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	uint32 DigitCount = 1;
	uint32 PaddingMode = 0;

	for (const auto& Pair : InProperties)
	{
		if (mm::String::Equals(Pair.Key, "digit"))
		{
			DigitCount = mm::Math::Max(mm::String::ToInt(Pair.Value), 1);
		}
		else if (mm::String::Equals(Pair.Key, "padding"))
		{
			if (mm::String::Equals(Pair.Value, "none"))
			{
				PaddingMode = 0;
			}
			else if (mm::String::Equals(Pair.Value, "space"))
			{
				PaddingMode = 1;
			}
			else if (mm::String::Equals(Pair.Value, "zero"))
			{
				PaddingMode = 2;
			}
		}
	}

	static mm::Str16 Buffer;

	switch (PaddingMode)
	{
		case 1:
			Buffer = mm::Str16::Format("%%%dd", DigitCount);
			break;
		case 2:
			Buffer = mm::Str16::Format("%%0%dd", DigitCount);
			break;
		default:
			Buffer = "%d";
			break;
	}

	return Buffer;
}
