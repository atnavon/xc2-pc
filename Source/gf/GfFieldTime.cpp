#include "GfFieldTime.h"

#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfEventManager.h"
#include "GfGameSpeed.h"
#include "GfInfo.h"
#include "GfPauseManager.h"
#include "GfSaveData.h"

struct TimeRangeInfo
{
	uint8 HourStart;
	uint8 MinuteStart;
	uint8 HourEnd;
	uint8 MinuteEnd;
};

static TimeRangeInfo TimeRangeInfos[] =
{
	{  7, 0, 11, 59 },
	{ 12, 0, 15, 59 },
	{ 16, 0, 18, 59 },
	{ 19, 0, 23, 59 },
	{  0, 0,  4, 59 },
	{  5, 0,  6, 59 },
	{  7, 0, 18, 59 },
	{ 19, 0,  6, 59 },
	{  0, 0, 23, 59 },
};

void GfFieldTime::Clear()
{
	This->Flags.Clear();
	This->GameTime = GfGameTime();
	This->ElapsedTime = GfElapsedTime();
	This->GameTimeAccum = 0.0f;
	This->ElapsedTimeAccum = 0.0f;

	This->GameTime.Hour = 7;

	UpdateTimeRange();

	GfDataManager::GetGameData().GameTime = This->GameTime;
}

void GfFieldTime::Update(const fw::UpdateInfo& InUpdateInfo)
{
	bool bPause = GfPauseManager::IsPause(GfPauseFlag_Time) or GfGameSpeed::GetPlaySpeed() < MM_SMALL_FLOAT;

	This->ElapsedTimeAccum += InUpdateInfo.ElapsedRealTime;

	if (This->ElapsedTimeAccum >= 1.0f)
	{
		This->ElapsedTimeAccum -= 1.0f;
		This->ElapsedTime.Second++;

		if (This->ElapsedTime.Second >= 60)
		{
			This->ElapsedTime.Second = 0;
			This->ElapsedTime.Minute++;
		}

		if (This->ElapsedTime.Minute >= 60)
		{
			This->ElapsedTime.Minute = 0;
			This->ElapsedTime.Hour++;
		}

		if (This->ElapsedTime.Hour > 9999)
		{
			This->ElapsedTime.Hour = 9999;
		}
	}

	if (not IsTimeStop())
	{
		if (not bPause)
		{
			This->GameTimeAccum += InUpdateInfo.ElapsedRealTime;

			if (This->GameTimeAccum >= 1.0f)
			{
				This->GameTime.Minute = GetMinute() + 1;
				This->GameTimeAccum -= 1.0f;

				if (This->GameTime.Minute >= 60)
				{
					uint32 Hours = This->GameTime.Hour + (This->GameTime.Minute / 60);

					This->GameTime.Minute %= 60;
					This->GameTime.Hour = Hours % 24;
					This->GameTime.Day += Hours / 24;
				}
			}
		}

		GfTimeRange PrevTimeRange = This->TimeRange;

		UpdateTimeRange();

		if (This->TimeRange != PrevTimeRange)
		{
			GfEventManager::CallTimeRangeChange(This->TimeRange);
		}
	}
}

void GfFieldTime::UpdateTimeRange()
{
	This->TimeRange = GetTimeRange(This->GameTime.Hour, This->GameTime.Minute);
}

void GfFieldTime::SetupGame()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	SetElapsedTime(GameData.ElapsedTime);
	SetGameTime(GameData.GameTime);
	SetTimeStop(GameData.TimeStop);
}

void GfFieldTime::SetGameTime(const GfGameTime& InGameTime)
{
	This->GameTime = InGameTime;

	UpdateTimeRange();
}

void GfFieldTime::SetElapsedTime(const GfElapsedTime& InElapsedTime)
{
	This->ElapsedTime = InElapsedTime;
}

void GfFieldTime::SetDay(uint32 InDay)
{
	This->GameTime.Day = InDay;
}

