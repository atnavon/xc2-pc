#pragma once

#include "gf.h"

#include "GfSaveData.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfDataStore : public GfSingleton<GfDataStore>
{
public:
	static void Clear();
	static void InitSystemData();
	static void InitGameData();
	static void InitOptionsData();
	static void SetData(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData);
	static void SetOptionsData(const GfOptionsData& InOptionsData);
	static GfSystemData& GetSystemData();
	static GfGameData& GetGameData();
	static GfOptionsData& GetOptionsData();

	GfDataStore();
	virtual ~GfDataStore() override;

private:
	GfSystemData SystemData;
	GfGameData GameData;
	GfOptionsData OptionsData;
};

MM_NAMESPACE_END()
