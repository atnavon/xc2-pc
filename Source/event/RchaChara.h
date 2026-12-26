#pragma once

#include "event.h"

#include "RchaNode.h"

MM_NAMESPACE(event)

enum RchaCharaTrack : uint32
{
	RchaCharaTrack_Dummy,
	RchaCharaTrack_DynamicsBlend,
	RchaCharaTrack_WeaponDisp,
	RchaCharaTrack_WeaponMount,
	RchaCharaTrack_WeaponBattle,
	RchaCharaTrack_WeaponAnimation,
	RchaCharaTrack_WeaponTranslateX,
	RchaCharaTrack_WeaponTranslateY,
	RchaCharaTrack_WeaponTranslateZ,
	RchaCharaTrack_WeaponRotateX,
	RchaCharaTrack_WeaponRotateY,
	RchaCharaTrack_WeaponRotateZ,
	RchaCharaTrack_WeaponScale,
	RchaCharaTrack_FootEffectL,
	RchaCharaTrack_FootEffectR,
	RchaCharaTrack_ActionType,
	RchaCharaTrack_FacePresetType,
	RchaCharaTrack_EyeType,
	RchaCharaTrack_TranslateX,
	RchaCharaTrack_TranslateY,
	RchaCharaTrack_TranslateZ,
	RchaCharaTrack_RotateX,
	RchaCharaTrack_RotateY,
	RchaCharaTrack_RotateZ,
	RchaCharaTrack_Scale,
	RchaCharaTrack_Target,
	RchaCharaTrack_TargetTranslateX,
	RchaCharaTrack_TargetTranslateY,
	RchaCharaTrack_TargetTranslateZ,
	RchaCharaTrack_COUNT,
};

class RchaChara : public event::RchaNode
{
public:
	RchaChara();
	virtual ~RchaChara() override;
	virtual bool Initialize(const void* InBinData) override;
	float GetValue(event::RchaCharaTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	int32 GetValueInt(event::RchaCharaTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	float GetDynamicsBlendWeight(float InFrame) const;
	int32 GetWeaponDisp(float InFrame) const;
	int32 GetWeaponMount(float InFrame) const;
	int32 GetWeaponBattle(float InFrame) const;
	bool IsWeaponAnimation(float InFrame) const;
	mm::Vec3 GetWeaponPosition(float InFrame) const;
	mm::Quat GetWeaponRotation(float InFrame) const;
	float GetWeaponScale(float InFrame) const;
	int32 GetFootEffectLeft(float InFrame) const;
	int32 GetFootEffectRight(float InFrame) const;
	int32 GetActionType(float InFrame) const;
	mm::Vec3 GetObjectPosition(float InFrame) const;
	mm::Quat GetObjectRotation(float InFrame) const;
	float GetObjectScale(float InFrame) const;
	bool IsTarget(float InFrame) const;
	mm::Vec3 GetTarget(float InFrame) const;
	int32 GetPartDisp(const char* InName, float InFrame) const;

private:
	uint32 TrackIndices[event::RchaCharaTrack_COUNT];
	bool bAnyTracks = false;
};

MM_NAMESPACE_END()
