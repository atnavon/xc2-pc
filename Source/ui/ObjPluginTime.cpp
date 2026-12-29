#include "ObjPluginTime.h"

#include "ObjAcc.h"
#include "Util.h"

#include "fw/Language.h"

ui::ObjPluginTime* ui::ObjPluginTime::Create(ui::ObjHandle InObjHandle, ui::ObjTimeFormat InFormat)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginTime> Plugin;

	Plugin <<= mm::New<ui::ObjPluginTime>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (ObjAcc.IsText())
	{
		if (const char* Text = ObjAcc.GetTextStr())
		{
			if (not CheckTimeTextFormat(Text, InFormat))
			{
				return nullptr;
			}

			Plugin->FormatStr = Text;
			Plugin->Format = InFormat;
		}
		else
		{
			return nullptr;
		}
	}
	else
	{
		return nullptr;
	}

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	return Plugin;
}

bool ui::ObjPluginTime::CheckTimeTextFormat(const char* InTextFormat, ui::ObjTimeFormat InFormat)
{
	switch (InFormat)
	{
		case ui::ObjTimeFormat_DayMonthYear:
		case ui::ObjTimeFormat_HourMinuteSecond:
		case ui::ObjTimeFormat_SecondMillisecond:
		case ui::ObjTimeFormat_ElapsedHourMinuteSecond:
			return ui::Util::CheckNumberTextFormat(InTextFormat, 3);
		case ui::ObjTimeFormat_DayMonth:
		case ui::ObjTimeFormat_MinuteSecond:
		case ui::ObjTimeFormat_HourMinute:
			return ui::Util::CheckNumberTextFormat(InTextFormat, 2);
	}

	return false;
}

ui::ObjPluginTime::ObjPluginTime()
{
}

ui::ObjPluginTime::~ObjPluginTime()
{
}

void ui::ObjPluginTime::Reload(ui::ObjAcc InObjAcc)
{
	FormatStr = InObjAcc.GetTextStr();

	if (FormatStr and not CheckTimeTextFormat(FormatStr, Format))
	{
		FormatStr = nullptr;
	}

	SetUpdate();
}

void ui::ObjPluginTime::Update(ui::ObjAcc InObjAcc)
{
	if (FormatStr)
	{
		mm::Str128 Text;

		switch (Format)
		{
			case ui::ObjTimeFormat_DayMonthYear:
			{
				fw::LanguageType LanguageType = fw::Language::GetTextLanguage();

				if (mm::OneOf(LanguageType, fw::LanguageType_JP, fw::LanguageType_CN, fw::LanguageType_KO, fw::LanguageType_TW))
				{
					Text = mm::Str128::Format(FormatStr, DateTime.Year, DateTime.Month, DateTime.Day);
				}
				else
				{
					Text = mm::Str128::Format(FormatStr, DateTime.Day, DateTime.Month, DateTime.Year);
				}

				break;
			}
			case ui::ObjTimeFormat_DayMonth:
			{
				fw::LanguageType LanguageType = fw::Language::GetTextLanguage();

				if (mm::OneOf(LanguageType, fw::LanguageType_JP, fw::LanguageType_CN, fw::LanguageType_KO, fw::LanguageType_TW))
				{
					Text = mm::Str128::Format(FormatStr, DateTime.Month, DateTime.Day);
				}
				else
				{
					Text = mm::Str128::Format(FormatStr, DateTime.Day, DateTime.Month);
				}

				break;
			}
			case ui::ObjTimeFormat_HourMinuteSecond:
			{
				Text = mm::Str128::Format(FormatStr, DateTime.Hour, DateTime.Minute, DateTime.Second);

				break;
			}
			case ui::ObjTimeFormat_MinuteSecond:
			{
				Text = mm::Str128::Format(FormatStr, DateTime.Minute, DateTime.Second);

				break;
			}
			case ui::ObjTimeFormat_SecondMillisecond:
			{
				Text = mm::Str128::Format(FormatStr, DateTime.Second, DateTime.Millisecond);

				break;
			}
			case ui::ObjTimeFormat_HourMinute:
			{
				Text = mm::Str128::Format(FormatStr, DateTime.Hour, DateTime.Minute);

				break;
			}
			case ui::ObjTimeFormat_ElapsedHourMinuteSecond:
			{
				Text = mm::Str128::Format(FormatStr, ElapsedHour, DateTime.Minute, DateTime.Second);

				break;
			}
		}

		if (not Text.IsEmpty())
		{
			InObjAcc.ApplyText(Text);
		}

		ui::ObjPluginDisp::Update(InObjAcc);
	}
}

void ui::ObjPluginTime::SetYear(uint16 InYear)
{
	InYear = mm::Math::Min(InYear, 8191);

	if (DateTime.Year != InYear)
	{
		DateTime.Year = InYear;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetMonth(uint8 InMonth)
{
	InMonth = mm::Math::Min(InMonth, 12);

	if (DateTime.Month != InMonth)
	{
		DateTime.Month = InMonth;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetDay(uint8 InDay)
{
	InDay = mm::Math::Min(InDay, 31);

	if (DateTime.Day != InDay)
	{
		DateTime.Day = InDay;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetHour(uint8 InHour)
{
	InHour = mm::Math::Min(InHour, 99);

	if (DateTime.Hour != InHour)
	{
		DateTime.Hour = InHour;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetMinute(uint8 InMinute)
{
	if (Format == ui::ObjTimeFormat_MinuteSecond)
	{
		InMinute = mm::Math::Min(InMinute, 99);
	}
	else
	{
		InMinute = mm::Math::Min(InMinute, 59);
	}

	if (DateTime.Minute != InMinute)
	{
		DateTime.Minute = InMinute;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetSecond(uint8 InSecond)
{
	InSecond = mm::Math::Min(InSecond, 59);

	if (DateTime.Second != InSecond)
	{
		DateTime.Second = InSecond;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetMillisecond(uint8 InMillisecond)
{
	InMillisecond = mm::Math::Min(InMillisecond, 99);

	if (DateTime.Millisecond != InMillisecond)
	{
		DateTime.Millisecond = InMillisecond;

		SetUpdate();
	}
}

void ui::ObjPluginTime::SetElapsedHour(uint16 InHour)
{
	InHour = mm::Math::Min(InHour, 999);

	if (ElapsedHour != InHour)
	{
		ElapsedHour = InHour;

		SetUpdate();
	}
}
