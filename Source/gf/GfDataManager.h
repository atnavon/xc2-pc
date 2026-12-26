#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"

MM_NAMESPACE(gf)

class GfDataManager : public GfSingleton<GfDataManager>, public IGfEvent
{
public:
	static void Clear();
	static void SetupGame(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData);
	static void SetupOptions(const GfOptionsData& InOptionsData);
	static GfSystemData& GetSystemData();
	static GfGameData& GetGameData();
	static GfOptionsData& GetOptionsData();

	GfDataManager();
	virtual ~GfDataManager() override;
};

MM_NAMESPACE_END()