void GfFieldTime::SetHour(uint32 InHour)
{
	SetTime(InHour, This->GameTime.Minute);
}

void GfFieldTime::SetMinute(uint32 InMinute)
{
	SetTime(This->GameTime.Hour, InMinute);
}

void GfFieldTime::SetTime(uint32 InHour, uint32 InMinute)
{
	This->GameTime.Hour = InHour;
	This->GameTime.Minute = InMinute;

	UpdateTimeRange();
}

void GfFieldTime::SetTimeStop(bool bInEnable)
{
	if (bInEnable)
	{
		This->Flags.Set(GfFieldTimeFlag_TimeStop);
	}
	else
	{
		This->Flags.Clear(GfFieldTimeFlag_TimeStop);
	}
}

void GfFieldTime::SetFieldScriptTimeStop(bool bInEnable)
{
	if (bInEnable)
	{
		This->Flags.Set(GfFieldTimeFlag_FieldScriptTimeStop);
	}
	else
	{
		This->Flags.Clear(GfFieldTimeFlag_FieldScriptTimeStop);
	}
}

void GfFieldTime::GetRealTime(GfRealTime& InOutRealTime)
{
	mm::DateTime DateTime = mm::Time::GetNowDateTime();

	InOutRealTime.Millisecond = DateTime.Millisecond;
	InOutRealTime.Second = DateTime.Second;
	InOutRealTime.Minute = DateTime.Minute;
	InOutRealTime.Hour = DateTime.Hour;
	InOutRealTime.Day = DateTime.Day;
	InOutRealTime.DayOfYear = DateTime.DayOfYear;
	InOutRealTime.Month = DateTime.Month;
	InOutRealTime.Year = DateTime.Year;
}

GfGameTime GfFieldTime::GetGameTime()
{
	return This->GameTime;
}

GfElapsedTime GfFieldTime::GetElapsedTime()
{
	return This->ElapsedTime;
}

uint32 GfFieldTime::GetDay()
{
	return This->GameTime.Day;
}

uint32 GfFieldTime::GetHour()
{
	return This->GameTime.Hour;
}

uint32 GfFieldTime::GetMinute()
{
	return This->GameTime.Minute;
}

GfTimeRange GfFieldTime::GetTimeRange()
{
	return This->TimeRange;
}

GfTimeRange GfFieldTime::GetTimeRange(uint32 InHour, uint32 InMinute)
{
	for (uint32 i = GfTimeRange_Morning; i <= GfTimeRange_Dawn; ++i)
	{
		const TimeRangeInfo& Info = TimeRangeInfos[i];

		if (mm::Math::IsWithin(InHour, Info.HourStart, Info.HourEnd) and mm::Math::IsWithin(InMinute, Info.MinuteStart, Info.MinuteEnd))
		{
			return GfTimeRange(i);
		}
	}

	return GfTimeRange_Morning;
}

GfTimeRange GfFieldTime::GetTimeRangeDayNight()
{
	if (This->TimeRange <= GfTimeRange_Afternoon)
	{
		return GfTimeRange_Daytime;
	}
	else
	{
		return GfTimeRange_Nighttime;
	}
}

GfTimeRangeFlags GfFieldTime::GetTimeRangeFlags()
{
	GfTimeRangeFlags Bitmap = GfTimeRangeFlag_None;

	mm::Bit::Set(Bitmap, GetTimeRange());
	mm::Bit::Set(Bitmap, GetTimeRangeDayNight());

	Bitmap |= GfTimeRangeFlag_Any;

	if (GetTimeRangeDayNight() == GfTimeRange_Nighttime)
	{
		Bitmap |= GfTimeRangeFlag_Night;
	}

	return Bitmap;
}

bool GfFieldTime::IsTimeStop()
{
	return This->Flags.Test(GfFieldTimeFlag_TimeStop) or This->Flags.Test(GfFieldTimeFlag_FieldScriptTimeStop);
}

GfFieldTime::GfFieldTime()
{
	Clear();
}

GfFieldTime::~GfFieldTime()
{
}
