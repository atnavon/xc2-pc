#pragma once

#include "ml.h"

#include "SceneAccSeamEtcPart.h"

MM_NAMESPACE(ml)

class SceneAccSeamEtcParts : public mm::NoCopy
{
public:
	explicit SceneAccSeamEtcParts(ml::SceneObjModel* InSceneObjModel);
	uint32 GetPartCount() const;
	ml::SceneAccSeamEtcPart GetPart(uint32 InIndex) const;

private:
	ml::DrMdoSeamEtcPartData* EtcPartData = nullptr;
};

MM_NAMESPACE_END()
