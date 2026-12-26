#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "gmk/Acc.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldLocatorPrecious : public GfFieldLocator
{
public:
	static GfFieldLocatorPrecious* Create(GfQuestHandle InQuestHandle, uint32 InItemId);

	explicit GfFieldLocatorPrecious(GfQuestHandle InQuestHandle, uint32 InItemId);
	virtual ~GfFieldLocatorPrecious() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;
	void Setup();

private:
	uint32 ItemId = 0;
	uint32 GmkAccCount = 0;
	gmk::Acc GmkAccs[16];
	mm::InlineVector<mm::Vec3, 16> Positions;
};

MM_NAMESPACE_END()
