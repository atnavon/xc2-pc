#pragma once

#include "gf.h"

#include "GfMenuObjPopup.h"
#include "GfQuestCommon.h"
#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComPopup : public GfSmallCom
{
public:
	static GfSmallComHandle CreateArts(uint32 InDriverId, uint32 InArtsId);
	static GfSmallComHandle CreateQuest(GfQuestHandle InQuestHandle);
	static GfSmallComHandle CreateIdea(uint32 InDriverId, GfIdea InIdea, uint32 InLevel);
	static GfSmallComHandle CreateAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static GfSmallComHandle CreateAffinity(uint32 InBladeId, uint32 InDriverId, uint32 InTrustRank);
	static GfSmallComHandle CreatePouch(uint32 InDriverId, uint32 InItemId, bool bInRefill);
	static GfSmallComHandle CreateMercenaryReturn(uint32 InMapId, uint32 InTeamId);
	static void CancelMercenaryReturn(uint32 InMapId, uint32 InTeamId);
	static GfSmallComHandle CreateMercenaryAdd(uint32 InMissionId);
	static GfSmallComHandle CreateDevelop(uint32 InMapId, uint32 InLevel);
	static GfSmallComHandle CreateSystem(uint32 InSystemId);
	static GfSmallComHandle CreateNewBattleChallenge(uint32 InChallengeId);

	explicit GfSmallComPopup(const GfMenuObjPopupParams& InParams);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfMenuObjPopupParams Params;
	float DelayRemaining = 20.0f;
};

MM_NAMESPACE_END()
