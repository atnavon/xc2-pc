#pragma once

#include "gf.h"

#include "GfPlayCom.h"
#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfPlayComQuestOrder : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComQuestOrder, GfPlayCom);

	static GfPlayComQuestOrder* Create(GfQuestHandle InQuestHandle);

	explicit GfPlayComQuestOrder(GfQuestHandle InQuestHandle);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfQuestHandle QuestHandle;
	mm::Ref<GfMenuCallContext> CallContext;
};

MM_NAMESPACE_END()
