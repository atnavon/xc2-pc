#pragma once

#include "gmk.h"

#include "Obj.h"

MM_NAMESPACE(gmk)

enum JumpType : uint8
{
	JumpType_Wall,
	JumpType_Big,
};

class ObjJump : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Jump, gmk::bin::ObjJump);
	MM_RTTI_CHILD(gmk::ObjJump, gmk::Obj);

	ObjJump();
	virtual ~ObjJump() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj();
	void DisposeGameObj(bool bInFadeOut);
	bool CanPopGameObj() const;
	bool CanDepopGameObj() const;
	bool IsPopCondMatchedExceptDist() const;
	void CreateEffect();
	void DisposeEffect(bool bInFadeOut);
	void EnableEffect();
	void DisableEffect();
	gmk::JumpType GetJumpType() const;
	mm::Vec3 GetStartPos() const;
	mm::Vec3 GetEndPos() const;
	float GetStartRot() const;
	float GetEndRot() const;
	float GetHeight() const;
	float GetDuration() const;
	float GetNameRadius() const;

private:
	GfObjHandle GameObjHandle;
	fw::EffectHandle EffectHandle;
	gmk::GameCond PopCondition;
	gmk::DistHeightCond PopDistance;
	gmk::DistHeightCond DepopDistance;
	gmk::DistCond EffectDistance;
	gmk::JumpType JumpType = {};
	uint16 NameRadius = 0;
	bool bPopCond = false;
	bool bDisp = true;
	bool bDisableEffect = false;
};

MM_NAMESPACE_END()
