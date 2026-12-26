#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddIdea : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfIdea InIdea, int32 InAmount);
	static GfSmallComHandle Create(uint32 InDriverId, GfIdea InIdea, int32 InAmount);

	explicit GfSmallComAddIdea(uint32 InDriverId, GfIdea InIdea, int32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 DriverId = 0;
	GfIdea Idea = GfIdea_Bravery;
	int32 Amount = 0;
};

MM_NAMESPACE_END()
