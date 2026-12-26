#include "DrMdoLightData.h"

#include "DrLightManager.h"
#include "DrLightObjPoint.h"
#include "DrLightObjSpot.h"
#include "DrManager.h"
#include "DrMdoCtlNomBinary.h"
#include "DrMdoEtcParamData.h"
#include "DrMdoModelBinary.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoLightData::DrMdoLightData()
{
	Flags.Set(ml::DrMdoLightFlag_Disp);
}

ml::DrMdoLightData::~DrMdoLightData()
{
	Finalize();
}

void ml::DrMdoLightData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoLightData* BinLightData = mm::Mem::Offset<ml::bin::DrMdoLightData>(InBinModelData, InBinModelData->LightDataOffset);

	InBuilder.Reserve<ml::DrMdoLightData>();
	InBuilder.Reserve<ml::DrLightObj*>(BinLightData->LightCount);
}

ml::DrMdoLightData* ml::DrMdoLightData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData, const ml::bin::DrMdoCtlNomData* InBinControlData)
{
	const ml::bin::DrMdoCtlNomLightData* BinControlLightData = mm::Mem::Offset<ml::bin::DrMdoCtlNomLightData>(InBinControlData, InBinControlData->LightDataOffset);
	const ml::bin::DrMdoLightData* BinLightData = mm::Mem::Offset<ml::bin::DrMdoLightData>(InBinModelData, InBinModelData->LightDataOffset);

	ml::DrMdoLightData* LightData = InBuilder.Add<ml::DrMdoLightData>();

	LightData->BinControlLightData = BinControlLightData;
	LightData->BinLightData = BinLightData;
	LightData->LightCount = BinLightData->LightCount;
	LightData->LightObjs = InBuilder.AddMany<ml::DrLightObj*>(BinLightData->LightCount);

	return LightData;
}

void ml::DrMdoLightData::Initialize()
{
	if (Flags.Test(ml::DrMdoLightFlag_Initialized))
	{
		return;
	}

	Flags.Set(ml::DrMdoLightFlag_Initialized);

	ml::DrLightManager& LightManager = ml::DrManager::Get().GetLightManager();

	for (uint32 i = 0; i < LightCount; ++i)
	{
		const ml::bin::DrMdoCtlNomLight* BinControlLight = mm::Mem::Offset<ml::bin::DrMdoCtlNomLight>(BinControlLightData, BinControlLightData->LightsOffset, i);
		const DirectX::XMFLOAT4X4* BinMatrix = mm::Mem::Offset<DirectX::XMFLOAT4X4>(BinControlLightData, BinControlLightData->MatricesOffset, i);

		if (BinControlLight->Type == ml::bin::DrMdoCtlNomLightType_Point)
		{
			ml::DrLightObjPoint* LightObj = LightManager.CreateInstantPointLight();

			LightObj->SetColor(mm::Col3(BinControlLight->Color) * mm::Col3(BinControlLight->Intensity));
			LightObj->SetSpecular(BinControlLight->Specular);
			LightObj->SetFalloff(BinControlLight->Falloff);
			LightObj->SetFalloffStart(BinControlLight->FalloffStart);

			if (BinControlLight->Size != 0.0f)
			{
				LightObj->SetSize(BinControlLight->Size);
			}

			if (BinControlLight->Flags & ml::bin::DrMdoCtlNomLightFlag_Subtract)
			{
				LightObj->SetSubtract(true);
			}

			LightObj->SetMatrix(*BinMatrix);

			LightObjs[i] = LightObj;
		}
		else if (BinControlLight->Type == ml::bin::DrMdoCtlNomLightType_Spot)
		{
			ml::DrLightObjSpot* LightObj = LightManager.CreateInstantSpotLight();

			LightObj->SetColor(mm::Col3(BinControlLight->Color) * mm::Col3(BinControlLight->Intensity));
			LightObj->SetSpecular(BinControlLight->Specular);
			LightObj->SetAngle(BinControlLight->Angle);
			LightObj->SetInnerAngleRatio(BinControlLight->InnerAngleRatio);
			LightObj->SetFalloff(BinControlLight->Falloff);
			LightObj->SetFalloffStart(BinControlLight->FalloffStart);

			if (BinControlLight->Size != 0.0f)
			{
				LightObj->SetSize(BinControlLight->Size);
			}

			if (BinControlLight->Flags & ml::bin::DrMdoCtlNomLightFlag_Subtract)
			{
				LightObj->SetSubtract(true);
			}

			LightObj->SetMatrix(*BinMatrix);

			LightObjs[i] = LightObj;
		}
	}
}

