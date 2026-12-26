#pragma once

#include "fw.h"

#include "IAnimAfterModifier.h"

#include "mm/Function.h"

MM_NAMESPACE(fw)

class AnimVolumeFadeModifier : public fw::IAnimAfterModifier
{
public:
	AnimVolumeFadeModifier();
	virtual ~AnimVolumeFadeModifier() override;
	virtual void IAnimAfterModifier_Apply() override;
	void Bind(fw::ModelObj* InModelObj);
	void Unbind();
	void SetCallback(const mm::Delegate<bool()>& InCallback);
	void SetFadeRatio(uint32 InMeshIndex, float InRatio);
	bool IsBound() const;

private:
	fw::ModelObj* ModelObj = nullptr;
	float FadeRatios[fw::VOLUME_FADE_MESH_MAX];
	uint32 EtcParamIndices[fw::VOLUME_FADE_MESH_MAX];
	mm::Delegate<bool()> Callback;
	bool bDirectControl = true;
};

MM_NAMESPACE_END()
