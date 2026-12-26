#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuReferenceQuest.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_QuestRewardOpen, 33, bool, bFade);
UI_EVENT1(GfMenuObjEvent_QuestRewardClose, 34, bool, bTerm);
UI_EVENT2(GfMenuObjEvent_QuestRewardSetup, 257, GfMenuReferenceQuest*, QuestRef, GfMenuReferenceNumber*, MissionRef);

struct GfMenuObjQuestRewardParams
{
	ui::ObjHandle LayoutObjHandle;
	GfMenuReferenceQuest* QuestRef = nullptr;
	GfMenuReferenceNumber* MissionRef = nullptr;
};

class GfMenuObjQuestReward : public GfMenuObj
{
public:
	static void Create(GfMenuCallContext* InCallContext, const GfMenuObjQuestRewardParams& InParams, bool bInOpenParent);
	static void Open(GfMenuCallContext* InCallContext, bool bInFade);
	static void Close(GfMenuCallContext* InCallContext, bool bInTerm);

	explicit GfMenuObjQuestReward(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjQuestReward() override;
	virtual void Initialize() override;

private:
	class RewardListener : public GfMenuListener
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		mm::Ref<GfMenuItemList> ItemList;
		mm::Ref<GfMenuReferenceQuest> QuestRef;
		mm::Ref<GfMenuReferenceNumber> MissionRef;
		bool bFade = false;
	};
};

MM_NAMESPACE_END()
