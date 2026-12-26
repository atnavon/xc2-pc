#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_BattleTimeOpen, 33, uint32, Param);
UI_EVENT(GfMenuObjEvent_BattleTimeNoticeNewRecord, 256);
UI_EVENT(GfMenuObjEvent_BattleTimeNoticeTimeLimit, 257);
UI_EVENT(GfMenuObjEvent_BattleTimeNoticeNewRecordClose, 258);
UI_EVENT(GfMenuObjEvent_BattleTimeReset, 259);

enum GfMenuBattleTimeType : uint8
{
	GfMenuBattleTimeType_Time,
	GfMenuBattleTimeType_Ether,
	GfMenuBattleTimeType_Score,
};

class GfMenuObjBattleTime : public GfMenuObj
{
public:
	static void Open(GfMenuBattleTimeType InType, uint32 InParam = 0);
	static void Close(GfMenuBattleTimeType InType);
	static void OpenFromBattleChallenge();
	static void CloseAll();
	static void Reset();
	static void NoticeNewRecord();
	static void NoticeTimeLimit();

	explicit GfMenuObjBattleTime(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBattleTime() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void ResetGetBox();
	bool SeqNewRecordFadeIn();
	bool SeqNewRecordSe();
	bool SeqNewRecordWait();
	bool SeqNewRecordFadeOut();
	bool SeqNewRecordFadeWait();
	bool SeqNewRecordEnd();
	bool SeqGetBoxStart();
	bool SeqGetBoxWait();
	bool SeqGetBoxEnd();

private:
	GfMenuSequence<GfMenuObjBattleTime, 8> NewRecordSequence;
	GfMenuSequence<GfMenuObjBattleTime, 8> GetBoxSequence;

	class TimeListener : public GfMenuObjListener<GfMenuObjBattleTime>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
		void ClearNewRecord(ui::ObjAcc TimeLayAcc);

		bool bOpen = false;
		bool bNewRecord = false;
		bool bReset = false;
		ui::ControlHandle ControlHandle;
	};

	class EtherListener : public GfMenuObjListener<GfMenuObjBattleTime>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		ui::ControlHandle ControlHandle;
	};

	class ScoreListener : public GfMenuObjListener<GfMenuObjBattleTime>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		ui::ControlHandle ControlHandle;
	};
};

MM_NAMESPACE_END()
