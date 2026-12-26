#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum CharaIkUpdaterFlag : uint8
{
	CharaIkUpdaterFlag_All,
	CharaIkUpdaterFlag_FootMain,
	CharaIkUpdaterFlag_FootWalk,
	CharaIkUpdaterFlag_FootMotion,
	CharaIkUpdaterFlag_Target,
	CharaIkUpdaterFlag_TargetNoSpine,
	CharaIkUpdaterFlag_Lens,
	CharaIkUpdaterFlag_COUNT,
};

MM_ENUM_BITMAP(CharaIkUpdaterFlag, CharaIkUpdaterFlags);

enum CharaIkUpdaterDirtyFlag : uint8
{
	CharaIkUpdaterDirtyFlag_All,
	CharaIkUpdaterDirtyFlag_Foot,
	CharaIkUpdaterDirtyFlag_Target,
	CharaIkUpdaterDirtyFlag_TargetPos,
	CharaIkUpdaterDirtyFlag_Lens,
	CharaIkUpdaterDirtyFlag_COUNT,
};

MM_ENUM_BITMAP(CharaIkUpdaterDirtyFlag, CharaIkUpdaterDirtyFlags);

enum CharaIkUpdaterFootType : uint32
{
	CharaIkUpdaterFootType_Main,
	CharaIkUpdaterFootType_Walk,
	CharaIkUpdaterFootType_Motion,
};

class CharaIkUpdater : public mm::NoCopy
{
public:
	CharaIkUpdater();
	~CharaIkUpdater();
	void Setup(GfObjHandle InGameObjHandle);
	void Cleanup();
	void Update();
	void SetAllEnable(bool bInEnable);
	void SetFootEnable(bool bInEnable, event::CharaIkUpdaterFootType InType);
	void SetTargetEnable(bool bInEnable, float InFadeDuration, bool bInNoSpine);
	void SetTargetPos(const mm::Vec3& InPos);
	void SetLensEnable(bool bInEnable, const mm::Vec2& InTarget);
	bool IsTargetEnable() const;
	bool IsLensEnable() const;

private:
	GfObjHandle GameObjHandle;
	event::CharaIkUpdaterFlags Flags;
	event::CharaIkUpdaterDirtyFlags DirtyFlags;
	float TargetFadeDuration = 0.0f;
	mm::Vec3 TargetPos = mm::Vec3::Zero;
	mm::Vec2 LensTarget = mm::Vec2::Zero;
	mm::Vec2 LensTranslateMin = mm::Vec2::Zero;
	mm::Vec2 LensTranslateMax = mm::Vec2::Zero;
	mm::Vec2 LensRotateMin = mm::Vec2::Zero;
	mm::Vec2 LensRotateMax = mm::Vec2::Zero;
};

MM_NAMESPACE_END()
