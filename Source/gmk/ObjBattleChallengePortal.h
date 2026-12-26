#pragma once

#include "gmk.h"

#include "Obj.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

class ObjBattleChallengePortal : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_BattleChallengePortal, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjBattleChallengePortal, gmk::Obj);

	static bool OpenPortal();

	ObjBattleChallengePortal();
	virtual ~ObjBattleChallengePortal() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	void CreateEffect(uint32 InIndex);
	void DisposeEffect(uint32 InIndex, bool bInFadeOut);
	bool Open();
	void SeqValidateEffect(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	void SeqOpen(float InDeltaTime);
	void SeqWait(float InDeltaTime);
	void SeqFinish(float InDeltaTime);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopCondMatchedExceptDist() const;

private:
	GfObjHandle GameObjHandle;
	void* BinEffects[2];
	float WaitRemaining = 0.0f;
	fw::EffectHandle EffectHandles[2];
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::TimeCond PopTime;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	mm::MemberFunction<void(gmk::ObjBattleChallengePortal::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
