#include "GfGameEnv.h"

#include "GfGameState.h"
#include "GfManager.h"
#include "GfObjManager.h"

#include "fw/CameraManager.h"
#include "fw/RenderParam.h"

void GfGameEnv::Clear()
{
	This->bMapJump = false;
	This->bMapJumpFade = false;
	This->bMapJumpWithSaveData = false;
	This->MapId = 0;
	This->MapJumpId = 0;
	This->ColorFilterHandleCounter.Reset();
	This->CloudSeaHandleCounter.Reset();
	This->TempWeatherHandleCounter.Reset();
	This->RoomCounter = 0;
}

void GfGameEnv::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateRoom();

	ApplyColorFilter();
}

void GfGameEnv::Event_GameState(GfGameStateType InPrevState, GfGameStateType InState)
{
	if (InState == GfGameStateType_Control)
	{
		if (not GfManager::IsExecModeTitle())
		{
			fw::RenderParam::SetMotionBlur(true, 0);
		}
	}
	else if (InState == GfGameStateType_Destroy)
	{
		fw::RenderParam::SetMotionBlur(false, 0);
	}
}

void GfGameEnv::Event_PlayEvent(GfEventType InType, uint32 InEventId)
{
}

void GfGameEnv::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpStart:
		{
			This->bMapJump = true;
			This->bMapJumpWithSaveData = InParams.bWithSaveData;

			break;
		}
		case GfEventType_MapJumpFadeOut:
		{
			This->bMapJumpFade = true;

			break;
		}
		case GfEventType_MapJumpFadeIn:
		{
			This->bMapJump = false;
			This->bMapJumpFade = false;
			This->bMapJumpWithSaveData = false;

			break;
		}
	}
}

void GfGameEnv::SetMapId(uint32 InMapId, uint32 InMapJumpId)
{
	This->MapId = InMapId;
	This->MapJumpId = InMapJumpId;
}

uint32 GfGameEnv::CreateTempWeather(GfWeatherPreset InPreset, uint32 InPriority)
{
	GfTempWeatherInfo& TempWeatherInfo = This->TempWeatherQueue.InsertWhere([InPriority](const GfTempWeatherInfo& IterTempWeatherInfo)
	{
		return InPriority >= IterTempWeatherInfo.Priority;
	});

	TempWeatherInfo.Preset = InPreset;
	TempWeatherInfo.Priority = InPriority;
	TempWeatherInfo.Handle = This->TempWeatherHandleCounter.Next();

	return TempWeatherInfo.Handle;
}

void GfGameEnv::DestroyTempWeather(uint32 InHandle)
{
	This->TempWeatherQueue.RemoveWhere([InHandle](const GfTempWeatherInfo& IterTempWeatherInfo)
	{
		return IterTempWeatherInfo.Handle == InHandle;
	});
}

uint32 GfGameEnv::CreateCloudSea(GfCloudSeaType InType, uint32 InPriority)
{
	GfCloudSeaInfo& CloudSeaInfo = This->CloudSeaQueue.InsertWhere([InPriority](const GfCloudSeaInfo& IterCloudSeaInfo)
	{
		return InPriority >= IterCloudSeaInfo.Priority;
	});

	CloudSeaInfo.Type = InType;
	CloudSeaInfo.Priority = InPriority;
	CloudSeaInfo.Handle = This->CloudSeaHandleCounter.Next();

	ApplyCloudSea();

	return CloudSeaInfo.Handle;
}

void GfGameEnv::DestroyCloudSea(uint32 InHandle)
{
	if (This->CloudSeaQueue.RemoveWhere([InHandle](const GfCloudSeaInfo& IterCloudSeaInfo)
	{
		return IterCloudSeaInfo.Handle == InHandle;
	}))
	{
		ApplyCloudSea();
	}
}

void GfGameEnv::SetCloudSea(uint32 InHandle, GfCloudSeaType InType)
{
	for (GfCloudSeaInfo& CloudSeaInfo : This->CloudSeaQueue)
	{
		if (CloudSeaInfo.Handle == InHandle)
		{
			CloudSeaInfo.Type = InType;

			ApplyCloudSea();

			return;
		}
	}
}

void GfGameEnv::ApplyCloudSea()
{
	if (This->CloudSeaQueue.IsEmpty())
	{
		fw::RenderParam::SetCloudSea(0, 0);
	}
	else
	{
		const GfCloudSeaInfo& CloudSeaInfo = This->CloudSeaQueue.GetHead();

		fw::RenderParam::SetCloudSea(CloudSeaInfo.Type, 0);
	}
}

