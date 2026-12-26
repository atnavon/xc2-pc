#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddScore : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InScore);

	explicit GfSmallComAddScore(uint32 InScore);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 Score = 0;
};

MM_NAMESPACE_END()
