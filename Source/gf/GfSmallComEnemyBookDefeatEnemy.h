#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComEnemyBookDefeatEnemy : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle);

	explicit GfSmallComEnemyBookDefeatEnemy(uint32 InArrangeId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 ArrangeId = 0;
};

MM_NAMESPACE_END()
