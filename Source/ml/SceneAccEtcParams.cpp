#include "SceneAccEtcParams.h"

#include "DrMdoCtlNom.h"
#include "DrMdoEtcParamData.h"
#include "SceneObjModel.h"

ml::SceneAccEtcParams::SceneAccEtcParams(ml::SceneObjModel* InSceneObjModel)
{
	if (InSceneObjModel)
	{
		ml::DrMdoCtlObj* Model = InSceneObjModel->GetModel();

		if (Model->GetType() == ml::DrMdoCtlType_Nom)
		{
			EtcParamData = mm::BaseCast<ml::DrMdoCtlNom>(Model)->GetEtcParamData();
		}
	}
}

void ml::SceneAccEtcParams::SetVolumeFadeControl(bool bInEnable)
{
	if (EtcParamData)
	{
		EtcParamData->SetVolumeFadeControl(bInEnable);
	}
}

void ml::SceneAccEtcParams::ResetValue(uint32 InIndex, float InValue)
{
	if (EtcParamData)
	{
		if (InIndex < EtcParamData->GetParamCount())
		{
			EtcParamData->ResetParamValue(InIndex, InValue);
		}
	}
}

void ml::SceneAccEtcParams::SetValue(uint32 InIndex, float InValue)
{
	if (EtcParamData)
	{
		if (InIndex < EtcParamData->GetParamCount())
		{
			EtcParamData->SetParamValue(InIndex, InValue);
		}
	}
}

void ml::SceneAccEtcParams::SetValueOverride(uint32 InIndex, float InValue)
{
	if (EtcParamData)
	{
		if (InIndex < EtcParamData->GetParamCount())
		{
			EtcParamData->SetParamValueOverride(InIndex, InValue);
		}
	}
}

uint32 ml::SceneAccEtcParams::GetCount() const
{
	if (EtcParamData)
	{
		return EtcParamData->GetParamCount();
	}

	return 0;
}

int32 ml::SceneAccEtcParams::GetIndex(const char* InName)
{
	if (EtcParamData)
	{
		return EtcParamData->GetParamIndex(InName);
	}

	return -1;
}

const char* ml::SceneAccEtcParams::GetName(uint32 InIndex) const
{
	if (EtcParamData)
	{
		return EtcParamData->GetParamName(InIndex);
	}

	return "";
}

float ml::SceneAccEtcParams::GetValue(uint32 InIndex) const
{
	if (EtcParamData)
	{
		return EtcParamData->GetParamValue(InIndex);
	}

	return 0.0f;
}
