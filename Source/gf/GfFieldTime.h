#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "GfTime.h"

MM_NAMESPACE(gf)

enum GfFieldTimeFlag : uint8
{
	GfFieldTimeFlag_TimeStop,
	GfFieldTimeFlag_FieldScriptTimeStop,
	GfFieldTimeFlag_COUNT,
};

MM_ENUM_BITMAP(GfFieldTimeFlag, GfFieldTimeFlags);

class GfFieldTime : public GfSingleton<GfFieldTime>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateTimeRange();
	static void SetupGame();
	static void SetGameTime(const GfGameTime& InGameTime);
	static void SetElapsedTime(const GfElapsedTime& InElapsedTime);
	static void SetDay(uint32 InDay);
	static void SetHour(uint32 InHour);
	static void SetMinute(uint32 InMinute);
	static void SetTime(uint32 InHour, uint32 InMinute);
	static void SetTimeStop(bool bInEnable);
	static void SetFieldScriptTimeStop(bool bInEnable);
	static void GetRealTime(GfRealTime& InOutRealTime);
	static GfGameTime GetGameTime();
	static GfElapsedTime GetElapsedTime();
	static uint32 GetDay();
	static uint32 GetHour();
	static uint32 GetMinute();
	static GfTimeRange GetTimeRange();
	static GfTimeRange GetTimeRange(uint32 InHour, uint32 InMinute);
	static GfTimeRange GetTimeRangeDayNight();
	static GfTimeRangeFlags GetTimeRangeFlags();
	static bool IsTimeStop();

	GfFieldTime();
	virtual ~GfFieldTime() override;

private:
	GfFieldTimeFlags Flags;
	GfGameTime GameTime;
	GfElapsedTime ElapsedTime;
	GfTimeRange TimeRange = GfTimeRange_Morning;
	float GameTimeAccum = 0.0f;
	float ElapsedTimeAccum = 0.0f;
};

MM_NAMESPACE_END()
