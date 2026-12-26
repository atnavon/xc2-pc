#include "GfMenuReferenceQuest.h"

GfMenuReferenceQuest* GfMenuReferenceQuest::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuReferenceQuest>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuReferenceQuest::GfMenuReferenceQuest()
	: mm::RefObj(GfMem_Program)
{
}

void GfMenuReferenceQuest::SetQuestHandle(GfQuestHandle InQuestHandle)
{
	QuestHandle = InQuestHandle;
}

GfQuestHandle GfMenuReferenceQuest::GetQuestHandle() const
{
	return QuestHandle;
}
