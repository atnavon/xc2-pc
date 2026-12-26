#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccEtcParams : public mm::NoCopy
{
public:
	explicit SceneAccEtcParams(ml::SceneObjModel* InSceneObjModel);
	void SetVolumeFadeControl(bool bInEnable);
	void ResetValue(uint32 InIndex, float InValue);
	void SetValue(uint32 InIndex, float InValue);
	void SetValueOverride(uint32 InIndex, float InValue);
	uint32 GetCount() const;
	int32 GetIndex(const char* InName);
	const char* GetName(uint32 InIndex) const;
	float GetValue(uint32 InIndex) const;

private:
	ml::DrMdoEtcParamData* EtcParamData = nullptr;
};

MM_NAMESPACE_END()
