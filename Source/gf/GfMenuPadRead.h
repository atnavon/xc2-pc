#pragma once

#include "gf.h"

#include "ui/IPadRead.h"

MM_NAMESPACE(gf)

class GfMenuPadRead : public ui::IPadRead
{
public:
	virtual const fw::PadData& IPadRead_GetControlPadData() override;
};

MM_NAMESPACE_END()
