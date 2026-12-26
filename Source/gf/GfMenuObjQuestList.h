#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"
#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

enum GfMenuQuestListDisplayMode : uint8
{
	GfMenuQuestListDisplayMode_Thumb,
	GfMenuQuestListDisplayMode_List,
};

enum GfMenuQuestListCategoryMode : uint8
{
	GfMenuQuestListCategoryMode_All,
	GfMenuQuestListCategoryMode_Scenario,
	GfMenuQuestListCategoryMode_Side,
	GfMenuQuestListCategoryMode_Blade,
};

enum GfMenuQuestListStateMode : uint8
{
	GfMenuQuestListStateMode_Order,
	GfMenuQuestListStateMode_Complete,
	GfMenuQuestListStateMode_All,
};

UI_EVENT1(GfMenuObjEvent_QuestListOpenTab, 33, uint32, Index);
UI_EVENT1(GfMenuObjEvent_QuestListOpenDetails, 33, GfQuestHandle, QuestHandle);
UI_EVENT1(GfMenuObjEvent_QuestListSuspend, 257, uint32, Param);
UI_EVENT1(GfMenuObjEvent_QuestListResume, 258, uint32, Param);
UI_EVENT1(GfMenuObjEvent_QuestListReturn, 259, uint32, Param);
UI_EVENT1(GfMenuObjEvent_QuestListUpdate, 260, uint32, Param);

class GfMenuObjQuestList : public GfMenuObj
{
public:
	static void SetOpenQuest(GfQuestHandle InQuestHandle);

	explicit GfMenuObjQuestList(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjQuestList() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void InitializeSub(ui::ObjAcc InMainLayAcc);
	void SetupList(GfQuestHandle InSelectQuestHandle);
	bool ChangeThumbPage(ui::ObjAcc InThumbLayAcc, int32 InPageIndex);
	void ChangeView(GfMenuQuestListDisplayMode InDisplayMode);
	bool SeqActivateStart();
	bool SeqActivateSelect();
	bool SeqActivateEnd();

private:
	GfMenuQuestListDisplayMode DisplayMode = {};
	GfMenuQuestListCategoryMode CategoryMode = {};
	GfMenuQuestListStateMode StateMode = {};
	bool bFadeOut = true;
	GfQuestHandle OpenQuestHandle;
	GfQuestHandle ActivateQuestHandle;
	mm::Ref<GfMenuQuestList> ListQuestList;
	mm::Ref<GfMenuQuestList> ThumbQuestList;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<ui::SelectObjList> ListObjList;
	mm::Ref<ui::SelectObjList> ThumbObjList;
	mm::Ref<ui::SelectObjList> TabObjList;
	mm::Ref<ui::SelectObjList> TabSelectObjList;
	mm::Ref<ui::ControlCursorSelect> ListCursor;
	mm::Ref<ui::ControlCursorSelect> ThumbCursor;
	mm::Ref<ui::ControlCursorSelect> TabSelectCursor;
	mm::Ref<GfMenuReferenceNumber> ThumbPageIndexRef;
	mm::Ref<GfMenuReferenceNumber> ThumbPageCountRef;
	mm::Ref<GfMenuReferenceQuest> DetailsQuestRef;
	mm::Ref<GfMenuCallContext> ActivateCallContext;
	mm::Ref<GfMenuCallContext> RewardCallContext;
	GfMenuSequence<GfMenuObjQuestList, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ListListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ThumbListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TabListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TabSelectListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 TabIndex = 0;
		uint32 SelectCount = 0;
		uint32 InitialIndex = 0;
	};

	class TabOpenListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DetailListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bComplete = false;
	};

	class TaskListener : public GfMenuObjListener<GfMenuObjQuestList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
