#pragma once

#include "gmk.h"

#include "Obj.h"

#include "fw/ColiUserData.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

class ObjDmgGimmick : public gmk::Obj, public fw::ColiUserData
{
public:
	GMK_CHILD(gmk::Type_DmgGimmick, gmk::bin::ObjDmgGimmick);
	MM_RTTI_CHILD(gmk::ObjDmgGimmick, gmk::Obj);

	ObjDmgGimmick();
	virtual ~ObjDmgGimmick() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	void SeqWaitCreateChildren(float InDeltaTime);
	void SeqUpdatePopDepop(float InDeltaTime);
	gmk::ObjDmgPhantom* GetPhantomObj(uint32 InIndex) const;
	gmk::ObjDmgEffect* GetEffectObj(uint32 InIndex) const;
	gmk::ObjDmgSe* GetSeObj(uint32 InIndex) const;
	bool IsPopCondMatched() const;
	float GetDamageInterval() const;
	uint8 GetPlayerDamageRate() const;
	uint8 GetEnemyDamageRate() const;

private:
	gmk::GameCond PopCondition;
	gmk::GameCond DepopCondition;
	gmk::GimmickCond DepopGimmick;
	gmk::DistCond EffectPopDistance;
	gmk::DistCond EffectDepopDistance;
	float DamageInterval = 0.0f;
	uint8 PlayerDamageRate = 0;
	uint8 EnemyDamageRate = 0;
	uint8 SoundId = 0;
	bool bPop = false;
	void* EffectBinData = nullptr;
	fw::SoundPack* SoundPack = nullptr;
	mm::MemberFunction<void(gmk::ObjDmgGimmick::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
