#pragma once

#include "gf.h"

#include "GfTime.h"

MM_NAMESPACE(gf)

struct GfSaveDataMenuDriverInfo
{
	uint16 DriverId = 0;
	uint16 BladeSlot = 0;
	uint16 Level = 0;
	uint16 BladeIds[GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE] = {};
};

struct GfSaveDataMenuInfo
{
	GfSaveDataMenuDriverInfo Drivers[GF_PARTY_MAX];
	GfRealTime SaveTime;
	GfElapsedTime ElapsedTime;
	uint32 Scenario = 0;
	uint16 Chapter = 0;
	uint16 MapJumpId = 0;
	bool bEndGameSave = false;
	bool bInvalidSave = true;
};

class GfSaveDataUtil : public mm::NoInstance
{
public:
	static GfOptionsData& GetValidOptionsData();
	static void InitOptionsData(GfOptionsData& InOptionsData);
	static void ApplyOptionsData();
	static void SetTitleSaveData(const GfSaveData& InSaveData);
	static void SetupSaveData(GfSaveData& InSaveData);
	static void SetupOptionsData(GfOptionsData& InOptionsData);
	static void GetSaveDataMenuInfo(GfSaveDataMenuInfo& OutMenuInfo);
};

MM_NAMESPACE_END()
