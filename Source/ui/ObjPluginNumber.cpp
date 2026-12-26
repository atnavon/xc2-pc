#include "ObjPluginNumber.h"

#include "ObjAcc.h"
#include "Util.h"

#include "fw/Language.h"

ui::ObjPluginNumber* ui::ObjPluginNumber::Create(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginNumber> Plugin;

	Plugin <<= mm::New<ui::ObjPluginNumber>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (ObjAcc.IsText())
	{
		Plugin->SetTextFormat(ObjAcc.GetTextStr());
	}
	else if (ObjAcc.IsImage())
	{
		Plugin->Max = ObjAcc.GetImageCount() - 1;
		Plugin->Mode = ui::ObjNumberMode_Image;
	}
	else if (ObjAcc.IsLayout())
	{
		Plugin->SetEnabled(false);
	}
	else
	{
		return nullptr;
	}

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	Plugin->Initialize(InObjHandle);

	return Plugin;
}

ui::ObjPluginNumber::ObjPluginNumber()
{
}

ui::ObjPluginNumber::~ObjPluginNumber()
{
}

void ui::ObjPluginNumber::Reload(ui::ObjAcc InObjAcc)
{
	if (mm::OneOf(Mode, ui::ObjNumberMode_Text, ui::ObjNumberMode_TextMoney))
	{
		SetTextFormat(InObjAcc.GetTextStr());
		SetUpdate();
	}
}

void ui::ObjPluginNumber::Update(ui::ObjAcc InObjAcc)
{
	if (NumberControlUpdater.IsActive())
	{
		Number = NumberControl.GetValue(0);

		if (not NumberControl.IsBusy())
		{
			NumberControlUpdater.Stop();
		}
	}

	int32 Value = Number;

	if (bReverse)
	{
		Value = Max - Value;
	}

	if (InObjAcc.IsGauge())
	{
		Mode = ui::ObjNumberMode_Gauge;
	}

	switch (Mode)
	{
		case ui::ObjNumberMode_Text:
		{
			InObjAcc.ApplyText(mm::Str128::Format(FormatStr, Value));

			break;
		}
		case ui::ObjNumberMode_TextMoney:
		{
			uint32 Money = Value;
			uint32 DigitCount = 1;
			uint32 Divider = 1;

			for (uint32 i = 10; i <= Money; i *= 10)
			{
				Divider = i;
				DigitCount++;
			}

			char Separator = ui::Util::GetMoneySeparator(fw::Language::GetTextLanguage());

			switch (fw::Language::GetTextLanguage())
			{
				case fw::LanguageType_DE:
				case fw::LanguageType_IT:
				case fw::LanguageType_ES:
				case fw::LanguageType_CN:
				case fw::LanguageType_TW:
				{
					if (DigitCount <= 4)
					{
						Separator = '\0';
					}

					break;
				}
			}

			mm::Str32 SeparateBuffer;

			for (uint32 i = 0; i < DigitCount; ++i)
			{
				if (Separator and (i != 0) and not ((DigitCount - i) % 3))
				{
					SeparateBuffer.Append(Separator);
				}

				SeparateBuffer.Append('0' + (Money / Divider));
				Money %= Divider;
				Divider /= 10;
			}

			InObjAcc.ApplyText(mm::Str128::Format(FormatStr, SeparateBuffer));

			break;
		}
		case ui::ObjNumberMode_Image:
		{
			if (InObjAcc.HasAnimation())
			{
				if (InObjAcc.IsPlayingAnimation() and InObjAcc.IsAnimationTimeControlMode())
				{
					InObjAcc.SetAnimationTime(mm::Math::FDiv(Value, Max - Min) * InObjAcc.GetAnimationDuration());
				}
				else
				{
					InObjAcc.StartAnimationIndex(Value);
				}
			}
			else
			{
				InObjAcc.SetImageIndex(Value);
			}

			break;
		}
		case ui::ObjNumberMode_Gauge:
		{
			InObjAcc.SetGaugeValue(mm::Math::FDiv(Value, Max - Min));

			break;
		}
	}

	ui::ObjPluginDisp::Update(InObjAcc);
}

bool ui::ObjPluginNumber::IsUpdate(ui::ObjAcc InObjAcc) const
{
	if (Flags.Test(ui::ObjPluginFlag_Update))
	{
		return true;
	}

	if (NumberControlUpdater.IsActive())
	{
		return true;
	}

	return ui::ObjPluginDisp::IsUpdate(InObjAcc);
}

void ui::ObjPluginNumber::SetTextFormat(const char* InFormat)
{
	FormatStr = InFormat;

	if (not FormatStr or not ui::Util::CheckNumberTextFormat(FormatStr, 1))
	{
		FormatStr = "e%d";
	}

	if (mm::String::Contains(FormatStr, "%s"))
	{
		Mode = ui::ObjNumberMode_TextMoney;
	}
	else
	{
		Mode = ui::ObjNumberMode_Text;
	}
}

void ui::ObjPluginNumber::SetNumber(int32 InValue)
{
	int32 NewValue = mm::Math::Clamp(InValue, Min, Max);
	int32 CurrentValue;

	if (NumberControl.IsBusy())
	{
		CurrentValue = mm::Math::Trunc(NumberControl.GetMax(0));
	}
	else
	{
		CurrentValue = Number;
	}

	if (CurrentValue == NewValue)
	{
		return;
	}

	SetUpdate();

	if (not IsNoInterpolate() and bInterpolate and InterpolateDuration > 0.0f)
	{
		float StartValue;

		if (NumberControl.IsBusy())
		{
			StartValue = mm::Math::Trunc(NumberControl.GetValue(0));
		}
		else
		{
			StartValue = Number;
		}

		NumberControl.SetRange(0, StartValue, NewValue);
		NumberControl.Start(InterpolateDuration);
		NumberControlUpdater.Start(&NumberControl);
	}
	else
	{
		Number = NewValue;
	}
}

void ui::ObjPluginNumber::SetMin(int32 InMin)
{
	if (Max <= InMin)
	{
		Max = InMin + 1;
	}

	if (Min == InMin)
	{
		return;
	}

	Min = InMin;

	SetUpdate();
}

void ui::ObjPluginNumber::SetMax(int32 InMax)
{
	if (Min >= InMax)
	{
		InMax = Min + 1;
	}

	if (Max == InMax)
	{
		return;
	}

	Max = InMax;

	SetUpdate();
}

void ui::ObjPluginNumber::SetInterpolateMode(float InDuration)
{
	bInterpolate = true;
	InterpolateDuration = InDuration;
}

void ui::ObjPluginNumber::SetNumberReverseMode(bool bInEnable)
{
	bReverse = bInEnable;
}

int32 ui::ObjPluginNumber::GetNumber() const
{
	return Number;
}

int32 ui::ObjPluginNumber::GetMin() const
{
	return Min;
}

int32 ui::ObjPluginNumber::GetMax() const
{
	return Max;
}
