#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComMissionComplete : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InMissionId);

	explicit GfSmallComMissionComplete(uint32 InMissionId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 MissionId = 0;
};

MM_NAMESPACE_END()
