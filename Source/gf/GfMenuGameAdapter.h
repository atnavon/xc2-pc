#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

enum GfMenuGameAdapterMode : uint32
{
	GfMenuGameAdapterMode_Time_PlayTime,
	GfMenuGameAdapterMode_Num_Money,
	GfMenuGameAdapterMode_Time_FieldTime,
	GfMenuGameAdapterMode_Img_WeatherIcon,
	GfMenuGameAdapterMode_Img_CloudIcon,
	GfMenuGameAdapterMode_Text_MapName,
	GfMenuGameAdapterMode_Text_LocationName,
	GfMenuGameAdapterMode_Img_TimeZoneIcon,
	GfMenuGameAdapterMode_Num_Reference,
	GfMenuGameAdapterMode_Num_MercenariesLevel,
	GfMenuGameAdapterMode_Num_MercenariesPoint,
	GfMenuGameAdapterMode_Num_MercenariesPointMax,
	GfMenuGameAdapterMode_Time_RealYear,
	GfMenuGameAdapterMode_Time_RealTime,
	GfMenuGameAdapterMode_Num_Chapter,
	GfMenuGameAdapterMode_Disp_Access,
	GfMenuGameAdapterMode_Img_BoxCapIcon,
	GfMenuGameAdapterMode_Num_BoxCapCount,
	GfMenuGameAdapterMode_Num_BoxCapMax,
};

class GfMenuGameAdapter : public GfMenuAdapter
{
public:
	static GfMenuGameAdapter* Create(ui::ObjHandle InObjHandle, GfMenuGameAdapterMode InMode, bool bInAutoUpdate);

	explicit GfMenuGameAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuGameAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Time_PlayTime();
	bool Update_Num_Money();
	bool Update_Time_FieldTime();
	bool Update_Img_WeatherIcon();
	bool Update_Img_CloudIcon();
	bool Update_Text_MapName();
	bool Update_Text_LocationName();
	bool Update_Img_TimeZoneIcon();
	bool Update_Num_Reference();
	bool Update_Num_MercenariesLevel();
	bool Update_Num_MercenariesPoint();
	bool Update_Num_MercenariesPointMax();
	bool Update_Time_RealYear();
	bool Update_Time_RealTime();
	bool Update_Num_Chapter();
	bool Update_Disp_Access();
	bool Update_Img_BoxCapIcon();
	bool Update_Num_BoxCapCount();
	bool Update_Num_BoxCapMax();

private:
	uint32 ReferenceIndex = 0;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
