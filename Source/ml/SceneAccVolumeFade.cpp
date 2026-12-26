#include "SceneAccVolumeFade.h"

#include "DrMdoCtlObj.h"
#include "SceneObjModel.h"

ml::SceneAccVolumeFade::SceneAccVolumeFade(ml::SceneObjModel* InSceneObjModel)
{
	if (not InSceneObjModel)
	{
		return;
	}

	VolumeFadeData = InSceneObjModel->GetModel()->GetVolumeFadeData();
}

void ml::SceneAccVolumeFade::SetRatio(uint32 InMeshIndex, float InRatio)
{
	if (not VolumeFadeData)
	{
		return;
	}

	if (InMeshIndex != NO_INDEX)
	{
		if (InMeshIndex < VolumeFadeData->GetMeshCount())
		{
			VolumeFadeData->SetRatio(InMeshIndex, InRatio);
		}
	}
	else
	{
		for (uint32 i = 0; i < VolumeFadeData->GetMeshCount(); ++i)
		{
			VolumeFadeData->SetRatio(i, InRatio);
		}
	}
}

void ml::SceneAccVolumeFade::SetParams(uint32 InMeshIndex, const ml::DrMdoVolumeFadeParams& InParams)
{
	if (not VolumeFadeData)
	{
		return;
	}

	if (InMeshIndex != NO_INDEX)
	{
		if (InMeshIndex < VolumeFadeData->GetMeshCount())
		{
			VolumeFadeData->SetParams(InMeshIndex, InParams);
		}
	}
	else
	{
		for (uint32 i = 0; i < VolumeFadeData->GetMeshCount(); ++i)
		{
			VolumeFadeData->SetParams(i, InParams);
		}
	}
}

uint32 ml::SceneAccVolumeFade::GetMeshCount() const
{
	if (not VolumeFadeData)
	{
		return 0;
	}

	return VolumeFadeData->GetMeshCount();
}

float ml::SceneAccVolumeFade::GetRatio(uint32 InMeshIndex) const
{
	if (not VolumeFadeData)
	{
		return 0.0f;
	}

	if (InMeshIndex >= VolumeFadeData->GetMeshCount())
	{
		return 0.0f;
	}

	return VolumeFadeData->GetRatio(InMeshIndex, true);
}

ml::DrMdoVolumeFadeParams ml::SceneAccVolumeFade::GetParams(uint32 InMeshIndex) const
{
	if (not VolumeFadeData)
	{
		return ml::DrMdoVolumeFadeParams();
	}

	if (InMeshIndex >= VolumeFadeData->GetMeshCount())
	{
		return ml::DrMdoVolumeFadeParams();
	}

	return VolumeFadeData->GetParams(InMeshIndex, true);
}
