#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class SceneAccSeamEtcPart : public mm::NoCopy
{
public:
	explicit SceneAccSeamEtcPart(ml::DrMdoSeamEtcPart* InPart);
	uint32 GetInstanceCount() const;
	const char* GetName() const;
	const char* GetEffectName() const;
	float GetRange() const;
	float GetFadeInStart() const;
	float GetFadeInEnd() const;
	float GetFadeOutStart() const;
	float GetFadeOutEnd() const;
	mm::Mat44 GetMatrix(uint32 InInstanceIndex) const;
	bool IsDisp(uint32 InInstanceIndex) const;

private:
	ml::DrMdoSeamEtcPart* EtcPart = nullptr;
};

MM_NAMESPACE_END()
