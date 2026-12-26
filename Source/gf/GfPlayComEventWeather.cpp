#include "GfPlayComEventWeather.h"

#include "GfEventManager.h"
#include "GfFieldWeather.h"

GfPlayComEventWeather* GfPlayComEventWeather::Create(GfWeatherType InWeatherType)
{
	return mm::New<GfPlayComEventWeather>(MM_TAG_ALLOC(GfMem_Program), InWeatherType);
}

GfPlayComEventWeather::GfPlayComEventWeather(GfWeatherType InWeatherType)
	: GfPlayCom(GfPlayComType_EventWeather, false)
{
	WeatherType = InWeatherType;
}

void GfPlayComEventWeather::Start()
{
	if (WeatherType != GfWeatherType_COUNT)
	{
		GfFieldWeather::SetWeatherTypeForEvent(WeatherType, nullptr);
	}
}
