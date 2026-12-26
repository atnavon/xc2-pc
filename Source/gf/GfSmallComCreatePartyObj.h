#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComCreatePartyObj : public GfSmallCom
{
public:
	static GfSmallComHandle Create(const GfMapJumpParams& InMapJumpParams);
	static GfSmallComHandle Create(float InPartyHealth);
	static GfSmallComHandle CreatePosition(const GfPartyPositionInfo& InPartyPositionInfo, float InPartyHealth);
	static GfSmallComHandle CreateSavePosition(float InPartyHealth);

	explicit GfSmallComCreatePartyObj(const GfMapJumpParams& InMapJumpParams);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfMapJumpParams MapJumpParams;
};

MM_NAMESPACE_END()
