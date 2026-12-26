#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfMapEffect : public mm::NoCopy
{
public:
	GfMapEffect();
	~GfMapEffect();
	void Initialize(GfAssetHandle InAssetHandle, fw::ModelObj* InModelObj);
	void Finalize();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	void CreateEffect(fw::ModelObj* InModelObj);
	void DestroyEffect();
	fw::EffectPack* GetEffectPack() const;
	bool IsReady() const;

private:
	mm::Ref<fw::EffectPack> EffectPack;
	bool bReady = false;
};

MM_NAMESPACE_END()
