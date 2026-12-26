#include "SceneAccRimBloom.h"

#include "DrMdoCtlObj.h"
#include "DrMdoRimBloomData.h"
#include "SceneObjModel.h"

ml::SceneAccRimBloom::SceneAccRimBloom(ml::SceneObjModel* InSceneObjModel)
{
	if (not InSceneObjModel)
	{
		return;
	}

	RimBloomData = InSceneObjModel->GetModel()->GetRimBloomData();
}

void ml::SceneAccRimBloom::SetColor(const mm::Col3& InColor)
{
	if (not RimBloomData)
	{
		return;
	}

	RimBloomData->SetColor(InColor);
}

void ml::SceneAccRimBloom::SetPower(float InPower)
{
	if (not RimBloomData)
	{
		return;
	}

	RimBloomData->SetPower(InPower);
}

void ml::SceneAccRimBloom::SetBlackRatio(float InRatio)
{
	if (not RimBloomData)
	{
		return;
	}

	RimBloomData->SetBlackRatio(InRatio);
}

void ml::SceneAccRimBloom::SetEmissive(float InEmissive)
{
	if (not RimBloomData)
	{
		return;
	}

	RimBloomData->SetEmissive(InEmissive);
}

bool ml::SceneAccRimBloom::IsValid() const
{
	return RimBloomData;
}

mm::Col3 ml::SceneAccRimBloom::GetColor() const
{
	if (not RimBloomData)
	{
		return mm::Col3::Black;
	}

	return RimBloomData->GetColor(true);
}

float ml::SceneAccRimBloom::GetPower() const
{
	if (not RimBloomData)
	{
		return 0.0f;
	}

	return RimBloomData->GetPower(true);
}

float ml::SceneAccRimBloom::GetBlackRatio() const
{
	if (not RimBloomData)
	{
		return 0.0f;
	}

	return RimBloomData->GetBlackRatio(true);
}

float ml::SceneAccRimBloom::GetEmissive() const
{
	if (not RimBloomData)
	{
		return 0.0f;
	}

	return RimBloomData->GetEmissive(true);
}
