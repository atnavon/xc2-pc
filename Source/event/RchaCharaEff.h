#pragma once

#include "event.h"

#include "RchaNode.h"

MM_NAMESPACE(event)

enum RchaCharaEffTrack : uint32
{
	RchaCharaEffTrack_VolumeFade,
	RchaCharaEffTrack_VolumeFadeId,
	RchaCharaEffTrack_VolumeFadeUVWScaleX,
	RchaCharaEffTrack_VolumeFadeUVWScaleY,
	RchaCharaEffTrack_VolumeFadeUVWScaleZ,
	RchaCharaEffTrack_VolumeFadeCenterPosX,
	RchaCharaEffTrack_VolumeFadeCenterPosY,
	RchaCharaEffTrack_VolumeFadeCenterPosZ,
	RchaCharaEffTrack_VolumeFadeDistance,
	RchaCharaEffTrack_VolumeFadeDirectivity,
	RchaCharaEffTrack_VolumeFadeMeshIndex,
	RchaCharaEffTrack_VolumeFadeRatio,
	RchaCharaEffTrack_RimBloom,
	RchaCharaEffTrack_RimBloomId,
	RchaCharaEffTrack_AfterImage,
	RchaCharaEffTrack_AfterImageId1,
	RchaCharaEffTrack_AfterImageId2,
	RchaCharaEffTrack_AfterImageCaptureFrame,
	RchaCharaEffTrack_AfterImageExistFrame,
	RchaCharaEffTrack_AfterImageFadeOutFrame,
	RchaCharaEffTrack_COUNT,
};

class RchaCharaEff : public event::RchaNode
{
public:
	RchaCharaEff();
	virtual ~RchaCharaEff() override;
	virtual bool Initialize(const void* InBinData) override;
	float GetValue(event::RchaCharaEffTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	int32 GetValueInt(event::RchaCharaEffTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags = event::RchaNodeSampleFlag_None) const;
	uint32 GetVolumeFade(float InFrame) const;
	uint32 GetVolumeFadeId(float InFrame) const;
	mm::Vec3 GetVolumeFadeScale(float InFrame) const;
	mm::Vec3 GetVolumeFadeCenter(float InFrame) const;
	float GetVolumeFadeDistance(float InFrame) const;
	float GetVolumeFadeDirectivity(float InFrame) const;
	int32 GetVolumeFadeMeshIndex(float InFrame) const;
	float GetVolumeFadeRatio(float InFrame) const;
	uint32 GetRimBloom(float InFrame) const;
	uint32 GetRimBloomId(float InFrame) const;
	uint32 GetAfterImage(float InFrame) const;
	uint32 GetAfterImageStartId(float InFrame) const;
	uint32 GetAfterImageEndId(float InFrame) const;
	float GetAfterImageCaptureFrame(float InFrame) const;
	float GetAfterImageExistFrame(float InFrame) const;
	float GetAfterImageFadeOutFrame(float InFrame) const;

private:
	uint32 TrackIndices[event::RchaCharaEffTrack_COUNT];
	bool bAnyTracks = false;
};

MM_NAMESPACE_END()
