#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"
#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_QuestLogOpenQuest, 33, GfQuestHandle, QuestHandle);
UI_EVENT(GfMenuObjEvent_QuestLogChangeActiveQuest, 257);
UI_EVENT(GfMenuObjEvent_QuestLogEnd, 259);
UI_EVENT(GfMenuObjEvent_QuestLogUpdateTask, 260);

class GfMenuObjQuestLog : public GfMenuObj
{
public:
	static void Order(GfMenuCallContext* InCallContext, GfQuestHandle InQuestHandle);
	static void Complete(GfMenuCallContext* InCallContext, GfQuestHandle InQuestHandle);
	static void UpdateTask();
	static void OpenLog();
	static void CloseLog();
	static void ChangeActiveQuest();
	static void LockOpen();
	static void UnlockOpen();

	explicit GfMenuObjQuestLog(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjQuestLog() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupLog();
	void SetupLogItem();
	void SetupLogClear();
	bool SeqLogIn(uint32& InOutState);
	bool SeqLogStart();
	bool SeqLogOpen(uint32& InOutState);
	bool SeqLogNext();
	bool SeqLogNextWaitInfo();
	bool SeqLogNextEnd();
	bool SeqLogClose();
	bool SeqLogCloseEnd();
	bool SeqLogOut(uint32& InOutState);
	bool SeqTitleStart();
	bool SeqTitleFadeInText();
	bool SeqTitleFadeInScenario();
	bool SeqTitleFadeInNormal();
	bool SeqTitleFadeOutScenario();
	bool SeqTitleFadeOutNormal();
	bool SeqTitleEndWait();
	bool SeqOrderActivation(uint32& InOutState);
	bool SeqOrderStart();
	bool SeqOrderWaitControl();
	bool SeqOrderWait();
	bool SeqCompleteStart();
	bool SeqCompleteWaitControl();
	bool SeqCompleteWait();

private:
	mm::Ref<GfMenuReferenceQuest> TitleQuestRef;
	mm::Ref<GfMenuReferenceQuest> LogQuestRef;
	mm::Ref<GfMenuReferenceQuest> OrderCompleteQuestRef;
	mm::Ref<GfMenuReferenceNumber> LogTaskIndexRef;
	mm::Ref<GfMenuReferenceNumber> LogTaskCountRef;
	mm::Ref<GfMenuReferenceItem> LogItemRef;
	bool bLogIn = false;
	bool bLogOpen = false;
	bool bLogDetailEnable = false;
	bool bTitleOrder = false;
	uint32 TaskCount = 0;
	ui::ControlHandle LogControlHandle;
	GfMenuSequence<GfMenuObjQuestLog, 12> TitleSequence;
	GfMenuSequence<GfMenuObjQuestLog, 8> LogSequence;
	GfMenuSequence<GfMenuObjQuestLog, 8> OrderCompleteSequence;
	mm::Ref<GfMenuCallContext> CompleteRewardCallContext;

	class TitleListener : public GfMenuObjListener<GfMenuObjQuestLog>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class LogListener : public GfMenuObjListener<GfMenuObjQuestLog>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class OrderListener : public GfMenuObjListener<GfMenuObjQuestLog>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CompleteListener : public GfMenuObjListener<GfMenuObjQuestLog>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
