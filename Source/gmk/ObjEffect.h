#pragma once

#include "gmk.h"

#include "Obj.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

enum EffectCondFlag : uint8
{
	EffectCondFlag_PopCommon,
	EffectCondFlag_PopDist,
	EffectCondFlag_DepopDist,
	EffectCondFlag_COUNT,
};

MM_ENUM_BITMAP(EffectCondFlag, EffectCondFlags);

class ObjEffect : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Effect, gmk::bin::ObjEffect);
	MM_RTTI_CHILD(gmk::ObjEffect, gmk::Obj);

	ObjEffect();
	virtual ~ObjEffect() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void UpdatePopDepopCond();
	void ResetEffect();
	void CreateEffect();
	void DisposeEffect(bool bInFadeOut);
	void SeqValidateEffect(float InDeltaTime);
	void SeqUpdate(float InDeltaTime);
	void GetLocatorPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) const;
	bool CanPopEffect() const;
	bool CanDepopEffect() const;
	bool IsPopCommonCondMatched() const;
	bool IsPopDistCondMatched(const mm::Vec3& InPosition) const;
	bool IsDepopDistCondMatched(const mm::Vec3& InPosition) const;

private:
	fw::EffectHandle EffectHandle;
	gmk::EffectCondFlags CondFlags;
	gmk::GameCond PopCondition;
	gmk::ScenarioCond PopScenario;
	gmk::QuestCond PopQuest;
	gmk::TimeCond PopTime;
	gmk::WeatherCond PopWeather;
	gmk::InOutCond PopInOut;
	gmk::CloudCond PopCloud;
	mm::MemberFunction<void(gmk::ObjEffect::*)(float)> UpdateFunc;
	void* BinEffectData = nullptr;
	bool bDisp = true;
	bool bCamAxis = false;
	bool bIndoor = false;
	bool bIndoorChanged = false;
};

MM_NAMESPACE_END()
