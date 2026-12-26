#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMenuZone : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuZone, GfPlayCom);

	static GfPlayComMenuZone* Create(uint32 InTextId);
	static bool IsActive();

	explicit GfPlayComMenuZone(uint32 InTextId);
	virtual ~GfPlayComMenuZone() override;
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;

	uint32 TextId = 0;
	float Remaining = 0.0f;
};

MM_NAMESPACE_END()
