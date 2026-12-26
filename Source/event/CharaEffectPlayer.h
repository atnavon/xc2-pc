#pragma once

#include "event.h"

#include "AnmScalar.h"

MM_NAMESPACE(event)

enum CharaEffectPlayerFlag : uint8
{
	CharaEffectPlayerFlag_VolumeFade0,
	CharaEffectPlayerFlag_VolumeFade1,
	CharaEffectPlayerFlag_RimBloom,
	CharaEffectPlayerFlag_AfterImage,
	CharaEffectPlayerFlag_VolumeFadeAnim0,
	CharaEffectPlayerFlag_VolumeFadeAnim1,
	CharaEffectPlayerFlag_COUNT,
};

MM_ENUM_BITMAP(CharaEffectPlayerFlag, CharaEffectPlayerFlags);

class CharaEffectPlayer : public mm::NoCopy
{
public:
	CharaEffectPlayer();
	~CharaEffectPlayer();
	void Setup(GfObjHandle InGameObjHandle);
	void Cleanup();
	void Update(float InDeltaTime);
	void PlayVolumeFade(uint32 InLayerIndex, uint32 InId, const mm::Vec3& InScale, const mm::Vec3& InCenter, uint32 InMeshIndex, float InDistance, float InDirectivity, float InRatio);
	void StopVolumeFade(uint32 InLayerIndex);
	void PlayVolumeFadeAnim(uint32 InLayerIndex, float InRatio, float InDuration);
	void UpdateVolumeFadeAnim(uint32 InLayerIndex, float InDeltaTime);
	void PlayRimBloom(uint32 InId);
	void StopRimBloom();
	void PlayAfterImage(uint32 InStartId, uint32 InEndId, float InCaptureFrame, float InExistFrame, float InFadeOutFrame);
	void StopAfterImage();

private:
	static constexpr uint32 VOLUME_FADE_LAYER_COUNT = 2;

	event::CharaEffectPlayerFlags Flags;
	GfObjHandle GameObjHandle;
	uint32 VolumeFadeId[VOLUME_FADE_LAYER_COUNT] = { 0, 0 };
	mm::Vec3 VolumeFadeScale[VOLUME_FADE_LAYER_COUNT];
	mm::Vec3 VolumeFadeCenter[VOLUME_FADE_LAYER_COUNT];
	uint32 VolumeFadeMeshIndex[VOLUME_FADE_LAYER_COUNT];
	float VolumeFadeDistance[VOLUME_FADE_LAYER_COUNT];
	float VolumeFadeDirectivity[VOLUME_FADE_LAYER_COUNT];
	float VolumeFadeRatio[VOLUME_FADE_LAYER_COUNT];
	event::AnmScalar VolumeFadeRatioAnim[VOLUME_FADE_LAYER_COUNT];
	uint32 RimBloomId = 0;
	uint32 AfterImageStartId = 0;
	uint32 AfterImageEndId = 0;
	float AfterImageCaptureFrame = 0.0f;
	float AfterImageExistFrame = 0.0f;
	float AfterImageFadeOutFrame = 0.0f;
};

MM_NAMESPACE_END()
