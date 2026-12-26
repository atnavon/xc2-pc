#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComQuestGimmick : public GfSmallCom
{
public:
	static GfSmallComHandle Create(gmk::Type InType, uint32 InId, float InDelay = 0.0f);

	explicit GfSmallComQuestGimmick(gmk::Type InType, uint32 InId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	gmk::Type Type;
	uint32 Id = 0;
};

MM_NAMESPACE_END()
