#include "GfMenuGameAdapter.h"

#include "GfDataMenu.h"
#include "GfDataMercenaries.h"
#include "GfDataUtil.h"
#include "GfFieldManager.h"
#include "GfFieldTime.h"
#include "GfFieldWeather.h"
#include "GfGameManager.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfMenuItemUtil.h"
#include "GfMenuReference.h"

#include "mm/Function.h"
#include "mm/Time.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

GfMenuGameAdapter* GfMenuGameAdapter::Create(ui::ObjHandle InObjHandle, GfMenuGameAdapterMode InMode, bool bInAutoUpdate)
{
	bool (GfMenuGameAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuGameAdapterMode_Time_PlayTime:
			Callback = &GfMenuGameAdapter::Update_Time_PlayTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_ElapsedHourMinuteSecond;
			break;
		case GfMenuGameAdapterMode_Num_Money:
			Callback = &GfMenuGameAdapter::Update_Num_Money;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuGameAdapterMode_Time_FieldTime:
			Callback = &GfMenuGameAdapter::Update_Time_FieldTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinute;
			break;
		case GfMenuGameAdapterMode_Img_WeatherIcon:
			Callback = &GfMenuGameAdapter::Update_Img_WeatherIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameAdapterMode_Img_CloudIcon:
			Callback = &GfMenuGameAdapter::Update_Img_CloudIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameAdapterMode_Text_MapName:
			Callback = &GfMenuGameAdapter::Update_Text_MapName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuGameAdapterMode_Text_LocationName:
			Callback = &GfMenuGameAdapter::Update_Text_LocationName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuGameAdapterMode_Img_TimeZoneIcon:
			Callback = &GfMenuGameAdapter::Update_Img_TimeZoneIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameAdapterMode_Num_Reference:
			Callback = &GfMenuGameAdapter::Update_Num_Reference;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99999;
			break;
		case GfMenuGameAdapterMode_Num_MercenariesLevel:
			Callback = &GfMenuGameAdapter::Update_Num_MercenariesLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_LEVEL_MAX;
			break;
		case GfMenuGameAdapterMode_Num_MercenariesPoint:
			Callback = &GfMenuGameAdapter::Update_Num_MercenariesPoint;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_POINT_MAX;
			break;
		case GfMenuGameAdapterMode_Num_MercenariesPointMax:
			Callback = &GfMenuGameAdapter::Update_Num_MercenariesPointMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_POINT_MAX;
			break;
		case GfMenuGameAdapterMode_Time_RealYear:
			Callback = &GfMenuGameAdapter::Update_Time_RealYear;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_DayMonthYear;
			break;
		case GfMenuGameAdapterMode_Time_RealTime:
			Callback = &GfMenuGameAdapter::Update_Time_RealTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinute;
			break;
		case GfMenuGameAdapterMode_Num_Chapter:
			Callback = &GfMenuGameAdapter::Update_Num_Chapter;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuGameAdapterMode_Disp_Access:
			Callback = &GfMenuGameAdapter::Update_Disp_Access;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuGameAdapterMode_Img_BoxCapIcon:
			Callback = &GfMenuGameAdapter::Update_Img_BoxCapIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuGameAdapterMode_Num_BoxCapCount:
			Callback = &GfMenuGameAdapter::Update_Num_BoxCapCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ITEM_STACK_MAX;
			break;
		case GfMenuGameAdapterMode_Num_BoxCapMax:
			Callback = &GfMenuGameAdapter::Update_Num_BoxCapMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ITEM_STACK_MAX;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuGameAdapter* Adapter = mm::New<GfMenuGameAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuGameAdapter::GfMenuGameAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuGameAdapter::~GfMenuGameAdapter()
{
}

void GfMenuGameAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (IsUpdate() and Callback)
	{
		bool bDisp = Callback();

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuGameAdapter::Update_Time_PlayTime()
{
	SetElapsedTime(GfFieldTime::GetElapsedTime());

	return true;
}

bool GfMenuGameAdapter::Update_Num_Money()
{
	SetNumber(GfDataUtil::GetMoney());

	return true;
}

bool GfMenuGameAdapter::Update_Time_FieldTime()
{
	mm::DateTime DateTime;

	DateTime.Hour = GfFieldTime::GetHour();
	DateTime.Minute = GfFieldTime::GetMinute();

	SetTime(DateTime);

	return true;
}

bool GfMenuGameAdapter::Update_Img_WeatherIcon()
{
	GfWeatherType WeatherType = GfFieldWeather::GetCurrentWeatherType();
	uint32 WeatherIconId = GfDataMenu::GetWeatherIconId(WeatherType);
	uint32 ImageIndex = GfDataMenu::GetIconImageIndex(WeatherIconId);

	SetNumber(ImageIndex);

	return true;
}

bool GfMenuGameAdapter::Update_Img_CloudIcon()
{
	SetNumber(GfFieldWeather::GetCurrentCloudSea() == GfCloudSeaType_Low);

	uint32 MapId = GfGameManager::GetMapId();

	return mm::OneOf(MapId, GfMapId_Gula, GfMapId_Superbia);
}

bool GfMenuGameAdapter::Update_Text_MapName()
{
	ui::Str Name = GfFieldManager::GetMapName();

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuGameAdapter::Update_Text_LocationName()
{
	ui::Str Name = GfFieldManager::GetLandmarkName();

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuGameAdapter::Update_Img_TimeZoneIcon()
{
	uint32 ImageIndex = GfFieldTime::GetTimeRange();

	SetNumber(ImageIndex);

	return true;
}

bool GfMenuGameAdapter::Update_Num_Reference()
{
	int32 Value = GfMenuReference::GetNumber(ReferenceIndex);

	SetNumber(Value);

	return Value >= GfMenuReference::GetNumberMin(ReferenceIndex) and Value <= GfMenuReference::GetNumberMax(ReferenceIndex);
}

bool GfMenuGameAdapter::Update_Num_MercenariesLevel()
{
	SetNumber(GfDataMercenaries::GetLevel());

	return true;
}

bool GfMenuGameAdapter::Update_Num_MercenariesPoint()
{
	if (GfDataMercenaries::GetLevel() == GF_MERC_LEVEL_MAX)
	{
		SetNumber(0);
	}
	else
	{
		SetNumberMax(GfDataMercenaries::GetPointMax());
		SetNumber(GfDataMercenaries::GetPoint());
	}

	return true;
}

bool GfMenuGameAdapter::Update_Num_MercenariesPointMax()
{
	SetNumberMax(GfDataMercenaries::GetPointMax());
	SetNumber(GfDataMercenaries::GetPointMax());

	return true;
}

bool GfMenuGameAdapter::Update_Time_RealYear()
{
	GfRealTime RealTime;

	GfFieldTime::GetRealTime(RealTime);

	mm::DateTime DateTime;

	DateTime.Year = RealTime.Year;
	DateTime.Month = RealTime.Month;
	DateTime.Day = RealTime.Day;

	SetTime(DateTime);

	return true;
}

bool GfMenuGameAdapter::Update_Time_RealTime()
{
	GfRealTime RealTime;

	GfFieldTime::GetRealTime(RealTime);

	mm::DateTime DateTime;

	DateTime.Hour = RealTime.Hour;
	DateTime.Minute = RealTime.Minute;

	SetTime(DateTime);

	return true;
}

bool GfMenuGameAdapter::Update_Num_Chapter()
{
	if (not GfManager::IsExecModeGame())
	{
		return false;
	}

	uint32 Scenario = GfDataUtil::GetScenario();

	SetNumber(mm::Math::Min(Scenario / 1000, 1));
	SetNumberMax(10);

	return true;
}

bool GfMenuGameAdapter::Update_Disp_Access()
{
	return GfGameManager::IsPlaySequenceClear();
}

bool GfMenuGameAdapter::Update_Img_BoxCapIcon()
{
	GfItemType ItemType = GfMenuReference::GetItemType();

	if (ItemType == GfItemType_None)
	{
		return false;
	}

	uint32 IconIndex;

	if (not GfMenuItemUtil::GetIconIndex(ItemType, 0, IconIndex, false))
	{
		return false;
	}

	SetNumber(IconIndex);

	return true;
}

bool GfMenuGameAdapter::Update_Num_BoxCapCount()
{
	GfItemType ItemType = GfMenuReference::GetItemType();

	if (ItemType == GfItemType_None)
	{
		return false;
	}

	if (GfItemUtil::IsStackable(ItemType))
	{
		SetNumber(0);
	}
	else
	{
		SetNumber(GfItemUtil::GetBoxItemCountByType(ItemType));
	}

	return true;
}

bool GfMenuGameAdapter::Update_Num_BoxCapMax()
{
	GfItemType ItemType = GfMenuReference::GetItemType();

	if (ItemType == GfItemType_None)
	{
		return false;
	}

	SetNumber(GfItemUtil::GetBoxItemMaxByType(ItemType));

	return true;
}
