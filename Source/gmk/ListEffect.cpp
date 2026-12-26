#include "ListEffect.h"

gmk::ListEffect::ListEffect(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)
{
}

gmk::ListEffect::~ListEffect()
{
}

uint32 gmk::ListEffect::GetStringOffsetCount() const
{
	return 1;
}

uint32 gmk::ListEffect::GetStringOffset(uint32 InIndex) const
{
	switch (InIndex)
	{
		case 0:
			return offsetof(gmk::bin::ObjEffect, EffectName);
	}

	return NO_INDEX;
}
