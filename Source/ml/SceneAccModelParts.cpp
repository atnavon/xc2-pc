#include "SceneAccModelParts.h"

#include "DrMdoCtlNom.h"
#include "DrMdoPart.h"
#include "DrMdoPartData.h"
#include "SceneObjModel.h"

ml::SceneAccModelParts::SceneAccModelParts(ml::SceneObjModel* InSceneObjModel)
{
	if (not InSceneObjModel)
	{
		return;
	}

	ml::DrMdoCtlObj* Model = InSceneObjModel->GetModel();

	if (Model->GetType() == ml::DrMdoCtlType_Nom)
	{
		PartData = mm::BaseCast<ml::DrMdoCtlNom>(Model)->GetPartData();
	}
}

uint32 ml::SceneAccModelParts::GetCount() const
{
	if (not PartData)
	{
		return 0;
	}

	return PartData->GetPartCount();
}

uint32 ml::SceneAccModelParts::GetIndex(const char* InName) const
{
	if (not PartData)
	{
		return NO_INDEX;
	}

	return PartData->GetPartIndex(InName);
}

const char* ml::SceneAccModelParts::GetName(uint32 InPartIndex) const
{
	if (not PartData)
	{
		return "";
	}

	return PartData->GetPart(InPartIndex).GetName();
}

float ml::SceneAccModelParts::GetAlpha(uint32 InPartIndex) const
{
	if (not PartData)
	{
		return 0.0f;
	}

	return PartData->GetPart(InPartIndex).GetAlpha(true);
}

void ml::SceneAccModelParts::SetAlpha(uint32 InPartIndex, float InAlpha) const
{
	if (not PartData)
	{
		return;
	}

	return PartData->GetPart(InPartIndex).SetAlpha(InAlpha);
}
