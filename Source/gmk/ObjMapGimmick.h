#pragma once

#include "gmk.h"

#include "Obj.h"

#include "gf/GfFieldPartEffect.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

enum MapGimmickAnimType : uint32
{
	MapGimmickAnimType_Disp,
	MapGimmickAnimType_Anim,
	MapGimmickAnimType_AnimReverse,
	MapGimmickAnimType_AnimReset,
	MapGimmickAnimType_Switch1,
	MapGimmickAnimType_Switch2,
	MapGimmickAnimType_Switch3,
};

class ObjMapGimmick : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_MapGimmick, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjMapGimmick, gmk::Obj);

	ObjMapGimmick();
	virtual ~ObjMapGimmick() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj();
	void DisposeGameObj();
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopCondMatchedExceptDist() const;
	void SetSolved();
	void SetTriggerPopCondMatched(bool bInMatched);
	void ApplyFieldPartState();
	void ApplyStandaloneEffect(uint32 InMapPartId, bool bInLoop);
	void SeqInit(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	bool IsFinished() const;
	bool IsNameDisplay() const;
	float GetNameRadius() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::GimmickCond PopGimmick;
	gmk::TimeCond PopTime;
	gmk::WeatherCond PopWeather;
	gmk::DistCond PopDistance;
	uint16 NameRadius = 0;
	uint16 MapObjId = 0;
	bool bNameRaycast = false;
	bool bNameDisplay = true;
	bool bTrigger = false;
	bool bTriggerPopCondMatched = false;
	GfFieldPartEffect Effect;
	mm::MemberFunction<void(gmk::ObjMapGimmick::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
