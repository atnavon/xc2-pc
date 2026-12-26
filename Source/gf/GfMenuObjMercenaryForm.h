#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_MercenaryFormOpen, 33, int32, Param);
UI_EVENT(GfMenuObjEvent_MercenaryFormLeaderStart, 256);
UI_EVENT(GfMenuObjEvent_MercenaryFormLeaderEnd, 257);
UI_EVENT(GfMenuObjEvent_MercenaryFormHide, 258);
UI_EVENT(GfMenuObjEvent_MercenaryFormShow, 259);
UI_EVENT1(GfMenuObjEvent_MercenaryFormStartConfirm, 260, bool, bConfirm);

class GfMenuObjMercenaryForm : public GfMenuObj
{
public:
	explicit GfMenuObjMercenaryForm(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMercenaryForm() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void UpdateBladeCount(bool bInIncludeReserveBlade, bool bInUpdateApplyState);
	void RefreshBladeList();
	void UpdateReserveBlade(uint32 InIndex);
	void UpdateFavoriteOperation(ui::ObjAcc InLayAcc, uint32 InBladeId);
	bool IsTeamBlade(uint32 InBladeId);
	bool IsTempUnlink(uint32 InBladeId);
	void AddTempUnlink(uint32 InBladeId);
	void AddTeamBlade(uint32 InBladeId);
	bool SeqLeaveBlade(uint32& InOutState);
	bool SeqConfirmRemoveBladeSet(uint32& InOutState);
	bool SeqReturnMissionSelect(uint32& InOutState);
	bool SeqConfirmStart(uint32& InOutState);
	bool SeqOpenImage();
	bool SeqDepartureStart();
	bool SeqApperBlade(uint32& InOutState);
	bool SeqDepartureEnd(uint32& InOutState);
	bool SeqRevertBladeSet(uint32& InOutState);

private:
	mm::Ref<GfMenuBladeList> TeamBladeList;
	mm::Ref<GfMenuBladeList> ReserveBladeList;
	mm::Ref<ui::SelectObjList> TeamObjList;
	mm::Ref<ui::ControlCursorSelect> TeamCursor;
	mm::Ref<ui::SelectObjList> LeaderObjList;
	mm::Ref<ui::ControlCursorSelect> LeaderCursor;
	mm::Ref<ui::SelectObjList> BladeObjList;
	mm::Ref<ui::ControlCursorSelect> BladeCursor;
	mm::Ref<GfMenuReferenceNumber> BladeCountRef[4];
	mm::Ref<GfMenuReferenceNumber> FieldSkillCountRef[4];
	uint32 SortIndex = 0;
	GfMenuSequence<GfMenuObjMercenaryForm, 10> Sequence;
	GfMenuSequence<GfMenuObjMercenaryForm, 4> ImageSequence;
	GfBladeIdList TempUnlinkedBladeIds;
	bool bTeamConditionMatch = false;
	GfVoiceHandle LeaderVoiceHandle;
	GfSmallComHandle StartVoiceHandle;
	bool bCanSkipDeparture = false;
	bool bLeaderVoiceSkip = false;

	class MainListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class FormListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TeamListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ApplyListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class ListListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		int32 SelectIndex = 0;
	};

	class LeaderListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class StartListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class BlImgListener : public GfMenuObjListener<GfMenuObjMercenaryForm>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
