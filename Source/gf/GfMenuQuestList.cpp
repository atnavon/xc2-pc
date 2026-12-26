#include "GfMenuQuestList.h"

#include "GfQuestListAcc.h"
#include "GfQuestUtil.h"

GfMenuQuestList* GfMenuQuestList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuQuestList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuQuestList::GfMenuQuestList()
	: ui::ListInfo<GfQuestHandle>(GfMem_Program)
{
}

GfMenuQuestList::~GfMenuQuestList()
{
}

void GfMenuQuestList::Setup(const GfMenuQuestListParams& InParams)
{
	Initialize(GfMem_Program, InParams);

	if (not IsValid())
	{
		return;
	}

	GfQuestHandle QuestHandle;
	GfQuestListIter QuestIter;

	GfQuestListAcc::IterQuestStart(QuestIter, GfQuestCategory_None);

	while (GfQuestListAcc::IterQuestNext(QuestIter, QuestHandle))
	{
		if (GfQuestUtil::IsParent(QuestHandle) and GfQuestUtil::IsDispUI(QuestHandle))
		{
			GfQuestCategory Category = GfQuestListAcc::GetCategory(QuestHandle);
			bool bCategoryMatch = false;

			switch (Category)
			{
				case GfQuestCategory_Scenario:
					bCategoryMatch = InParams.bScenario;
					break;
				case GfQuestCategory_Blade:
					bCategoryMatch = InParams.bBlade;
					break;
				case GfQuestCategory_Side:
					bCategoryMatch = InParams.bSide;
					break;
			}

			if (not bCategoryMatch)
			{
				continue;
			}

			bool bStateMatch = false;

			if (GfQuestUtil::IsOrder(QuestHandle))
			{
				bStateMatch = InParams.bOrder;
			}
			else if (GfQuestUtil::IsComplete(QuestHandle))
			{
				bStateMatch = InParams.bComplete;
			}

			if (not bStateMatch)
			{
				continue;
			}

			AddContents(QuestHandle);
		}
	}
}
