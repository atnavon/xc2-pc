#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccModelParts : public mm::NoCopy
{
public:
	explicit SceneAccModelParts(ml::SceneObjModel* InSceneObjModel);
	uint32 GetCount() const;
	uint32 GetIndex(const char* InName) const;
	const char* GetName(uint32 InPartIndex) const;
	float GetAlpha(uint32 InPartIndex) const;
	void SetAlpha(uint32 InPartIndex, float InAlpha) const;

private:
	ml::DrMdoPartData* PartData = nullptr;
};

MM_NAMESPACE_END()
