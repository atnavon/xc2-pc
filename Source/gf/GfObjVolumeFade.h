#pragma once

#include "gf.h"

#include "GfObjCommon.h"

#include "ml/DrMdoVolumeFadeData.h"

MM_NAMESPACE(gf)

class GfObjVolumeFade : public mm::NoCopy
{
public:
	explicit GfObjVolumeFade(GfObjHandle InObjHandle, ml::SceneObjModel* InSceneObj);
	~GfObjVolumeFade();
	void SetEffectId(uint32 InEffectId);
	void SetFadeRatio(GfObjVolumeFadeType InType, uint32 InMeshIndex, float InRatio);
	void ApplyFadeRatio();
	float GetFadeRatio(GfObjVolumeFadeType InType, uint32 InMeshIndex);
	float GetFadeRatioForParts(uint32 InMeshIndex);

private:
	GfObjHandle ObjHandle;
	ml::SceneObjModel* SceneObj = nullptr;
	uint32 EffectId = 0;
	bool bFadeRatioDirty = true;
	float FadeRatioTable[GfObjVolumeFadeType_COUNT][fw::VOLUME_FADE_MESH_MAX];
	ml::DrMdoVolumeFadeParams ModelParams;
};

MM_NAMESPACE_END()
