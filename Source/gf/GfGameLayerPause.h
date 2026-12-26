#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

MM_HANDLE_TYPE(GfGameLayerPauseHandle, uint64, UINT64_MAX, uint64 BaseLayer : 8, uint64 PauseIndex : 32, );

class GfGameLayerPause : public GfSingleton<GfGameLayerPause>
{
public:
	static void Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags);
	static GfGameLayerPauseHandle SetLayerPause(GfObjLayer InBaseLayer);
	static void ClearLayerPause(GfGameLayerPauseHandle& InOutHandle);
	static void ApplyLayerPause(GfObjLayer InLayer, bool bInPause);
	static void ClearAll();
	static bool IsLayerPause(GfObjLayer InLayer);

	GfGameLayerPause();
	virtual ~GfGameLayerPause() override;

private:
	GfGameLayerPauseHandle GamePauseHandle;
	GfGameLayerPauseHandle FieldPauseHandle;
	GfGameLayerPauseHandle StopPauseHandle;
	GfGameLayerPauseHandle EventPauseHandle;
	GfGameLayerPauseHandle UIPauseHandle;
	uint32 GamePauseBitmap = 0;
	uint32 FieldPauseBitmap = 0;
	uint32 StopPauseBitmap = 0;
	uint32 EventPauseBitmap = 0;
	uint32 UIPauseBitmap = 0;
};

MM_NAMESPACE_END()
