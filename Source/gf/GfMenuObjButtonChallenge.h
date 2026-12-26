#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "ui/ControlSimple.h"

MM_NAMESPACE(gf)

UI_EVENT4(GfMenuObjEvent_ButtonChallengeOpen, 33, uint32, ChallengeId, uint32, SequenceId, bool, bShowResult, float, FadeOutTime);
UI_EVENT1(GfMenuObjEvent_ButtonChallengeRingOpen, 33, uint32, Index);
UI_EVENT(GfMenuObjEvent_ButtonChallengeResume, 257);
UI_EVENT1(GfMenuObjEvent_ButtonChallengeSetSpeed, 258, float, Speed);
UI_EVENT(GfMenuObjEvent_ButtonChallengeEnd, 259);
UI_EVENT(GfMenuObjEvent_ButtonChallengeMashEnd, 260);
UI_EVENT1(GfMenuObjEvent_ButtonChallengeRingClose, 261, uint32, Index);

enum GfButtonChallengeButtonType : uint8
{
	GfButtonChallengeButtonType_None,
	GfButtonChallengeButtonType_A,
	GfButtonChallengeButtonType_B,
	GfButtonChallengeButtonType_X,
	GfButtonChallengeButtonType_Y,
	GfButtonChallengeButtonType_Random,
};

enum GfButtonChallengeInputType : uint8
{
	GfButtonChallengeInputType_None,
	GfButtonChallengeInputType_Push,
	GfButtonChallengeInputType_Mash,
};

enum GfButtonChallengeResult : uint8
{
	GfButtonChallengeResult_None,
	GfButtonChallengeResult_Success,
	GfButtonChallengeResult_Failed,
};

enum GfButtonChallengeCallResultType : uint8
{
	GfButtonChallengeCallResultType_Points = 2,
	GfButtonChallengeCallResultType_ResultId = 3,
};

enum GfButtonChallengeResultId : uint8
{
	GfButtonChallengeResultId_Good = 1,
	GfButtonChallengeResultId_Great = 2,
	GfButtonChallengeResultId_Excellent = 3,
};

struct GfButtonChallengeInfo
{
	GfButtonChallengeButtonType ButtonType = {};
	GfButtonChallengeInputType InputType = {};
	uint8 Points = 0;
	uint16 PushRange = 0;
	uint16 PushSweetRange = 0;
	uint16 PushSweetFrame = 0;
	uint8 MashingCount = 0;
	uint16 MashingTime = 0;
	uint16 Start = 0;
	uint16 Hit = 0;
	uint16 End = 0;
};

class GfMenuObjButtonChallenge : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, uint32 InChallengeId, bool bInShowResult = true, float InFadeOutTime = 0.25f);
	static void OpenSequence(GfMenuCallContext* InCallContext, uint32 InSequenceId, bool bInShowResult = true, float InFadeOutTime = 0.25f);
	static void Close(GfMenuCallContext* InCallContext);
	static void Resume(GfMenuCallContext* InCallContext);
	static void SetSpeed(GfMenuCallContext* InCallContext, float InSpeed);

	explicit GfMenuObjButtonChallenge(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjButtonChallenge() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupChallenge(uint32 InChallengeId);
	void NextChallenge();
	void NotifyChallengeResult();
	void Setup(uint32 InChallengeIndex, bool bInFirst);
	void SetupV2();
	void SetRingScale(float InScale);
	void SetRingScaleV2(uint32 InIndex, float InScale);
	void PushChallengeButton(GfButtonChallengeButtonType InType);
	void PushChallengeButtonV2(GfButtonChallengeButtonType InType);
	void StopActiveControl();
	bool IsActiveControl();
	bool IsV2();
	uint32 GetResultPoints();
	bool SeqStart();
	bool SeqAppearCursor();
	bool SeqMovePush();
	bool SeqMoveMash();
	bool SeqWaitMash();
	bool SeqSuccess();
	bool SeqFailed();
	bool SeqRunningV2();
	bool SeqWaitRestartV2();
	bool SeqWaitMashV2();
	bool SeqCheckSequence();
	bool SeqResultStart();
	bool SeqResultWait();
	bool SeqClose();
	bool SeqEnd();

private:
	static constexpr uint32 BUTTON_CHALLENGE_MAX = 3;

	uint32 SequenceId = 0;
	uint32 SequenceIndex = 0;
	int16 RingHitBaseSize = 0;
	int16 RingOuterBaseSize = 0;
	uint16 ChallengeSpeed = 0;
	uint16 ChallengeWait = 0;
	uint8 ChallengeType = 0;
	uint8 ChallengeIndex = 0;
	GfButtonChallengeResult Result = {};
	uint32 TotalPoints = 0;
	uint32 MashStep = 0;
	uint32 MashCount = 0;
	float MoveProgress = -1.0f;
	float Speed = 1.0f;
	mm::InlineVector<GfButtonChallengeInfo, BUTTON_CHALLENGE_MAX> Challenges;
	ui::ControlHandle ActiveControlHandle;
	bool bPause = false;
	bool bResumeV2 = false;
	bool bShowResult = true;
	bool bControlMove = false;
	bool bResultNotify = false;
	bool bExcellent = false;
	float FadeOutTime = 0.25f;
	float ElapsedTimeV2 = 0.0f;
	float MashRemaining = 0.0f;
	float ResultWaitRemaining = 0.0f;
	uint32 FrameIndexV2 = 0;
	uint32 MashFrameCountV2 = 0;
	uint32 CompletedBitmapV2 = 0;
	ui::ControlSimple<1> Control;
	ui::ControlSimpleUpdater<1> ControlUpdater;
	ui::ControlSimple<1> ControlsV2[BUTTON_CHALLENGE_MAX];
	ui::ControlSimpleUpdater<1> ControlUpdatersV2[BUTTON_CHALLENGE_MAX];
	GfMenuSequence<GfMenuObjButtonChallenge, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjButtonChallenge>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class RingListener : public GfMenuObjListener<GfMenuObjButtonChallenge>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		bool bFadeIn = false;
		uint8 ChallengeIndex = 0;
	};
};

MM_NAMESPACE_END()
