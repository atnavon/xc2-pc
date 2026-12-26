#pragma once

#include "gmk.h"

#include "Obj.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

class ObjBattleChallengeReward : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_BattleChallengeReward, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjBattleChallengeReward, gmk::Obj);

	ObjBattleChallengeReward();
	virtual ~ObjBattleChallengeReward() override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void SetChallenge(uint32 InChallengeId, uint32 InRewardIndex);
	void InitWaitPopTime(float InWaitTime);
	void SetTargetable(bool bInEnable);
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	void SeqWaitPop(float InDeltaTime);
	void SeqWait(float InDeltaTime);
	void SeqDepopWait(float InDeltaTime);
	uint16 GetTreasureBoxResourceId() const;
	uint16 GetRewardSetId() const;

private:
	GfObjHandle GameObjHandle;
	uint32 ChallengeId = 0;
	uint32 RewardIndex = 0;
	float WaitPopTime = 0.0f;
	float Elapsed = 0.0f;
	bool bAccessed = false;
	bool bDisp = true;
	mm::MemberFunction<void(gmk::ObjBattleChallengeReward::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
