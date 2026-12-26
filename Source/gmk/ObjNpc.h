#pragma once

#include "gmk.h"

#include "INpc.h"
#include "Npc.h"
#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjNpc : public gmk::Obj, public gmk::INpc
{
public:
	GMK_CHILD(gmk::Type_Npc, gmk::bin::Obj);
	MM_RTTI_CHILD(gmk::ObjNpc, gmk::Obj);

	ObjNpc();
	virtual ~ObjNpc() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual bool IsValidView() const override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	virtual bool INpc_GetCheckPos(mm::Vec3& OutPosition) override;
	virtual bool INpc_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) override;
	virtual void INpc_OnPopGameObj(GfObjHandle InGameObjHandle) override;
	virtual void INpc_OnDepopGameObj(GfObjHandle InGameObjHandle) override;
	void SetDispOverride(bool bInDisp);
	bool IsPopCondMatchedExceptDist() const;

private:
	gmk::Npc Npc;
	bool bDisp = true;
	bool bDispOverride = true;
};

MM_NAMESPACE_END()
