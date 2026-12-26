#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfMenuFlag1 : uint32
{
	GfMenuFlag1_EnvironmentInfoDisable = 30,
	GfMenuFlag1_MinimapDisable = 31,
	GfMenuFlag1_QuestLogLockOpen = 32,
	GfMenuFlag1_WorldMapIconFilterEnable_Start = 40,
	GfMenuFlag1_ItemFilterEnable_Start = 58,
	GfMenuFlag1_LevelDownNoticeDisp = 83,
};

enum GfMenuFlag2 : uint32
{
};

enum GfMenuFlag4 : uint32
{
	GfMenuFlag4_QuestListDisplayMode = 1,
	GfMenuFlag4_QuestListCategoryMode = 2,
	GfMenuFlag4_QuestListStateMode = 3,
};

class GfMenuFlags : public mm::NoInstance
{
public:
	static void Set(GfMenuFlag1 InFlag, bool bInValue);
	static void Set(GfMenuFlag1 InFlag, uint32 InIndex, bool bInValue);
	static void Set(GfMenuFlag2 InFlag, uint8 InValue);
	static void Set(GfMenuFlag2 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfMenuFlag4 InFlag, uint8 InValue);
	static void Set(GfMenuFlag4 InFlag, uint32 InIndex, uint8 InValue);
	static bool Get(GfMenuFlag1 InFlag);
	static bool Get(GfMenuFlag1 InFlag, uint32 InIndex);
	static uint8 Get(GfMenuFlag2 InFlag);
	static uint8 Get(GfMenuFlag2 InFlag, uint32 InIndex);
	static uint8 Get(GfMenuFlag4 InFlag);
	static uint8 Get(GfMenuFlag4 InFlag, uint32 InIndex);
};

MM_NAMESPACE_END()
