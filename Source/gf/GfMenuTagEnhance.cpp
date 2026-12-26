#include "GfMenuTagEnhance.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_EnhanceEff.h"

#include "fw/Language.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Pair.h"

const char* GfMenuTagEnhance::GetTag() const
{
	return "ML:Enhance";
}

const char* GfMenuTagEnhance::Begin(const mm::InlineVector<mm::Pair<const char*, const char*>, 8>& InProperties, uint16 InUserParam)
{
	uint32 ParamMode = 0;

	for (const auto& Pair : InProperties)
	{
		if (mm::String::Equals(Pair.Key, "kind"))
		{
			if (mm::String::Equals(Pair.Value, "Param"))
			{
				ParamMode = 0;
			}
			else if (mm::String::Equals(Pair.Value, "Param1"))
			{
				ParamMode = 1;
			}
			else if (mm::String::Equals(Pair.Value, "Param2"))
			{
				ParamMode = 2;
			}
		}
	}

	static mm::Str256 Buffer;

	switch (ParamMode)
	{
		case 0:
		{
			uint32 EffectId = BTL_Enhance_EnhanceEffect(InUserParam);
			uint32 Value = BTL_EnhanceEff_Param(EffectId);

			Buffer = mm::Str256::Format("%d", Value);

			break;
		}
		case 1:
		{
			float Value = BTL_Enhance_Param1(InUserParam);
			int32 Integral = 0;
			float Fractional = 0.0f;

			mm::Math::Modf(Value, Integral, Fractional);

			if (Fractional == 0.0f)
			{
				Buffer = mm::Str256::Format("%d", Integral);
			}
			else
			{
				Buffer = mm::Str256::Format("%2.1f", Value);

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
			}

			break;
		}
		case 2:
		{
			float Value = BTL_Enhance_Param2(InUserParam);
			int32 Integral = 0;
			float Fractional = 0.0f;

			mm::Math::Modf(Value, Integral, Fractional);

			if (Fractional == 0.0f)
			{
				Buffer = mm::Str256::Format("%d", Integral);
			}
			else
			{
				Buffer = mm::Str256::Format("%2.1f", Value);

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
			}

			break;
		}
	}

	return Buffer;
}
