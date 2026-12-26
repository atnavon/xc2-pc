#include "SceneAccSeamParts.h"

#include "DrMdoCtlSeam.h"
#include "SceneObjModel.h"

ml::SceneAccSeamParts::SceneAccSeamParts(ml::SceneObjModel* InSceneObjModel)
{
	ml::DrMdoCtlObj* Model = InSceneObjModel->GetModel();

	if (Model->GetType() == ml::DrMdoCtlType_Seam)
	{
		InstPartData = mm::BaseCast<ml::DrMdoCtlSeam>(Model)->GetInstPartData();
	}
}

uint32 ml::SceneAccSeamParts::GetPartCount() const
{
	if (not InstPartData or not InstPartData->IsValid())
	{
		return 0;
	}

	return InstPartData->GetPartCount();
}

uint32 ml::SceneAccSeamParts::GetAnimatedPartCount() const
{
	if (not InstPartData or not InstPartData->IsValid())
	{
		return 0;
	}

	return InstPartData->GetAnimatedPartCount();
}

ml::SceneAccSeamPart ml::SceneAccSeamParts::GetPart(uint32 InIndex) const
{
	if (not InstPartData or not InstPartData->IsValid())
	{
		return ml::SceneAccSeamPart(nullptr);
	}

	return ml::SceneAccSeamPart(&InstPartData->GetPart(InIndex));
}
