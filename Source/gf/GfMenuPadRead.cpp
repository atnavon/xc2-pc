#include "GfMenuPadRead.h"

#include "GfGamePad.h"

const fw::PadData& GfMenuPadRead::IPadRead_GetControlPadData()
{
	return GfGamePad::GetPadPlayer();
}
