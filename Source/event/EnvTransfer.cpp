#include "EnvTransfer.h"

#include "EnvManager.h"

#include "gf/GfFieldTime.h"
#include "gf/GfFieldWeather.h"
#include "gf/GfGameEvent.h"

void event::EnvTransfer::Clear()
{
	Hour = 0;
	Minute = 0;
	WeatherPreset = GfWeatherPreset_A;
}

void event::EnvTransfer::Save()
{
	Hour = GfFieldTime::GetHour();
	Minute = GfFieldTime::GetMinute();
	WeatherPreset = GfFieldWeather::GetCurrentWeatherPreset();
	CloudSeaType = GfFieldWeather::GetCurrentCloudSea();
}

void event::EnvTransfer::Load()
{
	GfFieldTime::SetTime(Hour, Minute);
	GfGameEvent::SetMapWeather(WeatherPreset);

	switch (CloudSeaType)
	{
		case GfCloudSeaType_Low:
		{
			event::EnvManager::Get().SetCloudSea(event::EnvCloudSeaType_Low);

			break;
		}
		case GfCloudSeaType_High:
		{
			event::EnvManager::Get().SetCloudSea(event::EnvCloudSeaType_High);

			break;
		}
	}
}
