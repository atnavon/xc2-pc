#pragma once

#include "gmk.h"

#include "IMob.h"
#include "Mob.h"
#include "ObjRoute.h"
#include "RouteNavi.h"

#include "mm/Vector.h"

MM_NAMESPACE(gmk)

struct RoutedMobNaviInfo
{
	GfObjHandle GameObjHandle;
	gmk::RouteNavi RouteNavi;
};

class ObjRoutedMob : public gmk::ObjRoute, public gmk::IMob
{
public:
	GMK_CHILD(gmk::Type_RoutedMob, gmk::bin::ObjRoute);
	MM_RTTI_CHILD(gmk::ObjRoutedMob, gmk::ObjRoute);

	ObjRoutedMob();
	virtual ~ObjRoutedMob() override;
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
	virtual bool IMob_GetCheckPos(mm::Vec3& OutPosition) override;
	virtual bool IMob_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) override;
	virtual void IMob_OnPopGameObj(GfObjHandle InGameObjHandle) override;
	virtual void IMob_OnCreateGameObjs(uint32 InCount) override;
	void CreateRouteNavis(uint32 InCount);
	void DisposeRouteNavis();
	void BindRouteNavi(GfObjHandle InGameObjHandle, gmk::RouteNavi* InRouteNavi);
	void UnbindRouteNavi(GfObjHandle InGameObjHandle);
	gmk::RouteNavi* FindRouteNavi(GfObjHandle InGameObjHandle);
	gmk::RouteNavi* FindFreeRouteNavi();
	bool GetSquadMemberIndex(uint32& OutIndex) const;
	gmk::Squad* GetSquad() const;

private:
	gmk::Mob Mob;
	mm::Vector<gmk::RoutedMobNaviInfo> NaviInfos;
	gmk::RouteNavi* PopRouteNavi = nullptr;
};

MM_NAMESPACE_END()
