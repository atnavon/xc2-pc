#pragma once

#include "gmk.h"

#include "Enemy.h"
#include "IEnemy.h"
#include "ObjRoute.h"
#include "RouteNavi.h"

#include "mm/Vector.h"

MM_NAMESPACE(gmk)

struct RoutedEnemyNaviInfo
{
	GfObjHandle GameObjHandle;
	gmk::RouteNavi RouteNavi;
};

class ObjRoutedEnemy : public gmk::ObjRoute, public gmk::IEnemy
{
public:
	GMK_CHILD(gmk::Type_RoutedEnemy, gmk::bin::ObjRoutedEnemy);
	MM_RTTI_CHILD(gmk::ObjRoutedEnemy, gmk::ObjRoute);

	ObjRoutedEnemy();
	virtual ~ObjRoutedEnemy() override;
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
	virtual gmk::IObjList* GetPointList() const override;
	virtual bool IEnemy_GetCheckPos(mm::Vec3& OutPosition) override;
	virtual bool IEnemy_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo) override;
	virtual bool IEnemy_IsYSnap() override;
	virtual bool IEnemy_OnPopGameObj(GfObjHandle InGameObjHandle) override;
	virtual void IEnemy_OnCreateGameObjs(uint32 InCount) override;
	void OnEnemyDead(GfObjHandle InGameObjHandle);
	void SetTriggerPopCondMatched(bool bInMatched);
	void ClearRepopCounter();
	bool RequestForcePop(const gmk::EnemyForcePopParams& InParams);
	bool IsForcePopRequested() const;
	void CreateRouteNavis(uint32 InCount);
	void DisposeRouteNavis();
	void BindRouteNavi(GfObjHandle InGameObjHandle, gmk::RouteNavi* InRouteNavi);
	void UnbindRouteNavi(GfObjHandle InGameObjHandle, bool bInDispose);
	gmk::RouteNavi* FindRouteNavi(GfObjHandle InGameObjHandle);
	gmk::RouteNavi* FindFreeRouteNavi();
	bool IsStopAtEnd() const;
	bool IsPopPointRouteEnd(gmk::RouteNavi* InRouteNavi) const;
	bool GetSquadMemberIndex(uint32& OutIndex, GfObjHandle InGameObjHandle) const;
	gmk::Squad* GetSquad() const;
	const gmk::DistHeightCond& GetDepopDistance() const;
	bool HasArrangeId(uint32 InArrangeId, bool bInGuaranteeOnly);
	bool HasGenusId(uint32 InGenusId, bool bInGuaranteeOnly);
	bool IsPopCondMatchedExceptDist() const;
	bool IsRepop() const;
	bool IsInvincible() const;

private:
	gmk::Enemy Enemy;
	mm::Vector<gmk::RoutedEnemyNaviInfo> NaviInfos;
	gmk::RouteNavi* PopRouteNavi = nullptr;
};

MM_NAMESPACE_END()
