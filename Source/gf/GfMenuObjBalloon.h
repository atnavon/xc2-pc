#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_BalloonOpenMoneyExp, 33, GfMenuBalloonEventSelectMoneyExpParams*, Params, bool, bMoney);
UI_EVENT1(GfMenuObjEvent_BalloonOpenItem, 33, uint32, AddItemId);
UI_EVENT3(GfMenuObjEvent_BalloonOpen, 256, GfMenuStrHandle, TextStrHandle, GfMenuStrHandle, TalkerNameStrHandle, uint32, DuplicateIndex);
UI_EVENT2(GfMenuObjEvent_BalloonClose, 259, bool, bFadeOut, uint32, DuplicateIndex);
UI_EVENT2(GfMenuObjEvent_BalloonNext, 260, GfMenuStrHandle, TextStrHandle, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_BalloonOpenBox, 261, GfMenuStrHandle, TextStrHandle);

enum GfMenuBalloonFeeling : uint32
{
	GfMenuBalloonFeeling_Normal,
	GfMenuBalloonFeeling_Anger,
	GfMenuBalloonFeeling_Think,
	GfMenuBalloonFeeling_COUNT,
};

struct GfMenuBalloonEventTalkParams
{
	ui::Str Text;
	ui::Str TalkerName;
	GfObjHandle TalkerObjHandle;
	GfMenuOffset TalkerOffset;
};

struct GfMenuBalloonEventTalkNextParams
{
	const bdat::Sheet* TextSheet = nullptr;
	uint32 TextId = 0;
};

struct GfMenuBalloonAutoTalkParams
{
	const bdat::Sheet* TextSheet = nullptr;
	uint32 TextId = 0;
	GfObjHandle TalkerObjHandle;
	GfMenuOffset TalkerOffset;
};

struct GfMenuBalloonEventSelectParams
{
	ui::Str Text;
	ui::Str TalkerName;
	mm::InlineVector<ui::Str, 2> ItemTexts;
	GfObjHandle TalkerObjHandle;
	GfMenuOffset TalkerOffset;
};

struct GfMenuBalloonEventSelectBoxParams
{
	ui::Str Text;
	mm::InlineVector<ui::Str, 3> ItemTexts;
};

struct GfMenuBalloonEventSelectMoneyExpParams
{
	const bdat::Sheet* TextSheet = nullptr;
	uint32 TextId = 0;
	uint32 CancelTextId = 0;
	mm::InlineVector<uint32, 3> Amounts;
	mm::InlineVector<uint16, 3> SelectTextIds;
	uint32 Crystal = 0;
	uint32 AddItemId = 0;
};

class GfMenuObjBalloon: public GfMenuObj
{
public:
	static void OpenEventTalk(GfMenuCallContext* InCallContext, const GfMenuBalloonEventTalkParams& InParams);
	static void NextEventTalk(GfMenuCallContext* InCallContext, const GfMenuBalloonEventTalkNextParams& InParams);
	static void OpenEventSelect(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectParams& InParams);
	static void OpenEventSelectBox(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectBoxParams& InParams);
	static void OpenEventSelectMoney(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectMoneyExpParams& InParams);
	static void OpenEventSelectExp(GfMenuCallContext* InCallContext, const GfMenuBalloonEventSelectMoneyExpParams& InParams);
	static void OpenGetItem(GfMenuCallContext* InCallContext, uint32 InAddItemId);
	static void OpenAutoTalk(GfMenuCallContext* InCallContext, const GfMenuBalloonAutoTalkParams& InParams);
	static void Close(GfMenuCallContext* InCallContext, bool bInFadeOut);
	static void SetupEventTalk(ui::ObjAcc InBalloonLayAcc, GfMenuStrHandle InTextStrHandle, GfMenuStrHandle InTalkerNameStrHandle);
	static void SetupEventSelect(ui::ObjAcc InBalloonLayAcc, GfMenuStrHandle InTitleStrHandle, GfMenuStrHandle InTalkerNameStrHandle);
	static GfMenuBalloonFeeling GetFeeling(const ui::Str& InText);

	explicit GfMenuObjBalloon(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBalloon() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool CanGetReward() const;
	bool SeqSave();
	bool SeqSaveWait();

private:
	mm::Ref<ui::SelectObjList> EventObjList;
	mm::Ref<ui::SelectObjList> BoxObjList;
	mm::Ref<ui::ControlCursorSelect> EventSelectCursor;
	mm::Ref<ui::SelectObjList> MoneyExpObjList;
	mm::Ref<GfMenuReferenceItem> GetItemRef[3];
	GfMenuSequence<GfMenuObjBalloon, 4> Sequence;
	GfReqHandle SaveReqHandle;
	uint32 RewardCrystal = 0;
	uint32 RewardAddItemId = 0;

	class EventTalkListener : public GfMenuObjListener<GfMenuObjBalloon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		ui::ObjHandle LastObjHandle;
		uint32 InputFrameCounter = 0;
	};

	class AutoTalkListener : public GfMenuObjListener<GfMenuObjBalloon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class EventSelectListener : public GfMenuObjListener<GfMenuObjBalloon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		ui::ObjHandle LastObjHandle;
	};

	class SelectBoxListener : public GfMenuObjListener<GfMenuObjBalloon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SelectMoneyExpListener : public GfMenuObjListener<GfMenuObjBalloon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 CancelIndex = 0;
		bool bMoney = false;
		mm::InlineVector<uint32, 3> MoneyExpAmounts;
	};

	class GetItemListener : public GfMenuObjListener<GfMenuObjBalloon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
