#pragma once

#include "gmk.h"

#include "Obj.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

class ObjCollection : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Collection, gmk::bin::ObjCollection);
	MM_RTTI_CHILD(gmk::ObjCollection, gmk::Obj);

	ObjCollection();
	virtual ~ObjCollection() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void SeqUpdatePopDepop(float InDeltaTime);
	void SeqUpdateRepop(float InDeltaTime);
	void CreateGameObj();
	void DisposeGameObj();
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopCondMatched() const;
	bool IsPopCondMatchedExceptDist() const;
	void CreateEffect();
	void DisposeEffect(bool bInFadeOut);
	void SetTargetable(bool bInEnable);
	float GetNameRadius() const;
	bool IsWaitRepop() const;

private:
	GfObjHandle GameObjHandle;
	fw::EffectHandle EffectHandle;
	gmk::GameCond PopCondition;
	gmk::WeatherCond PopWeather;
	gmk::TimeCond PopTime;
	gmk::DistCond PopDistance;
	float RepopTime = 0.0f;
	float RepopRemaining = 0.0f;
	uint16 NameRadius = 0;
	bool bDisp = true;
	mm::MemberFunction<void(gmk::ObjCollection::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
