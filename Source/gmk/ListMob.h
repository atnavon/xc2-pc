#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjMob.h"

MM_NAMESPACE(gmk)

class ListMob : public ObjList<gmk::ObjMob, 'BOM', 2>
{
public:
	explicit ListMob(uint32 InFrameUpdateCount);
	virtual ~ListMob() override;
	virtual void OnResetUpdateIndex() override;

private:
	uint32 ResetUpdateIndexCount = 0;
};

MM_NAMESPACE_END()
