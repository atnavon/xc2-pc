#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComEnemyBookBossTime : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, uint32 InTime);

	explicit GfSmallComEnemyBookBossTime(uint32 InArrangeId, uint32 InTime);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 ArrangeId = 0;
	uint32 Time = 0;
};

MM_NAMESPACE_END()
