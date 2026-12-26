#pragma once

#include "ml.h"

#include "DrMdoParticleMesh.h"

MM_NAMESPACE(ml)

class SceneAccParticleMesh : public mm::NoCopy
{
public:
	explicit SceneAccParticleMesh(ml::SceneObjModel* InSceneObjModel);
	void SetActive(bool bInActive, uint32 InActiveParticleMax);
	void SetParams(const ml::DrMdoParticleMeshParams& InParams);
	bool IsValid() const;
	ml::DrMdoParticleMeshParams GetParams() const;

private:
	ml::DrMdoParticleMesh* ParticleMesh = nullptr;
};

MM_NAMESPACE_END()
