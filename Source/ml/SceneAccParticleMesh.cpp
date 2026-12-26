#include "SceneAccParticleMesh.h"

#include "DrMdoCtlNom.h"
#include "SceneObjModel.h"

ml::SceneAccParticleMesh::SceneAccParticleMesh(ml::SceneObjModel* InSceneObjModel)
{
	ml::DrMdoCtlObj* Model = InSceneObjModel->GetModel();

	if (Model->GetType() == ml::DrMdoCtlType_Nom)
	{
		ParticleMesh = mm::BaseCast<ml::DrMdoCtlNom>(Model)->GetParticleMesh();
	}
}

void ml::SceneAccParticleMesh::SetActive(bool bInActive, uint32 InActiveParticleMax)
{
	if (not ParticleMesh)
	{
		return;
	}

	ParticleMesh->SetActive(bInActive, InActiveParticleMax);
}

void ml::SceneAccParticleMesh::SetParams(const ml::DrMdoParticleMeshParams& InParams)
{
	if (not ParticleMesh)
	{
		return;
	}

	ParticleMesh->SetParams(InParams);
}

bool ml::SceneAccParticleMesh::IsValid() const
{
	return ParticleMesh;
}

ml::DrMdoParticleMeshParams ml::SceneAccParticleMesh::GetParams() const
{
	if (not ParticleMesh)
	{
		return ml::DrMdoParticleMeshParams();
	}

	return ParticleMesh->GetParams();
}
