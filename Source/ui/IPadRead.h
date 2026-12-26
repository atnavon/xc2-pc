#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class IPadRead
{
public:
	virtual ~IPadRead() = default;

	virtual const fw::PadData& IPadRead_GetControlPadData() = 0;
};

MM_NAMESPACE_END()
