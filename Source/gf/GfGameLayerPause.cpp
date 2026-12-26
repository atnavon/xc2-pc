#include "GfGameLayerPause.h"

#include "GfEventManager.h"
#include "GfObjCommon.h"
#include "GfObjManager.h"
#include "GfPauseManager.h"

#include "fw/Framework.h"

void GfGameLayerPause::Event_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	if (InRemovedFlags & GfPauseFlag_Play)
	{
		ClearLayerPause(This->GamePauseHandle);
		ClearLayerPause(This->FieldPauseHandle);
		ClearLayerPause(This->StopPauseHandle);
		ClearLayerPause(This->EventPauseHandle);
	}
	else if (InAddedFlags & GfPauseFlag_Play)
	{
		This->GamePauseHandle = SetLayerPause(GfObjLayer_Game1);
		This->FieldPauseHandle = SetLayerPause(GfObjLayer_Field);
		This->StopPauseHandle = SetLayerPause(GfObjLayer_Stop1);
		This->EventPauseHandle = SetLayerPause(GfObjLayer_Event1);
	}

	if (InRemovedFlags & GfPauseFlag_UI)
	{
		ClearLayerPause(This->UIPauseHandle);
	}
	else if (InAddedFlags & GfPauseFlag_UI)
	{
		This->UIPauseHandle = SetLayerPause(GfObjLayer_UI1);
	}
}

GfGameLayerPauseHandle GfGameLayerPause::SetLayerPause(GfObjLayer InBaseLayer)
{
	uint32* Bitmap = nullptr;

	switch (InBaseLayer)
	{
		case GfObjLayer_Field:
			Bitmap = &This->FieldPauseBitmap;
			break;
		case GfObjLayer_Stop1:
			Bitmap = &This->StopPauseBitmap;
			break;
		case GfObjLayer_Game1:
			Bitmap = &This->GamePauseBitmap;
			break;
		case GfObjLayer_Event1:
			Bitmap = &This->EventPauseBitmap;
			break;
		case GfObjLayer_UI1:
			Bitmap = &This->UIPauseBitmap;
			break;
	}

	uint32 Index;

	if (not mm::Bit::FindNextFree(Bitmap, 32, Index))
	{
		return GfGameLayerPauseHandle();
	}

	mm::Bit::Set(Bitmap, Index);

	if (InBaseLayer != GfObjLayer_Field)
	{
		ApplyLayerPause(InBaseLayer + 1, true);
		ApplyLayerPause(InBaseLayer + 2, true);
	}

	ApplyLayerPause(InBaseLayer, true);

	GfGameLayerPauseHandle Handle;

	Handle.BaseLayer = InBaseLayer;
	Handle.PauseIndex = Index;

	return Handle;
}

void GfGameLayerPause::ClearLayerPause(GfGameLayerPauseHandle& InOutHandle)
{
	if (not InOutHandle)
	{
		return;
	}

	GfObjLayer BaseLayer = (GfObjLayer)InOutHandle.BaseLayer;

	uint32* Bitmap = nullptr;

	switch (BaseLayer)
	{
		case GfObjLayer_Field:
			Bitmap = &This->FieldPauseBitmap;
			break;
		case GfObjLayer_Stop1:
			Bitmap = &This->StopPauseBitmap;
			break;
		case GfObjLayer_Game1:
			Bitmap = &This->GamePauseBitmap;
			break;
		case GfObjLayer_Event1:
			Bitmap = &This->EventPauseBitmap;
			break;
		case GfObjLayer_UI1:
			Bitmap = &This->UIPauseBitmap;
			break;
	}

	mm::Bit::Clear(Bitmap, InOutHandle.PauseIndex);

	if (not *Bitmap)
	{
		ApplyLayerPause(BaseLayer, false);

		if (BaseLayer != GfObjLayer_Field)
		{
			ApplyLayerPause(BaseLayer + 1, false);
			ApplyLayerPause(BaseLayer + 2, false);
		}
	}

	InOutHandle = GfGameLayerPauseHandle();
}

void GfGameLayerPause::ApplyLayerPause(GfObjLayer InLayer, bool bInPause)
{
	if (fw::Framework::Get().IsLayerPause(InLayer) != bInPause)
	{
		fw::Framework::Get().SetLayerPause(InLayer, bInPause);

		GfObjManager::RequestModelSpeed(InLayer, bInPause ? 0.0f : 1.0f);
		GfEventManager::CallLayerPause(InLayer, bInPause);
	}
}

void GfGameLayerPause::ClearAll()
{
	ClearLayerPause(This->GamePauseHandle);
	ClearLayerPause(This->FieldPauseHandle);
	ClearLayerPause(This->StopPauseHandle);
	ClearLayerPause(This->EventPauseHandle);
	ClearLayerPause(This->UIPauseHandle);
}

bool GfGameLayerPause::IsLayerPause(GfObjLayer InLayer)
{
	return fw::Framework::Get().IsLayerPause(InLayer);
}

GfGameLayerPause::GfGameLayerPause()
{
}

GfGameLayerPause::~GfGameLayerPause()
{
}
