#pragma once

#include "event.h"

#include "gf/GfCommon.h"

MM_NAMESPACE(event)

class EnvTransfer : public mm::NoCopy
{
public:
	virtual ~EnvTransfer() = default;
	void Clear();
	void Save();
	void Load();

private:
	uint32 Hour = 0;
	uint32 Minute = 0;
	GfWeatherPreset WeatherPreset = GfWeatherPreset_A;
	GfCloudSeaType CloudSeaType = GfCloudSeaType_Low;
};

MM_NAMESPACE_END()
