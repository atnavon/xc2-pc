#include "SceneAccSeamEtcPart.h"

#include "DrMdoPosPart.h"
#include "DrMdoSeamEtcPart.h"

ml::SceneAccSeamEtcPart::SceneAccSeamEtcPart(ml::DrMdoSeamEtcPart* InPart)
{
	EtcPart = InPart;
}

uint32 ml::SceneAccSeamEtcPart::GetInstanceCount() const
{
	return EtcPart->GetInstanceCount();
}

const char* ml::SceneAccSeamEtcPart::GetName() const
{
	return EtcPart->GetName();
}

const char* ml::SceneAccSeamEtcPart::GetEffectName() const
{
	return EtcPart->GetEffectName();
}

float ml::SceneAccSeamEtcPart::GetRange() const
{
	return EtcPart->GetRange();
}

float ml::SceneAccSeamEtcPart::GetFadeInStart() const
{
	return EtcPart->GetFadeInStart();
}

float ml::SceneAccSeamEtcPart::GetFadeInEnd() const
{
	return EtcPart->GetFadeInEnd();
}

float ml::SceneAccSeamEtcPart::GetFadeOutStart() const
{
	return EtcPart->GetFadeOutStart();
}

float ml::SceneAccSeamEtcPart::GetFadeOutEnd() const
{
	return EtcPart->GetFadeOutEnd();
}

mm::Mat44 ml::SceneAccSeamEtcPart::GetMatrix(uint32 InInstanceIndex) const
{
	return EtcPart->GetMatrix(InInstanceIndex);
}

bool ml::SceneAccSeamEtcPart::IsDisp(uint32 InInstanceIndex) const
{
	return EtcPart->IsDisp(InInstanceIndex);
}
