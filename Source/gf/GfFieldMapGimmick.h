#pragma once

#include "gf.h"

#include "GfFieldSkillChallenge.h"
#include "GfSingleton.h"

#include "gmk/Acc.h"
#include "gmk/Camera.h"
#include "gmk/Se.h"

MM_NAMESPACE(gf)

class GfFieldMapGimmick : public GfFieldSkillChallenge, public GfSingleton<GfFieldMapGimmick>
{
public:
	GfFieldMapGimmick();
	virtual ~GfFieldMapGimmick() override;
	virtual void Start(GfObjHandle InObjHandle) override;
	virtual void End() override;
	virtual bool IsEnd() override;
	virtual void OnFieldSkillSuccess() override;
	virtual void OnFieldSkillFail() override;
	virtual void Update(float InDeltaTime) override;
	void SeqCameraWaitLoad(float InDeltaTime);
	void SeqCameraWaitEnd(float InDeltaTime);
	void SeqMapPartInit(float InDeltaTime);
	void SeqMapPartWaitAnim(float InDeltaTime);
	void SeqMapPartWaitDelay(float InDeltaTime);
	void SeqMapObjInit(float InDeltaTime);
	void SeqMapObjWaitDelay(float InDeltaTime);
	void SetSolved();
	bool IsUseCondMatched() const;

private:
	uint32 MapGimmickPartIndex = 0;
	uint32 MapPartId = 0;
	float DelayElapsed = 0.0f;
	float DelayDuration = 0.0f;
	bool bCameraLocal = false;
	bool bCameraNoWait = false;
	uint8 CameraPartyDisp = 0;
	fw::SoundHandle MapObjSoundHandle;
	gmk::Se MapPartSe[5];
	gmk::Acc GmkAcc;
	gmk::Camera GmkCamera;
	gmk::GameCond UseCondition;
	gmk::GimmickCond UseGimmick;
	gmk::ScenarioCond UseScenario;
	gmk::QuestCond UseQuest;
	gmk::TimeCond UseTime;
	gmk::WeatherCond UseWeather;
	mm::MemberFunction<void(GfFieldMapGimmick::*)(float)> CameraUpdateFunc;
	mm::MemberFunction<void(GfFieldMapGimmick::*)(float)> MapPartUpdateFunc;
	mm::MemberFunction<void(GfFieldMapGimmick::*)(float)> MapObjUpdateFunc;
};

MM_NAMESPACE_END()
