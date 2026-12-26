#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuObjBattleChallengeTelop.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_BattleChallengeTutorialOpen, 33, uint32, TutorialId);

class GfMenuObjBattleChallengeTutorial : public GfMenuObj
{
public:
	explicit GfMenuObjBattleChallengeTutorial(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBattleChallengeTutorial() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void RefreshList();
	bool SeqWaitLoading();
	bool SeqStartTelop();
	bool SeqWaitTelop();

private:
	mm::Ref<GfMenuCallContext> TelopCallContext;
	GfMenuBattleChallengeTelopMode TelopMode = GfMenuBattleChallengeTelopMode_Title;
	uint32 TelopWaveIndex = 0;
	mm::Ref<GfMenuIdList> TutorialIdList;
	GfMenuSequence<GfMenuObjBattleChallengeTutorial, 8> Sequence;

	class ListListener : public GfMenuObjListener<GfMenuObjBattleChallengeTutorial>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TutorialListener : public GfMenuObjListener<GfMenuObjBattleChallengeTutorial>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 TextCount = 0;
		uint32 TutorialId = 0;
		uint32 BgType = 0;
	};
};

MM_NAMESPACE_END()
