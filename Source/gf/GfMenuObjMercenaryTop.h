#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_MercenaryTopOpen, 33, bool, bResetMission);
UI_EVENT(GfMenuObjEvent_MercenaryTopRefresh, 256);

class GfMenuObjMercenaryTop : public GfMenuObj
{
public:
	static void SetOpenMissionId(uint32 InMissionId);
	static void UpdateTargetTeam();
	static void SetDispUnitReady(ui::ObjAcc InObjAcc, uint32 InIndex);
	static void SetDispUnitProgress(ui::ObjAcc InObjAcc, uint32 InIndex);
	static void SetDispUnitReturn(ui::ObjAcc InObjAcc, uint32 InIndex);

	explicit GfMenuObjMercenaryTop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMercenaryTop() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void UpdateBladeList();
	void UpdateMissionList();
	void RefreshMissionList();
	bool SeqUnitBreak(uint32& InOutState);
	bool SeqCannotOrder(uint32& InOutState);
	bool SeqExit();

private:
	mm::Ref<GfMenuIdList> ZoneIdList;
	mm::Ref<GfMenuIdList> MissionIdList;
	mm::Ref<GfMenuBladeList> TeamBladeList;
	mm::Ref<ui::SelectObjList> ZoneObjList;
	mm::Ref<ui::ControlRevolveSelect> ZoneRevolveControl;
	mm::Ref<ui::SelectObjList> UnitObjList;
	mm::Ref<ui::SelectObjList> MissionNoticeIconList;
	mm::Ref<ui::SelectObjList> MissionObjList;
	mm::Ref<GfMenuReferenceNumber> ZoneRef;
	mm::Ref<GfMenuReferenceNumber> MissionRef;
	mm::Ref<GfMenuReferenceQuest> QuestRef;
	mm::Ref<GfMenuCallContext> RewardCallContext;
	GfMenuSequence<GfMenuObjMercenaryTop, 8> Sequence;
	ui::ObjHandle ExitEventObjHandle;
	mm::Ref<GfMenuCallContext> DialogCallContext;
	bool bExitFade = true;

	class MainListener : public GfMenuObjListener<GfMenuObjMercenaryTop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ZoneListener : public GfMenuObjListener<GfMenuObjMercenaryTop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bBackgroundUpdatePending = false;
	};

	class MissionListener : public GfMenuObjListener<GfMenuObjMercenaryTop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
