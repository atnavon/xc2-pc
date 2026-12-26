#pragma once

#include "gmk.h"

#include "Acc.h"
#include "Common.h"
#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjGrave : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Grave, gmk::bin::ObjGrave);
	MM_RTTI_CHILD(gmk::ObjGrave, gmk::Obj);

	ObjGrave();
	virtual ~ObjGrave() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void UpdateTargetable();
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	bool RequestPopEnemy();
	bool RequestPopEnemy(gmk::Type InType);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	uint32 GetEnemyId() const;
	bool IsEnemyDefeated() const;

private:
	GfObjHandle GameObjHandle;
	gmk::Acc EnemyAcc;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	uint16 PopId = 0;
	uint16 EnemyId = 0;
	bool bEnemyDefeated = false;
	bool bWaitPop = false;
};

MM_NAMESPACE_END()
