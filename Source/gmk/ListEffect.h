#pragma once

#include "gmk.h"

#include "ObjEffect.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListEffect : public ObjList<gmk::ObjEffect, 'TCFE', 8>
{
public:
	explicit ListEffect(uint32 InFrameUpdateCount);
	virtual ~ListEffect() override;
	virtual uint32 GetStringOffsetCount() const override;
	virtual uint32 GetStringOffset(uint32 InIndex) const override;
};

MM_NAMESPACE_END()
