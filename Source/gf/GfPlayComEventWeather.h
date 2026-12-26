#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComEventWeather : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComEventWeather, GfPlayCom);

	static GfPlayComEventWeather* Create(GfWeatherType InWeatherType);

	explicit GfPlayComEventWeather(GfWeatherType InWeatherType);
	virtual void Start() override;

private:
	GfWeatherType WeatherType = GfWeatherType_None;
};

MM_NAMESPACE_END()
