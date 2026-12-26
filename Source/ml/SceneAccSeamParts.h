#pragma once

#include "ml.h"

#include "SceneAccSeamPart.h"

MM_NAMESPACE(ml)

class SceneAccSeamParts : public mm::NoCopy
{
public:
	explicit SceneAccSeamParts(ml::SceneObjModel* InSceneObjModel);
	uint32 GetPartCount() const;
	uint32 GetAnimatedPartCount() const;
	ml::SceneAccSeamPart GetPart(uint32 InIndex) const;

private:
	ml::DrMdoPosPartData* InstPartData = nullptr;
};

MM_NAMESPACE_END()
