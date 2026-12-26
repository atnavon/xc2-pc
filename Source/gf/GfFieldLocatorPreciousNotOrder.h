#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "gmk/Acc.h"

MM_NAMESPACE(gf)

class GfFieldLocatorPreciousNotOrder : public GfFieldLocator
{
public:
	static GfFieldLocatorPreciousNotOrder* Create(gmk::ObjPrecious* InPreciousObj);

	explicit GfFieldLocatorPreciousNotOrder(gmk::ObjPrecious* InPreciousObj);
	virtual ~GfFieldLocatorPreciousNotOrder() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint8 PositionCount = 0;
	mm::Vec3 Position;
	gmk::Acc GmkAcc;
};

MM_NAMESPACE_END()
