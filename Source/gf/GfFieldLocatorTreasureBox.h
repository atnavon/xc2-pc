#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "gmk/Acc.h"

MM_NAMESPACE(gf)

class GfFieldLocatorTreasureBox : public GfFieldLocator
{
public:
	static GfFieldLocatorTreasureBox* Create(GfQuestHandle InQuestHandle, uint32 InTreasureBoxId);

	explicit GfFieldLocatorTreasureBox(GfQuestHandle InQuestHandle, uint32 InTreasureBoxId);
	virtual ~GfFieldLocatorTreasureBox() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 GmkSetId = 0;
	uint32 TreasureBoxId = 0;
	uint8 PositionCount = 0;
	mm::Vec3 Position;
};

MM_NAMESPACE_END()
