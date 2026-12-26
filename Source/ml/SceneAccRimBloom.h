#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccRimBloom : public mm::NoCopy
{
public:
	explicit SceneAccRimBloom(ml::SceneObjModel* InSceneObjModel);
	void SetColor(const mm::Col3& InColor);
	void SetPower(float InPower);
	void SetBlackRatio(float InRatio);
	void SetEmissive(float InEmissive);
	bool IsValid() const;
	mm::Col3 GetColor() const;
	float GetPower() const;
	float GetBlackRatio() const;
	float GetEmissive() const;

private:
	ml::DrMdoRimBloomData* RimBloomData = nullptr;
};

MM_NAMESPACE_END()
