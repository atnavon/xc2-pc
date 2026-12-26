#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldLocatorEnemySpecies : public GfFieldLocator
{
public:
	static GfFieldLocatorEnemySpecies* Create(GfQuestHandle InQuestHandle, uint32 InGenusId);

	explicit GfFieldLocatorEnemySpecies(GfQuestHandle InQuestHandle, uint32 InGenusId);
	virtual ~GfFieldLocatorEnemySpecies() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 GenusId = 0;
	uint32 GmkSetId = 0;
	mm::InlineVector<mm::Vec3, 16> Positions;
};

MM_NAMESPACE_END()
