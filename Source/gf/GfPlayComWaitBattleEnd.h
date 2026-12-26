#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComWaitBattleEnd : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComWaitBattleEnd, GfPlayCom);

	static GfPlayComWaitBattleEnd* Create(uint32 InEventId);
	static bool IsActive();

	explicit GfPlayComWaitBattleEnd(uint32 InEventId);
	virtual ~GfPlayComWaitBattleEnd() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;

	uint32 EventId = 0;
	float Elapsed = 0.0f;
};

MM_NAMESPACE_END()
