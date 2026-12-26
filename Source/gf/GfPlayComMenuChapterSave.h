#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMenuChapterSave : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMenuChapterSave, GfPlayCom);

	static GfPlayComMenuChapterSave* Create(uint32 InEventId);
	static bool IsDisp();

	explicit GfPlayComMenuChapterSave(uint32 InEventId);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline bool bDisp = false;

	uint32 EventId = 0;
	bool bOpen = false;
};

MM_NAMESPACE_END()
