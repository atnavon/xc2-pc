#include "SeqCmdStartWeather.h"

#include "EnvManager.h"
#include "SeqManager.h"

event::CmdResult event::SeqCmdStartWeather::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		const char* Clock = InUpdateParams.Params.Args[1].GetString();
		bool bClockStop = InUpdateParams.Params.Args[2].GetBool();
		GfWeatherPreset WeatherPreset = (GfWeatherPreset)InUpdateParams.Params.Args[3].GetInt();
		event::EnvCloudSeaType CloudSeaType = (event::EnvCloudSeaType)InUpdateParams.Params.Args[4].GetInt();

		if (not mm::String::IsEmpty(Clock))
		{
			event::EnvManager::Get().SetClock(Clock);
		}

		if (bClockStop)
		{
			event::EnvManager::Get().SetClockStop(bClockStop);
		}

		if (WeatherPreset != GfWeatherPreset_None)
		{
			event::EnvManager::Get().SetWeatherPreset(WeatherPreset, 0.0f);
		}

		if (CloudSeaType != event::EnvCloudSeaType_Default)
		{
			event::EnvManager::Get().SetCloudSea(CloudSeaType);
		}

		SeqManager->SetPhaseName("start weather");
	}

	return event::CmdResult_Done;
}
