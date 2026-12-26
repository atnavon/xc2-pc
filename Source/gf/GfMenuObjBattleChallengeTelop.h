#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

enum GfMenuBattleChallengeTelopMode : uint8
{
	GfMenuBattleChallengeTelopMode_Title,
	GfMenuBattleChallengeTelopMode_Wave,
	GfMenuBattleChallengeTelopMode_WaveTimeUp,
	GfMenuBattleChallengeTelopMode_Success,
	GfMenuBattleChallengeTelopMode_Failed,
	GfMenuBattleChallengeTelopMode_FailedTimeUp,
};

UI_EVENT2(GfMenuObjEvent_BattleChallengeTelopOpen, 33, GfMenuBattleChallengeTelopMode, Mode, uint32, WaveIndex);

class GfMenuObjBattleChallengeTelop : public GfMenuObj
{
public:
	static bool Open(GfMenuCallContext* InCallContext, GfMenuBattleChallengeTelopMode InMode, uint32 InWaveIndex = 0);
	static void ForceClose();

	explicit GfMenuObjBattleChallengeTelop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBattleChallengeTelop() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void Reset();
	bool SeqStartTitleOpen();
	bool SeqStartOpen();
	bool SeqStartFadeOut();
	bool SeqWaveOpen();
	bool SeqWaveFadeOut();
	bool SeqSuccessOpen();
	bool SeqSuccessFadeOut();
	bool SeqFailedOpen();
	bool SeqFailedFadeOut();
	bool SeqEnd();
	bool SeqWaitAnimation();
	bool SeqWaitControl();

private:
	ui::ControlHandle WaitControlHandle;
	ui::ObjHandle WaitAnimationObjHandle;
	bool bTimeUp = false;
	mm::Ref<GfMenuReferenceNumber> WaveIndexRef;
	GfMenuSequence<GfMenuObjBattleChallengeTelop, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjBattleChallengeTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
