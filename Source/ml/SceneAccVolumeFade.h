#pragma once

#include "ml.h"

#include "DrMdoVolumeFadeData.h"

MM_NAMESPACE(ml)

class SceneAccVolumeFade : public mm::NoCopy
{
public:
	explicit SceneAccVolumeFade(ml::SceneObjModel* InSceneObjModel);
	void SetRatio(uint32 InMeshIndex, float InRatio);
	void SetParams(uint32 InMeshIndex, const ml::DrMdoVolumeFadeParams& InParams);
	uint32 GetMeshCount() const;
	float GetRatio(uint32 InMeshIndex) const;
	ml::DrMdoVolumeFadeParams GetParams(uint32 InMeshIndex) const;

private:
	ml::DrMdoVolumeFadeData* VolumeFadeData = nullptr;
};

MM_NAMESPACE_END()
