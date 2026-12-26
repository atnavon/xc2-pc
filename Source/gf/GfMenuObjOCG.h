#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_OCGOpenResult, 33, uint32, PlayerDamage, uint32, PartyDamage);
UI_EVENT(GfMenuObjEvent_OCGEndResult, 257);
UI_EVENT(GfMenuObjEvent_OCGNoticeExtend, 258);

class GfMenuObjOCG : public GfMenuObj
{
public:
	static void Disp(bool bInEnable);
	static void OpenGear();
	static void CloseGear();
	static void OpenResult(GfMenuCallContext* InCallContext, uint32 InPlayerDamage, uint32 InPartyDamage);
	static void CloseResult();
	static void NoticeExtend();

	explicit GfMenuObjOCG(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjOCG() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void RefreshGearCount(ui::ObjAcc InSpecialLayAcc, uint32 InCount);
	bool SeqStartResult();
	bool SeqCloseResult();
	bool SeqEndResult();
	bool SeqControlWait();
	bool SeqAnimationWait();

private:
	fw::SoundHandle SeHandle;
	uint32 GearCount = 0;
	mm::Ref<GfMenuReferenceNumber> PlayerDamageRef;
	mm::Ref<GfMenuReferenceNumber> PartyDamageRef;
	ui::ObjHandle ResultAnimationImgHandle;
	ui::ControlHandle ResultControlHandle;
	GfMenuSequence<GfMenuObjOCG, 16> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjOCG>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ResultListener : public GfMenuObjListener<GfMenuObjOCG>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
