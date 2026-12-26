#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

class ObjWarp : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Warp, gmk::bin::ObjWarp);
	MM_RTTI_CHILD(gmk::ObjWarp, gmk::Obj);

	ObjWarp();
	virtual ~ObjWarp() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj(uint32 InIndex);
	void DisposeGameObj(uint32 InIndex, bool bInFadeOut);
	bool CanPopGameObj(uint32 InIndex) const;
	bool CanDepopGameObj(uint32 InIndex) const;
	bool IsPopCondMatchedExceptDist() const;
	void CreateEffect(uint32 InIndex);
	void DisposeEffect(uint32 InIndex, bool bInFadeOut);
	void EnableEffect();
	void DisableEffect();
	mm::Vec3 GetPos(uint32 InIndex) const;
	float GetRot(uint32 InIndex) const;
	float GetNameRadius() const;

private:
	GfObjHandle GameObjHandles[2];
	fw::EffectHandle EffectHandles[2];
	gmk::GameCond PopCondition;
	gmk::GimmickCond PopGimmick;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	gmk::DistCond EffectDistance;
	uint16 NameRadius = 0;
	bool bDisp = true;
	bool bDisableEffect = false;
};

MM_NAMESPACE_END()
