#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComGimmickTaskComplete : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComGimmickTaskComplete, GfPlayCom);

	static GfPlayComGimmickTaskComplete* Create(gmk::Type InType, uint32 InId, float InDelay);

	explicit GfPlayComGimmickTaskComplete(gmk::Type InType, uint32 InId, float InDelay);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	gmk::Type Type = {};
	uint32 Id = 0;
	float Delay = 0.0f;
};

MM_NAMESPACE_END()
