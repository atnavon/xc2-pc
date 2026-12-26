#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"
#include "mm/InlinePool.h"

MM_NAMESPACE(gf)

enum GfPauseFlags : uint32
{
	GfPauseFlag_None = 0x0,
	GfPauseFlag_Play = 0x1,
	GfPauseFlag_Global = 0x2,
	GfPauseFlag_EventSe = 0x4,
	GfPauseFlag_GameSe = 0x8,
	GfPauseFlag_Time = 0x10,
	GfPauseFlag_Event = 0x20,
	GfPauseFlag_Menu = 0x40,
	GfPauseFlag_EventEffect = 0x80,
	GfPauseFlag_UI = 0x200,
};

class GfPauseManager : public GfSingleton<GfPauseManager>
{
public:
	static void Update();
	static bool IsPause(GfPauseFlags InFlags);
	static GfPauseHandle ReqPause(GfPauseFlags InPauseFlags);
	static void DestroyPause(GfPauseHandle InHandle);
	static GfPauseHandle CreateHandle(GfPauseFlags InPauseFlags);

	GfPauseManager();
	virtual ~GfPauseManager() override;
	GfPauseHandle CreateHandleByIndex(uint32 InIndex);
	GfPauseFlags CalcPauseFlags() const;

private:
	GfPauseFlags PauseFlags = GfPauseFlag_None;
	GfPauseFlags PrevPauseFlags = GfPauseFlag_None;
	mm::FixedCounter<uint32, 1, 0x3FFFFFF> HandleCounter;
	mm::InlineList<GfPauseHandle, 64> Handles;
	mm::InlineList<GfPauseHandle, 64> PendingAddHandles;
	mm::InlineList<GfPauseHandle, 64> PendingDestroyHandles;
	mm::InlinePool<GfPauseFlags, 64, 0> PausePool;
};

MM_NAMESPACE_END()
