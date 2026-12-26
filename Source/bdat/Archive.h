#pragma once

#include "bdat.h"

MM_NAMESPACE(bdat)

struct Archive
{
	uint32 SheetCount;
	uint32 Size;
	uint32 SheetOffsets[1];
};

MM_NAMESPACE_END()
