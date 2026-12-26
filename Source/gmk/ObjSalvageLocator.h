#pragma once

#include "gmk.h"

#include "Obj.h"

#include "gf/GfFieldObjEmitter.h"

MM_NAMESPACE(gmk)

class ObjSalvageLocator : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_SalvageLocator, gmk::bin::ObjSalvageLocator);
	MM_RTTI_CHILD(gmk::ObjSalvageLocator, gmk::Obj);

	ObjSalvageLocator();
	virtual ~ObjSalvageLocator() override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void DisposeGameObj(bool bInFadeOut);
	void CreateCollectDropItemEmitter();
	void DisposeCollectDropItemEmitter();
	void CreateTreasureGameObj();
	void DisposeTreasureGameObj(bool bInFadeOut);
	void CreateEnemyGameObj();
	void DisposeEnemyGameObj(bool bInFadeOut);
	void Pop(uint32 InSetId, float InWaitDuration = 0.0f);
	void SetEnemyPopInfo(uint32 InArrangeId, uint32 InLevelRev);
	void DepopTreasure(float InWaitDuration);
	void SyncDepopTreasure();
	void OnEnemyDead(GfObjHandle InGameObjHandle);
	void OnEnemyHome();
	void SetTargetable(bool bInEnable);
	void SeqPopWait(float InDeltaTime);
	void SeqPop(float InDeltaTime);
	gmk::bin::SalvageLocatorType GetLocatorType() const;
	uint32 GetItemSetId() const;
	bool IsTreasure() const;
	bool IsTreasureExist() const;
	bool IsEnemyDead() const;

private:
	GfObjHandle GameObjHandle;
	float PopWaitElapsed = 0.0f;
	float PopWaitDuration = 0.0f;
	float DepopTreasureWaitElapsed = 0.0f;
	float DepopTreasureWaitDuration = 0.0f;
	uint32 PopSetId = 0;
	uint32 EnemyArrangeId = 0;
	uint8 EnemyLevelRev = 0;
	bool bTreasureOpened = false;
	bool bEnemyDead = false;
	bool bEnemyHome = false;
	bool bCollectPop = false;
	gmk::ObjSalvage* Salvage = nullptr;
	GfFieldObjEmitter CollectDropItemEmitter;
	mm::MemberFunction<void(gmk::ObjSalvageLocator::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
