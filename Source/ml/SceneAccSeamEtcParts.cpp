#include "SceneAccSeamEtcParts.h"

#include "DrMdoCtlSeam.h"
#include "SceneObjModel.h"

ml::SceneAccSeamEtcParts::SceneAccSeamEtcParts(ml::SceneObjModel* InSceneObjModel)
{
	ml::DrMdoCtlObj* Model = InSceneObjModel->GetModel();

	if (Model->GetType() == ml::DrMdoCtlType_Seam)
	{
		EtcPartData = mm::BaseCast<ml::DrMdoCtlSeam>(Model)->GetEtcPartData();
	}
}

uint32 ml::SceneAccSeamEtcParts::GetPartCount() const
{
	if (not EtcPartData)
	{
		return 0;
	}

	return EtcPartData->GetPartCount();
}

ml::SceneAccSeamEtcPart ml::SceneAccSeamEtcParts::GetPart(uint32 InIndex) const
{
	if (not EtcPartData)
	{
		return ml::SceneAccSeamEtcPart(nullptr);
	}

	return ml::SceneAccSeamEtcPart(&EtcPartData->GetPart(InIndex));
}
