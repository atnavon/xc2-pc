#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataMenu : public mm::NoInstance
{
public:
	static const bdat::Sheet* GetItemSheet(GfItemType InType, uint32 InItemId);
	static const bdat::Sheet* GetItemTextSheet(GfItemType InType);
	static bool IsValidId(const bdat::Sheet* InSheet, uint32 InId);
	static uint32 GetIconImageIndex(uint16 InIconId);
	static uint32 GetWeatherIconId(GfWeatherType InWeatherType);
	static const char* GetSortKeyName();
	static const bdat::Sheet* GetBladeDataSheet(uint32 InBladeId, uint32& OutListId);
	static GfMenuOffset GetMenuOffset(uint32 InOffsetId);
};

MM_NAMESPACE_END()
