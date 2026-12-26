#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_KizunaRingBladePadInput, 257);
UI_EVENT(GfMenuObjEvent_KizunaRingBladeProcComplete, 258);

struct GfMenuBladeKizunaRingAchievementInfo
{
	uint16 Line;
	uint16 Level;
	GfBladeAchievementReleaseType ReleaseType;
};

class GfMenuObjBladeKizunaRing : public GfMenuObj
{
public:
	static void SetBladeId(uint32 InBladeId);
	static bool Attach(GfMenuCallContext* InCallContext);

	explicit GfMenuObjBladeKizunaRing(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeKizunaRing() override;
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
	bool UpdateAchievementList();
	bool ProcAchieve(ui::ObjAcc InMainLayAcc);
	bool SeqAchieve(uint32& InOutState);
	bool SeqComplete(uint32& InOutState);
	bool SeqEnd();
	bool SeqWait();
	bool SeqWaitVoice();

private:
	uint32 StandaloneBladeId = 0;
	uint32 SelectIndex = NO_INDEX;
	bool bSkillDetailDisp = false;
	mm::Ref<ui::SelectObjList> RingObjList;
	mm::Ref<ui::ControlFrame> RingFrame;
	mm::Ref<GfMenuCallContext> AchievementCallContext;
	mm::Ref<GfMenuCallContext> CompleteCallContext;
	mm::Ref<GfMenuItemList> CompleteItemList;
	GfVoiceHandle AchievementVoiceHandle;
	GfSmallComHandle CompleteVoiceCommandHandle;
	uint32 AchievementVoiceLine = 0;
	uint8 AchievementTypeBitmap = 0;
	uint8 AchievementType = 0;
	mm::InlineVector<GfMenuBladeKizunaRingAchievementInfo, 50> AchievementList;
	GfMenuSequence<GfMenuObjBladeKizunaRing, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class RingListener : public GfMenuObjListener<GfMenuObjBladeKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bFirstSelect = false;
	};

	class RingPadListener : public GfMenuObjListener<GfMenuObjBladeKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SkillDetailListener : public GfMenuObjListener<GfMenuObjBladeKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class BladeSkillInfoListener : public GfMenuObjListener<GfMenuObjBladeKizunaRing>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