uint32 GfGameEnv::CreateColorFilter(uint32 InNearId, uint32 InFarId, float InDuration, uint32 InPriority)
{
	GfColorFilterInfo& ColorFilterInfo = This->ColorFilterQueue.InsertWhere([InPriority](const GfColorFilterInfo& IterColorFilterInfo)
	{
		return InPriority >= IterColorFilterInfo.Priority;
	});

	ColorFilterInfo.NearId = InNearId;
	ColorFilterInfo.FarId = InFarId;
	ColorFilterInfo.Duration = InDuration;
	ColorFilterInfo.Priority = InPriority;
	ColorFilterInfo.Handle = This->ColorFilterHandleCounter.Next();

	ApplyColorFilter();

	return ColorFilterInfo.Handle;
}

void GfGameEnv::DestroyColorFilter(uint32 InHandle)
{
	if (This->ColorFilterQueue.RemoveWhere([InHandle](const GfColorFilterInfo& IterColorFilterInfo)
	{
		return IterColorFilterInfo.Handle == InHandle;
	}))
	{
		ApplyColorFilter();
	}
}

void GfGameEnv::SetColorFilter(uint32 InHandle, uint32 InNearId, uint32 InFarId, float InDuration)
{
	for (GfColorFilterInfo& ColorFilterInfo : This->ColorFilterQueue)
	{
		if (ColorFilterInfo.Handle == InHandle)
		{
			ColorFilterInfo.NearId = InNearId;
			ColorFilterInfo.FarId = InFarId;
			ColorFilterInfo.Duration = InDuration;

			ApplyColorFilter();

			return;
		}
	}
}

void GfGameEnv::ApplyColorFilter()
{
	if (not This->ColorFilterQueue.IsEmpty())
	{
		const GfColorFilterInfo& ColorFilterInfo = This->ColorFilterQueue.GetHead();

		fw::RenderParam::SetColorFilter(ColorFilterInfo.NearId, ColorFilterInfo.FarId, ColorFilterInfo.Duration, 0);
	}
}

GfWeatherPreset GfGameEnv::GetTempWeatherPreset()
{
	if (This->TempWeatherQueue.IsEmpty())
	{
		return GfWeatherPreset_None;
	}

	return This->TempWeatherQueue.GetHead().Preset;
}

uint32 GfGameEnv::GetMapId()
{
	return This->MapId;
}

uint32 GfGameEnv::GetMapJumpId()
{
	return This->MapJumpId;
}

GfCloudSeaType GfGameEnv::GetCloudSea(uint32 InHandle)
{
	for (const GfCloudSeaInfo& CloudSeaInfo : This->CloudSeaQueue)
	{
		if (CloudSeaInfo.Handle == InHandle)
		{
			return CloudSeaInfo.Type;
		}
	}

	return GfCloudSeaType_Low;
}

GfCloudSeaType GfGameEnv::GetCurrentCloudSea()
{
	if (This->CloudSeaQueue.IsEmpty())
	{
		return GfCloudSeaType_Low;
	}

	return This->CloudSeaQueue.GetHead().Type;
}

bool GfGameEnv::IsMapJump()
{
	return This->bMapJump;
}

bool GfGameEnv::IsMapJumpFade()
{
	return This->bMapJumpFade;
}

bool GfGameEnv::IsMapJumpWithSaveData()
{
	return This->bMapJumpWithSaveData;
}

bool GfGameEnv::IsRoom()
{
	return This->RoomCounter > -3;
}

GfGameEnv::GfGameEnv()
{
}

GfGameEnv::~GfGameEnv()
{
}

void GfGameEnv::UpdateRoom()
{
	if (IsMapJumpFade())
	{
		return;
	}

	mm::Vec3 CameraPosition = fw::CameraManager::Get().GetLayer(0).GetPosition();

	if (fw::RenderParam::IsRoom(CameraPosition, 0))
	{
		if (RoomCounter <= 0)
		{
			RoomCounter = 1;
		}
		else if (RoomCounter < 99)
		{
			RoomCounter++;
		}
	}
	else
	{
		if (RoomCounter >= 0)
		{
			RoomCounter = -1;
		}
		else if (RoomCounter > -99)
		{
			--RoomCounter;
		}
	}
}
