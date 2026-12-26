#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrCalcClipList
{
	uint32 GroupsOffset;
	uint32 GroupCount;
};

struct DrCalcClipListGroup
{
	uint32 ItemsOffset;
	uint32 ItemCount;
};

struct DrCalcClipListItem
{
	uint16 VolumeGroupIndex;
	uint16 PassState;
	uint16 Priority;
	MM_UNUSED_FIELD(uint16);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
