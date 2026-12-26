#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

struct GfVolumeFadeKeyFrame
{
	float Time;
	float Ratio;
};

class GfSmallComObjVolumeFade : public GfSmallCom
{
public:
	static GfSmallComHandle CreateBattleParts(GfObjHandle InObjHandle, float InDuration, float InRatio, uint32 InMeshIndex);
	static GfSmallComHandle CreateParts(GfObjHandle InObjHandle, uint32 InMeshIndex, GfObjVolumeFadeType InType, float InDuration, float InRatio);
	static GfSmallComHandle CreatePartsWithSingle(GfObjHandle InObjHandle, uint32 InMeshIndex, GfObjVolumeFadeType InType, float InDuration, float InRatio);
	static float CreateDead(GfObjHandle InObjHandle, GfAttribute InAttribute);

	explicit GfSmallComObjVolumeFade(GfObjHandle InObjHandle, uint32 InMeshIndex, GfObjVolumeFadeType InType, uint32 InEffectId, bool bInKeyFrame, bool bInSinglePart, float InDuration, float InRatio);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual GfObjHandle GetObjHandle() const override;
	bool UpdateFade(const fw::UpdateInfo& InUpdateInfo);
	void ApplyPartsRatio(GfObjVolumeFade* InObjVolumeFade, float InRatio);
	bool CalcKeyFrameRatio(float& OutRatio, float InTime) const;

private:
	GfObjHandle ObjHandle;
	float Duration = 0.0f;
	float Elapsed = 0.0f;
	float StartRatio = 0.0f;
	float EndRatio = 0.0f;
	uint32 MeshIndex = NO_INDEX;
	GfObjVolumeFadeType FadeType = {};
	uint32 EffectId;
	bool bSinglePart = false;
	mm::InlineVector<GfVolumeFadeKeyFrame, fw::VOLUME_FADE_KEY_FRAME_MAX> KeyFrames;
};

MM_NAMESPACE_END()
