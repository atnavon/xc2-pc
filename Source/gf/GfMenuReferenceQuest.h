#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfMenuReferenceQuest : public mm::RefObj
{
public:
	static GfMenuReferenceQuest* Create(const mm::CallInfo& InCallInfo);

	GfMenuReferenceQuest();
	void SetQuestHandle(GfQuestHandle InQuestHandle);
	GfQuestHandle GetQuestHandle() const;

private:
	GfQuestHandle QuestHandle;
};

MM_NAMESPACE_END()
