#pragma once

#include "gmk.h"

#include "Enemy.h"
#include "IEnemy.h"
#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjEnemy : public gmk::Obj, public gmk::IEnemy
{
public:
	GMK_CHILD(gmk::Type_Enemy, gmk::bin::ObjEnemy);
	MM_RTTI_CHILD(gmk::ObjEnemy, gmk::Obj);

	ObjEnemy();
	virtual ~ObjEnemy() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual bool IsValid() const override;
	virtual bool IsValidView() const override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	virtual bool IEnemy_GetCheckPos(mm::Vec3& OutPosition) override;
	virtual bool IEnemy_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo) override;
	virtual bool IEnemy_IsYSnap() override;
	virtual bool IEnemy_OnPopGameObj(GfObjHandle InGameObjHandle) override;
	virtual void IEnemy_OnCreateGameObjs(uint32 InCount) override;
	void OnEnemyDead(GfObjHandle InGameObjHandle);
	void SetTriggerPopCondMatched(bool bInMatched);
	void ClearRepopCounter();
	void SetWaveBound();
	void SetWaveJustPop();
	bool RequestForcePop(const gmk::EnemyForcePopParams& InParams);
	bool IsForcePopRequested() const;
	bool GetSquadMemberIndex(uint32& OutIndex, GfObjHandle InGameObjHandle) const;
	gmk::Squad* GetSquad() const;
	bool HasArrangeId(uint32 InArrangeId, bool bInGuaranteeOnly);
	bool HasGenusId(uint32 InGenusId, bool bInGuaranteeOnly);
	float GetWalkDistance() const;
	bool IsPointInsideRandomWalk(const mm::Vec3& InPoint) const;
	mm::Vec3 GetRandomWalkOffset(float InAngleMin, float InAngleMax, float InDistanceMin, float InDistanceMax) const;
	mm::Vec3 GetRandomWalkPoint(float InAngleMin, float InAngleMax, float InDistanceMin, float InDistanceMax) const;
	uint32 GetPopCountMax() const;
	const gmk::EnemyWavePopInfo& GetWavePopInfo() const;
	const gmk::DistHeightCond& GetDepopDistance() const;
	uint8 GetSummonBitmap() const;
	bool IsPopCondMatchedExceptDist() const;
	bool IsPopCondMatchedOfSummon() const;
	bool IsPopFinished() const;
	bool IsPopInfoValid() const;
	bool IsPopWaveRequest() const;
	bool IsRepop() const;
	bool IsInvincible() const;

private:
	gmk::Enemy Enemy;
};

MM_NAMESPACE_END()
