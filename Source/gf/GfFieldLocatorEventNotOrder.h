#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "gmk/Acc.h"

MM_NAMESPACE(gf)

class GfFieldLocatorEventNotOrder : public GfFieldLocator
{
public:
	static GfFieldLocatorEventNotOrder* Create(gmk::ObjEvent* InEventObj);

	explicit GfFieldLocatorEventNotOrder(gmk::ObjEvent* InEventObj);
	virtual ~GfFieldLocatorEventNotOrder() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint8 PositionCount = 0;
	mm::Vec3 Position;
	gmk::Acc GmkAcc;
};

MM_NAMESPACE_END()
#pragma once
