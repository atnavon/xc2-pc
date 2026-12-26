#include "SceneAccModel.h"

#include "DrMdoCtlNom.h"
#include "DrMdoCtlObj.h"
#include "SceneObjModel.h"

ml::SceneAccModel::SceneAccModel(ml::SceneObjModel* InSceneObjModel)
{
	if (not InSceneObjModel)
	{
		return;
	}

	Model = InSceneObjModel->GetModel();
}

void ml::SceneAccModel::SetAlpha(float InAlpha)
{
	if (not Model)
	{
		return;
	}

	Model->SetAlpha(InAlpha);
}

void ml::SceneAccModel::SetWorldMatrix(const mm::Mat44& InWorldMatrix)
{
	if (not Model)
	{
		return;
	}

	Model->SetWorldMatrix(InWorldMatrix);
}

void ml::SceneAccModel::SetCameraOverlapClipEnable(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetCameraOverlapClipEnable(bInEnable);
}

void ml::SceneAccModel::SetCameraOverlapFadeEnable(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetCameraOverlapFadeEnable(bInEnable);
}

void ml::SceneAccModel::SetGpuClip(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetGpuClip(bInEnable);
}

void ml::SceneAccModel::SetOcclusionQuery(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetOcclusionQuery(bInEnable);
}

void ml::SceneAccModel::SetDoubleBufferAlpha(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetDoubleBufferAlpha(bInEnable);
}

void ml::SceneAccModel::SetForceMidResTextures(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetForceMidResTextures(bInEnable);
}

void ml::SceneAccModel::SetForceHighResTextures(bool bInEnable)
{
	if (not Model)
	{
		return;
	}

	Model->SetForceHighResTextures(bInEnable);
}

void ml::SceneAccModel::CreateAfterImage(const ml::DrMdoAfterImageParams& InParams)
{
	if (not Model)
	{
		return;
	}

	if (Model->GetType() != ml::DrMdoCtlType_Nom)
	{
		return;
	}

	mm::BaseCast<ml::DrMdoCtlNom>(Model)->CreateAfterImage(InParams);
}

void ml::SceneAccModel::RemoveAfterImage()
{
	if (not Model)
	{
		return;
	}

	if (Model->GetType() != ml::DrMdoCtlType_Nom)
	{
		return;
	}

	mm::BaseCast<ml::DrMdoCtlNom>(Model)->RemoveAfterImage();
}

bool ml::SceneAccModel::IsSeam() const
{
	if (not Model)
	{
		return false;
	}

	return Model->GetType() == ml::DrMdoCtlType_Seam;
}

float ml::SceneAccModel::GetAlpha() const
{
	if (not Model)
	{
		return 0.0f;
	}

	return Model->GetAlpha();
}

const mm::Mat44& ml::SceneAccModel::GetWorldMatrix() const
{
	if (not Model)
	{
		return mm::Mat44::Identity;
	}

	return Model->GetWorldMatrix();
}

bool ml::SceneAccModel::IsCameraOverlapClip() const
{
	if (not Model)
	{
		return false;
	}

	return Model->IsCameraOverlapClip();
}

bool ml::SceneAccModel::IsCameraOverlapClipEnable() const
{
	if (not Model)
	{
		return false;
	}

	return Model->IsCameraOverlapClipEnable();
}

bool ml::SceneAccModel::IsCameraOverlapFadeEnable() const
{
	if (not Model)
	{
		return false;
	}

	return Model->IsCameraOverlapFadeEnable();
}
