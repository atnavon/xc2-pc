#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataUtil : public mm::NoInstance
{
public:
	static void InitializeSaveDataDriverAndBlade();
	static uint32 GetScenario();
	static uint32 GetScenario(const GfGameData& InGameData);
	static void SetScenario(uint32 InScenario);
	static uint32 GetSkipTravelMapJumpId();
	static uint32 GetSkipTravelMapId();
	static void SetChapterSave(uint32 InEventId, uint32 InScenario);
	static bool IsStartChapterSave();
	static bool IsInvalidAoc(const GfGameData& InGameData);
	static void SetCameraYaw(float InYaw);
	static float GetCameraYaw();
	static void SetCameraPitch(float InPitch);
	static float GetCameraPitch();
	static void SetCameraDistance(float InDistance);
	static float GetCameraDistance();
	static void SetCameraHeight(float InHeight);
	static float GetCameraHeight();
	static void SetCameraSide(uint8 InSide);
	static uint8 GetCameraSide();
	static void SetCameraManualMode(bool bInEnable);
	static bool IsCameraManualMode();
	static uint32 GetMoney();
	static void SetMoney(uint32 InMoney);
	static uint32 GetCoin();
	static void SetCoin(uint32 InCoins);
	static uint32 GetPcColiPriority(uint32 InFormationIndex);
	static void SetRandomInn();
	static void SetWalkDistance(float InDistance);
	static float GetWalkDistance();
	static void SetSwimDistance(float InDistance);
	static float GetSwimDistance();
};

MM_NAMESPACE_END()
