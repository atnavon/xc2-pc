#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_KizunaRingDriverEnable, 258);
UI_EVENT(GfMenuObjEvent_KizunaRingDriverPadInput, 263);

class GfMenuObjDriverKizunaRing : public GfMenuObj
{
public:
	explicit GfMenuObjDriverKizunaRing(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjDriverKizunaRing() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void SetupRing(ui::ObjAcc InRingLayAcc);
	void SetupRingList(ui::ObjAcc InRingLayAcc);
	void RefreshRing(ui::ObjAcc InRingLayAcc);
	void SetupSkillDetail(ui::ObjAcc InSkillDetailLayAcc);
	void MovePointer(ui::ObjAcc InRingLayAcc, uint32 InIndex);
	void DispDetail();
	void StopVoice();
	bool SeqWait();
	bool SeqSkillAnime(uint32& InOutState);
	bool SeqUnlockAnime(uint32& InOutState);
	bool SeqCircleAnime(uint32& InOutState);
	bool SeqOpenAnime(uint32& InOutState);
	bool SeqExecSkill();
	bool SeqComplete(uint32& InOutState);
	bool SeqEndAnime();

private:
	uint32 SelectIndex = NO_INDEX;
	bool bSkillDetailDisp = false;
	mm::Ref<ui::SelectObjList> RingObjList;
	mm::Ref<ui::ControlFrame> RingFrame;
	mm::Ref<GfMenuCallContext> CallContext;
	mm::Ref<GfMenuCallContext> CompleteCallContext;
	mm::Ref<GfMenuItemList> CompleteItemList;
	GfVoiceHandle VoiceHandle;
	uint32 SelectRound = 0;
	GfMenuSequence<GfMenuObjDriverKizunaRing, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjDriverKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class RingListener : public GfMenuObjListener<GfMenuObjDriverKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bFirstSelect = false;
	};

	class RingPadListener : public GfMenuObjListener<GfMenuObjDriverKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SkillDetailListener : public GfMenuObjListener<GfMenuObjDriverKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DriverSkillInfoListener : public GfMenuObjListener<GfMenuObjDriverKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
