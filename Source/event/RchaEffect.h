#pragma once

#include "event.h"

#include "RchaNode.h"

MM_NAMESPACE(event)

enum RchaEffectTrack : uint32
{
	RchaEffectTrack_TranslateX,
	RchaEffectTrack_TranslateY,
	RchaEffectTrack_TranslateZ,
	RchaEffectTrack_RotateX,
	RchaEffectTrack_RotateY,
	RchaEffectTrack_RotateZ,
	RchaEffectTrack_ScaleX,
	RchaEffectTrack_ScaleY,
	RchaEffectTrack_ScaleZ,
	RchaEffectTrack_Speed,
	RchaEffectTrack_Generate,
	RchaEffectTrack_Alpha,
	RchaEffectTrack_Red,
	RchaEffectTrack_Green,
	RchaEffectTrack_Blue,
	RchaEffectTrack_ProgressStart,
	RchaEffectTrack_ProgressEnd,
	RchaEffectTrack_Unused_17,
	RchaEffectTrack_End,
	RchaEffectTrack_Kill,
	RchaEffectTrack_COUNT,
};

class RchaEffect : public event::RchaNode
{
public:
	RchaEffect();
	virtual ~RchaEffect() override;
	virtual bool Initialize(const void* InBinData) override;
	float GetValue(event::RchaEffectTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	int32 GetValueInt(event::RchaEffectTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	bool GetValueBool(event::RchaEffectTrack InTrack, float InFrame, bool bInDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	mm::Vec3 GetPosition(float InFrame) const;
	mm::Vec3 GetRotation(float InFrame) const;
	mm::Vec3 GetScale(float InFrame) const;
	mm::Col4 GetColor(float InFrame) const;
	float GetSpeed(float InFrame) const;
	int32 GetSkip(float InFrame) const;
	bool IsKill(float InFrame) const;
	bool IsEnd(float InFrame) const;
	bool IsGenerate(float InFrame) const;

private:
	uint32 TrackIndices[event::RchaEffectTrack_COUNT];
	bool bAnyTracks = false;
};

MM_NAMESPACE_END()
