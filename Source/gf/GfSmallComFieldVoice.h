#pragma once

#include "gf.h"

#include "GfGameVoice.h"
#include "GfObjCommon.h"
#include "GfSmallCom.h"

#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

struct GfSmallComFieldVoiceItemInfo
{
	GfObjIdent ObjIdent;
	float Delay = 0.0f;
	GfFieldVoiceType Type;
	GfGameVoiceResult Result = GfGameVoiceResult_None;
	uint32 Priority = 0;
	GfVoiceHandle VoiceHandle;
};

class GfSmallComFieldVoice : public GfSmallCom
{
public:
	static GfVoiceHandle Create(GfFieldVoiceType InType, uint32 InPriority);
	static GfVoiceHandle CreateFieldSkillStart(uint32 InBladeId, uint32 InFieldSkillId);
	static GfVoiceHandle CreateFieldSkillClear(uint32 InFieldSkillSettingId);
	static GfVoiceHandle CreateFieldSkillMiss(uint32 InFieldSkillSettingId);
	static GfVoiceHandle CreateCollect();
	static GfVoiceHandle CreateTreasureBox();
	static GfVoiceHandle CreateEngage(uint32 InBladeId);
	static GfVoiceHandle CreateAchievement(uint32 InBladeId, uint32 InLine);
	static GfVoiceHandle CreateReleaseBlade(uint32 InBladeId);
	static GfVoiceHandle CreateDriverKizuna(uint32 InDriverId);
	static GfVoiceHandle CreateFavorite(uint32 InObjId, GfFavoriteType InType);
	static GfVoiceHandle CreateJump(GfObjHandle InObjHandle);
	static GfVoiceHandle CreateFallDead(GfObjHandle InObjHandle);
	static GfVoiceHandle CreateHighLanding(GfObjHandle InObjHandle);
	static GfVoiceHandle CreateMercenariesIn(uint32 InBladeId);
	static GfVoiceHandle CreateMercenariesLeader(uint32 InBladeId);
	static GfSmallComHandle CreateMercenariesStart(uint32 InBladeId);
	static GfSmallComHandle CreateMercenariesEnd(uint32 InBladeId);
	static GfSmallComHandle CreateAchievementAll(uint32 InBladeId);
	static GfSmallComHandle CreateLevelUp(const GfObjIdent& InObjIdent);
	static GfSmallComHandle CreateLandmark();
	static GfSmallComHandle CreateUnexplored();
	static GfSmallComHandle CreateExitInn();
	static GfSmallComHandle CreateSkipTravel(bool bInMapChange);
	static GfSmallComHandle CreateBadWeather();
	static GfSmallComHandle CreateTime(GfFieldVoiceType InType);
	static GfSmallComHandle CreateRestart(GfFieldVoiceType InType);
	static void Stop(GfSmallComHandle InCommandHandle);
	static uint32 GetRandomPartyIndex();
	static bool IsGameObjDead(GfObjHandle InObjHandle);
	static bool IsGameObjValid(GfObjHandle InObjHandle);

	GfSmallComFieldVoice();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
	void AddItem(const GfObjIdent& InObjIdent, GfFieldVoiceType InType, uint32 InPriority, float InDelay = 0.0f);
	bool IsStopVoice() const;

private:
	bool bControlFreeWait = false;
	bool bControlFreeEnd = false;
	bool bEventStop = true;
	bool bStop = false;
	mm::InlineQueue<GfSmallComFieldVoiceItemInfo, 4> PlayQueue;
};

MM_NAMESPACE_END()
