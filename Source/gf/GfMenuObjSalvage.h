#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_SalvageResultOpen, 33, uint8, Rank, bool, bBattleChallenge);

class GfMenuObjSalvage : public GfMenuObj
{
public:
	static void SetBattleChallengeNewRecord(bool bInEnable);
	static void OpenResult(GfMenuCallContext* InCallContext, uint8 InRank, bool bInBattleChallenge);
	static void OpenRecord(GfMenuCallContext* InCallContext);

	explicit GfMenuObjSalvage(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjSalvage() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqResultAppear();
	bool SeqResultLeave();
	bool SeqResultEnd();
	bool SeqRecordInfoOpen();
	bool SeqCtrlWait();
	bool SeqNewRecordFadeIn();
	bool SeqNewRecordSE();
	bool SeqNewRecordWait();
	bool SeqRecordStartConfirm();
	bool SeqRecordWaitConfirm();
	bool SeqRecordBoxOpen();
	bool SeqRecordFadeout();
	bool SeqRecordEnd();

private:
	static inline bool bBattleChallengeNewRecord = false;

	ui::ControlHandle WaitControlHandle;
	mm::Ref<GfMenuReferenceNumber> ChallengeIdRef;
	uint8 NewRecordBitmap = 0;
	bool bRecordConfirm = false;
	uint8 Rank = 0;
	bool bBattleChallenge = false;
	bool bAnimation = false;
	GfMenuSequence<GfMenuObjSalvage, 12> Sequence;

	class ResultListener : public GfMenuObjListener<GfMenuObjSalvage>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class RecordListener : public GfMenuObjListener<GfMenuObjSalvage>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
