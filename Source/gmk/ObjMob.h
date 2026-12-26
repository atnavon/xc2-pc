#pragma once

#include "gmk.h"

#include "IMob.h"
#include "Mob.h"
#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjMob : public gmk::Obj, public gmk::IMob
{
public:
	GMK_CHILD(gmk::Type_Mob, gmk::bin::ObjMob);
	MM_RTTI_CHILD(gmk::ObjMob, gmk::Obj);

	ObjMob();
	virtual ~ObjMob() override;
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
	virtual bool IMob_GetCheckPos(mm::Vec3& OutPosition) override;
	virtual bool IMob_FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) override;
	virtual void IMob_OnPopGameObj(GfObjHandle InGameObjHandle) override;
	virtual void IMob_OnCreateGameObjs(uint32 InCount) override;
	bool GetSquadMemberIndex(uint32& OutIndex) const;
	gmk::Squad* GetSquad() const;

private:
	gmk::Mob Mob;
};

MM_NAMESPACE_END()
