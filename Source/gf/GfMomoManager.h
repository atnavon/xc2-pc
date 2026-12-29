#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

struct GfMomoModeInfo
{
	uint32 BladeId = 0;
	uint32 BladeSlot = NO_INDEX;
	bool bExtra = false;
	GfObjHandle ObjHandle;
};

class GfMomoManager : public GfSingleton<GfMomoManager>
{
public:
	static constexpr uint32 MODE_COUNT = 2;

	static void CreateExtraBlade(uint32 InPartyIndex, uint32 InBladeSlot, uint32 InBladeId, GfObjHandle InDriverObjHandle, bool bInModelCameraClip);
	static void DestroyExtraBlade(GfObjHandle InObjHandle);
	static bool IsEnable();
	static bool IsMomo(uint32 InBladeId);
	static bool IsMomo(GfObjHandle InObjHandle);
	static uint32 GetOtherBladeId(uint32 InBladeId);
	static void AddOtherBladeId(GfBladeIdList& InOutBladeIds);
	static uint32 GetHomeBladeId(uint32 InBladeId);
	static uint32 GetHomeBladeSlot(uint32 InBladeSlot);
	static GfObjHandle GetHomeObjHandle(GfObjHandle InObjHandle);
	static void SetCurrent(GfObjHandle InObjHandle);
	static void ResetCurrent(GfObjHandle InObjHandle);
	static uint32 GetCurrentBladeId(uint32 InBladeId);
	static uint32 GetCurrentBladeSlot(uint32 InBladeId, uint32 InBladeSlot);
	static GfObjHandle GetCurrentObjHandle(GfObjHandle InObjHandle);
	static void SetNext(GfObjHandle InObjHandle);
	static GfObjHandle GetNextObjHandle(GfObjHandle InObjHandle);
	static const GfMomoModeInfo* GetModeInfo(uint32 InBladeId);
	static const GfMomoModeInfo* GetModeInfo(GfObjHandle InObjHandle);
	static const GfMomoModeInfo* GetModeInfoBySlot(uint32 InBladeSlot);
	static const GfMomoModeInfo& GetModeInfoByIndex(uint32 InIndex);

	GfMomoManager();
	virtual ~GfMomoManager() override;
	uint32 FindIndex(uint32 InBladeId) const;
	uint32 FindIndex(GfObjHandle InObjHandle) const;
	void DestroyExtraObj();

private:
	uint32 HomeIndex = NO_INDEX;
	uint32 CurrentIndex = NO_INDEX;
	uint32 NextIndex = NO_INDEX;
	GfMomoModeInfo ModeInfos[MODE_COUNT];
};

MM_NAMESPACE_END()
