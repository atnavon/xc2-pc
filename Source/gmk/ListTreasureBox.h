#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjTreasureBox.h"

MM_NAMESPACE(gmk)

class ListTreasureBox : public ObjList<gmk::ObjTreasureBox, 'XOBT', 6>
{
public:
	explicit ListTreasureBox(uint32 InFrameUpdateCount);
	virtual ~ListTreasureBox() override;
};

MM_NAMESPACE_END()
