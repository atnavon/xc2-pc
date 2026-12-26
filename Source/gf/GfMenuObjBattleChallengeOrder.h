#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

class GfMenuObjBattleChallengeOrder : public GfMenuObj
{
public:
	explicit GfMenuObjBattleChallengeOrder(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBattleChallengeOrder() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void Refresh();
	void RefreshDifficulty();
	void UpdateInputEnable(uint32 InChallengeId);
	bool CanSelect(uint32 InChallengeId) const;
	bool CanOrder(uint32 InChallengeId) const;
	bool SeqWaitVoice();
	bool SeqClose();
	bool SeqWaitTutorial();
	bool SeqReturn();

private:
	GfVoiceHandle VoiceHandle;
	uint32 DifficultyIndex = 0;
	uint32 DifficultyCount = 0;
	bool bOrderEnable = false;
	mm::Ref<GfMenuCallContext> OrderCallContext;
	mm::Ref<GfMenuIdList> ChallengeIdList;
	mm::Ref<GfMenuDriverList> DetailDriverList;
	mm::Ref<GfMenuDriverList> LimitDriverList;
	mm::Ref<GfMenuBladeList> LimitBladeList;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	GfMenuSequence<GfMenuObjBattleChallengeOrder, 4> Sequence;

	class ListListener : public GfMenuObjListener<GfMenuObjBattleChallengeOrder>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class LimitListener : public GfMenuObjListener<GfMenuObjBattleChallengeOrder>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
