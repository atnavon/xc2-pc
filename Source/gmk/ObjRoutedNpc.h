#pragma once

#include "gmk.h"

#include "ObjNpc.h"
#include "ObjRoute.h"

#include "fw/Transform.h"

MM_NAMESPACE(gmk)

class ObjRoutedNpc : public gmk::ObjRoute, public gmk::INpc
{
public:
	GMK_CHILD(gmk::Type_RoutedNpc, gmk::bin::ObjRoute);
	MM_RTTI_CHILD(gmk::ObjRoutedNpc, gmk::ObjRoute);

	ObjRoutedNpc();
	virtual ~ObjRoutedNpc() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual bool IsValidView() const override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	virtual gmk::IObjList* GetPointList() const override;
	virtual bool INpc_GetCheckPos(mm::Vec3& OutPosition) override;
	virtual bool INpc_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) override;
	virtual void INpc_OnPopGameObj(GfObjHandle InGameObjHandle) override;
	virtual void INpc_OnDepopGameObj(GfObjHandle InGameObjHandle) override;
	bool IsPopCondMatchedExceptDist() const;
	gmk::RouteNavi* GetRouteNavi();

private:
	gmk::Npc Npc;
	gmk::RouteNavi* RouteNavi = nullptr;
	bool bResetPop = true;
	bool bDisp = true;
	fw::Transform UnbindTransform;
};

MM_NAMESPACE_END()
