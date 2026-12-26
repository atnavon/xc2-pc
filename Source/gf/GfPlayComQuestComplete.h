#pragma once

#include "gf.h"

#include "GfPlayCom.h"
#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfPlayComQuestComplete : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComQuestComplete, GfPlayCom);

	static GfPlayComQuestComplete* Create(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState);
	static bool IsActive();
	static bool IsDisp();

	explicit GfPlayComQuestComplete(GfQuestHandle InQuestHandle, GfQuestHandle InCompleteQuestHandle, GfQuestState InCompleteState);
	virtual ~GfPlayComQuestComplete() override;
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	static inline uint32 ActiveCount = 0;
	static inline uint32 DispCount = 0;

	GfQuestHandle QuestHandle;
	mm::Ref<GfMenuCallContext> CallContext;
};

MM_NAMESPACE_END()
