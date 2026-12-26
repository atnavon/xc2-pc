#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuReferenceFieldSkill.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_FieldSkillBaseOpen, 33, bool, bInSkill);
UI_EVENT2(GfMenuObjEvent_FieldSkillSingleOpen, 33, GfMenuFieldSkillInfo, FieldSkillInfo, uint16, BladeId);
UI_EVENT3(GfMenuObjEvent_FieldSkillResultOpen, 33, bool, bFailed, GfMenuStrHandle, StrHandle, uint32, FieldSkillSettingId);
UI_EVENT4(GfMenuObjEvent_FieldSkillTotalOpen, 256, GfMenuStrHandle, StrHandle, bool, bEmpty, GfMenuFieldSkillInfo, FieldSkillInfo1, GfMenuFieldSkillInfo, FieldSkillInfo2);
UI_EVENT(GfMenuObjEvent_FieldSkillTotalClose, 257);
UI_EVENT2(GfMenuObjEvent_FieldSkillTotalAddSkill, 258, uint8, Index, uint8, Level);
UI_EVENT(GfMenuObjEvent_FieldSkillBaseSpecial, 266);
UI_EVENT1(GfMenuObjEvent_FieldSkillSetSkipInput, 267, bool, bEnable);
UI_EVENT1(GfMenuObjEvent_FieldSkillTotalUndoSkill, 268, uint8, Index);
UI_EVENT(GfMenuObjEvent_FieldSkillContinue, 269);

struct GfMenuFieldSkillSingleParams
{
	GfMenuFieldSkillInfo FieldSkillInfo;
	uint32 BladeId = 0;
};

struct GfMenuFieldSkillTotalParams
{
	uint32 FieldSkillSettingId = 0;
	bool bEmpty = false;
	mm::InlineVector<GfMenuFieldSkillInfo, 2> FieldSkillInfos;
};

struct GfMenuFieldSkillResultParams
{
	uint32 FieldSkillSettingId = 0;
	bool bFailed = false;
};

class GfMenuObjFieldSkill : public GfMenuObj
{
public:
	static void OpenSingle(GfMenuCallContext* InCallContext, const GfMenuFieldSkillSingleParams& InParams);
	static void OpenTotal(GfMenuCallContext* InCallContext, const GfMenuFieldSkillTotalParams& InParams);
	static void OpenResult(GfMenuCallContext* InCallContext, const GfMenuFieldSkillResultParams& InParams);
	static void CloseSingle(GfMenuCallContext* InCallContext);
	static void CloseTotal(GfMenuCallContext* InCallContext);
	static void CloseResult(GfMenuCallContext* InCallContext);
	static void Close(GfMenuCallContext* InCallContext);
	static void SetSkipInput(GfMenuCallContext* InCallContext, bool bInEnable);
	static void AttachSkip(GfMenuCallContext* InCallContext);
	static void AddTotalSkillLevel(uint8 InSkillIndex, uint8 InSkillLevel);
	static void UndoTotalSkillLevel(uint8 InSkillIndex);
	static void ApplyBladeImage(ui::ObjAcc InBladeLayAcc);
	static void SetReferenceBladeId(uint32 InBladeId);
	static uint32 GetReferenceBladeId();

	explicit GfMenuObjFieldSkill(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjFieldSkill() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqWaitVoice();

private:
	static constexpr uint32 REF_BLADE_INDEX = 5;

	mm::Ref<GfMenuReferenceNumber> FieldSkillLevelRemainingRef[2];
	mm::Ref<GfMenuReferenceNumber> FieldSkillGaugeRef[2];
	mm::Ref<GfMenuReferenceFieldSkill> FieldSkillRef;
	mm::Ref<GfMenuFieldSkillList> FieldSkillList;
	GfMenuFieldSkillInfo FieldSkillInfo;
	bool bTotal = false;
	bool bEmpty = false;
	ui::ObjHandle ContinueLayHandle;
	GfVoiceHandle VoiceHandle;
	GfMenuSequence<GfMenuObjFieldSkill, 4> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TotalListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class BladeListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class BaseListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 AnimType = 0;
		bool bRepeat = false;
	};

	class SkillInfoListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		bool bName = false;
		uint32 BladeId = 0;
	};

	class ResultListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		bool bFailed = false;
	};

	class InputListener : public GfMenuObjListener<GfMenuObjFieldSkill>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