void ml::DrMdoLightData::Finalize()
{
	ml::DrLightManager& LightManager = ml::DrManager::Get().GetLightManager();

	for (uint32 i = 0; i < LightCount; ++i)
	{
		if (LightObjs[i]->GetType() == ml::DrLightObjType_Point)
		{
			ml::DrLightObjPoint* LightObj = mm::BaseCast<ml::DrLightObjPoint>(LightObjs[i]);

			LightManager.ReleaseInstantPointLight(LightObj);
		}
		else if (LightObjs[i]->GetType() == ml::DrLightObjType_Spot)
		{
			ml::DrLightObjSpot* LightObj = mm::BaseCast<ml::DrLightObjSpot>(LightObjs[i]);

			LightManager.ReleaseInstantSpotLight(LightObj);
		}
	}

	LightObjs = nullptr;
	LightCount = 0;
}

void ml::DrMdoLightData::Update(const mm::Mat44* InNodeMatrices, const mm::Mat44& InWorldMatrix, ml::DrMdoEtcParamData* InEtcParamData, float InAlpha)
{
	if (InAlpha != 0.0f and Flags.Test(ml::DrMdoLightFlag_Disp))
	{
		for (uint32 i = 0; i < LightCount; ++i)
		{
			const ml::bin::DrMdoCtlNomLight* BinControlLight = mm::Mem::Offset<ml::bin::DrMdoCtlNomLight>(BinControlLightData, BinControlLightData->LightsOffset, i);
			const DirectX::XMFLOAT4X4* BinMatrix = mm::Mem::Offset<DirectX::XMFLOAT4X4>(BinControlLightData, BinControlLightData->MatricesOffset, i);
			const ml::bin::DrMdoLight* BinLight = mm::Mem::Offset<ml::bin::DrMdoLight>(BinLightData, BinLightData->LightsOffset, i);

			mm::Mat44 LightWorldMatrix = mm::Mat44::Mul(*BinMatrix, mm::Mat44::Mul(InNodeMatrices[BinLight->NodeIndex], InWorldMatrix));
			float Scale = mm::Mat44::Length(LightWorldMatrix);
			mm::Col3 Color = BinControlLight->Color;
			float Intensity = BinControlLight->Intensity;

			for (uint32 j = 0; j < BinLight->CallbackCount; ++j)
			{
				const ml::bin::DrMdoLightCallback* BinCallback = mm::Mem::Offset<ml::bin::DrMdoLightCallback>(BinLightData, BinLightData->CallbacksOffset, BinLight->FirstCallbackIndex + j);
				float Value = InEtcParamData->GetParamValue(BinCallback->EtcParamIndex);

				switch (BinCallback->Type)
				{
					case ml::bin::DrMdoLightCallbackType_Red:
						Color.R = Value;
						break;
					case ml::bin::DrMdoLightCallbackType_Green:
						Color.G = Value;
						break;
					case ml::bin::DrMdoLightCallbackType_Blue:
						Color.B = Value;
						break;
					case ml::bin::DrMdoLightCallbackType_Intensity:
						Intensity = Value;
						break;
				}
			}

			if (BinControlLight->Type == ml::bin::DrMdoCtlNomLightType_Point)
			{
				ml::DrLightObjPoint* LightObj = mm::BaseCast<ml::DrLightObjPoint>(LightObjs[i]);

				LightObj->SetMatrix(LightWorldMatrix);
				LightObj->SetFalloffStart(BinControlLight->FalloffStart * Scale);

				if (BinControlLight->Size != 0.0f)
				{
					LightObj->SetSize(BinControlLight->Size * Scale);
				}

				LightObj->SetColor(Color * mm::Col3(Intensity * InAlpha));
			}
			else if (BinControlLight->Type == ml::bin::DrMdoCtlNomLightType_Spot)
			{
				ml::DrLightObjSpot* LightObj = mm::BaseCast<ml::DrLightObjSpot>(LightObjs[i]);

				LightObj->SetMatrix(LightWorldMatrix);
				LightObj->SetFalloffStart(BinControlLight->FalloffStart * Scale);

				if (BinControlLight->Size != 0.0f)
				{
					LightObj->SetSize(BinControlLight->Size * Scale);
				}

				LightObj->SetColor(Color * mm::Col3(Intensity * InAlpha));
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < LightCount; ++i)
		{
			const ml::bin::DrMdoCtlNomLight* BinControlLight = mm::Mem::Offset<ml::bin::DrMdoCtlNomLight>(BinControlLightData, BinControlLightData->LightsOffset, i);

			if (BinControlLight->Type == ml::bin::DrMdoCtlNomLightType_Point)
			{
				ml::DrLightObjPoint* LightObj = mm::BaseCast<ml::DrLightObjPoint>(LightObjs[i]);

				LightObj->SetColor(mm::Col3::Black);
			}
			else if (BinControlLight->Type == ml::bin::DrMdoCtlNomLightType_Spot)
			{
				ml::DrLightObjSpot* LightObj = mm::BaseCast<ml::DrLightObjSpot>(LightObjs[i]);

				LightObj->SetColor(mm::Col3::Black);
			}
		}
	}
}

void ml::DrMdoLightData::SetDisp(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoLightFlag_Disp);
	}
	else
	{
		Flags.Clear(ml::DrMdoLightFlag_Disp);
	}
}
