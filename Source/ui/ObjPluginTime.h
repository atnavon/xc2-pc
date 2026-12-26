#pragma once

#include "ui.h"

#include "ObjPluginDisp.h"

MM_NAMESPACE(ui)

enum ObjTimeFormat : uint32
{
	ObjTimeFormat_None,
	ObjTimeFormat_DayMonthYear,
	ObjTimeFormat_DayMonth,
	ObjTimeFormat_HourMinuteSecond,
	ObjTimeFormat_MinuteSecond,
	ObjTimeFormat_SecondMillisecond,
	ObjTimeFormat_HourMinute,
	ObjTimeFormat_ElapsedHourMinuteSecond,
};

class ObjPluginTime : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginTime, ui::ObjPluginDisp);

	static ui::ObjPluginTime* Create(ui::ObjHandle InObjHandle, ui::ObjTimeFormat InFormat);
	static bool CheckTimeTextFormat(const char* InTextFormat, ui::ObjTimeFormat Format);

	ObjPluginTime();
	virtual ~ObjPluginTime() override;
	virtual void Reload(ui::ObjAcc InObjAcc) override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	void SetYear(uint16 InYear);
	void SetMonth(uint8 InMonth);
	void SetDay(uint8 InDay);
	void SetHour(uint8 InHour);
	void SetMinute(uint8 InMinute);
	void SetSecond(uint8 InSecond);
	void SetMillisecond(uint8 InMillisecond);
	void SetElapsedHour(uint16 InHour);

private:
	const char* FormatStr = nullptr;
	ui::ObjTimeFormat Format = ui::ObjTimeFormat_None;
	mm::DateTime DateTime;
	uint16 ElapsedHour = 0;
};

MM_NAMESPACE_END()
