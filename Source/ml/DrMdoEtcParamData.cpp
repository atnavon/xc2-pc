#include "DrMdoEtcParamData.h"

#include "DrMdoModelBinary.h"
#include "DrMdoPart.h"
#include "DrMdoPartData.h"
#include "DrMdoVolumeFadeData.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoEtcParamData::DrMdoEtcParamData()
{
	Flags.Set(ml::DrMdoEtcParamDataFlag_VolumeFade);
}

ml::DrMdoEtcParamData::~DrMdoEtcParamData()
{
}

void ml::DrMdoEtcParamData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoEtcParamsData* BinEtcParamsData = mm::Mem::Offset<ml::bin::DrMdoEtcParamsData>(InBinModelData, InBinModelData->EtcParamsDataOffset);

	InBuilder.Reserve<ml::DrMdoEtcParamData>();
	InBuilder.Reserve<ml::DrMdoEtcParam>(BinEtcParamsData->ParamCount);
}

ml::DrMdoEtcParamData* ml::DrMdoEtcParamData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoEtcParamsData* BinEtcParamsData = mm::Mem::Offset<ml::bin::DrMdoEtcParamsData>(InBinModelData, InBinModelData->EtcParamsDataOffset);
	const ml::bin::DrMdoEtcParam* BinEtcParams = mm::Mem::Offset<ml::bin::DrMdoEtcParam>(BinEtcParamsData, BinEtcParamsData->ParamsOffset);

	ml::DrMdoEtcParamData* EtcParamData = InBuilder.Add<ml::DrMdoEtcParamData>();

	EtcParamData->BinParamsData = BinEtcParamsData;
	EtcParamData->BinParams = BinEtcParams;
	EtcParamData->Params = InBuilder.AddMany<ml::DrMdoEtcParam>(BinEtcParamsData->ParamCount);
	EtcParamData->ParamCount = BinEtcParamsData->ParamCount;

	for (uint32 i = 0; i < BinEtcParamsData->ParamCount; ++i)
	{
		const float* BinValue = mm::Mem::Offset<float>(BinEtcParamsData, BinEtcParamsData->ValuesOffset, i);

		EtcParamData->ResetParamValue(i, *BinValue);
	}

	return EtcParamData;
}

void ml::DrMdoEtcParamData::Update()
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		ml::DrMdoEtcParam& Param = Params[i];

		if (Param.Flags.Test(ml::DrMdoEtcParamFlag_PendingValueEven + ml::DrDblPauseNow))
		{
			Param.Flags.Clear(ml::DrMdoEtcParamFlag_PendingValueEven + ml::DrDblPauseNow);
			Param.Value = Param.PendingValue_Dbl[ml::DrDblPauseNow];
		}

		if (Param.Flags.Test(ml::DrMdoEtcParamFlag_PendingValueOverrideEven + ml::DrDblPauseNow))
		{
			Param.Flags.Clear(ml::DrMdoEtcParamFlag_PendingValueOverrideEven + ml::DrDblPauseNow);
			Param.Value = Param.PendingValueOverride_Dbl[ml::DrDblPauseNow];
		}
	}
}

void ml::DrMdoEtcParamData::UpdateCallbacks(ml::DrMdoPartData* InPartData, ml::DrMdoVolumeFadeData* InVolumeFadeData)
{
	for (uint32 i = 0; i < BinParamsData->CallbackCount; ++i)
	{
		const ml::bin::DrMdoEtcParamCallback* BinCallback = mm::Mem::Offset<ml::bin::DrMdoEtcParamCallback>(BinParamsData, BinParamsData->CallbacksOffset, i);
		uint32 ParamIndex = i;

		if (BinParamsData->Flags & ml::bin::DrMdoEtcParamsDataFlag_CallbacksParamIndex)
		{
			ParamIndex = BinCallback->ParamIndex;
		}

		switch (BinCallback->Type)
		{
			case ml::bin::DrMdoEtcParamCallbackType_PartDisp:
				Callback_PartDisp(Params[ParamIndex], InPartData->GetPart(BinCallback->PartIndex));
				break;
			case ml::bin::DrMdoEtcParamCallbackType_PartVolumeFade:
				Callback_PartVolumeFade(Params[ParamIndex], InPartData->GetPart(BinCallback->PartIndex), InVolumeFadeData);
				break;
		}
	}
}

void ml::DrMdoEtcParamData::Callback_PartDisp(const ml::DrMdoEtcParam& InParam, ml::DrMdoPart& InPart)
{
	float Alpha = 0.0f;

	if (InParam.Value > 0.5f)
	{
		Alpha = 1.0f;
	}

	InPart.ResetAlpha(Alpha);
}

void ml::DrMdoEtcParamData::Callback_PartVolumeFade(const ml::DrMdoEtcParam& InParam, ml::DrMdoPart& InPart, ml::DrMdoVolumeFadeData* InVolumeFadeData)
{
	if (not Flags.Test(ml::DrMdoEtcParamDataFlag_VolumeFade))
	{
		return;
	}

	InVolumeFadeData->SetAnimAddRatio(InPart.GetVolumeFadeMeshIndex(), InParam.Value);
}

uint32 ml::DrMdoEtcParamData::GetParamCount() const
{
	return ParamCount;
}

int32 ml::DrMdoEtcParamData::GetParamIndex(const char* InName) const
{
	for (uint32 i = 0; i < ParamCount; ++i)
	{
		const char* BinName = mm::Mem::Offset<char>(BinParamsData, BinParams[i].NameOffset);

		if (mm::String::Equals(BinName, InName))
		{
			return i;
		}
	}

	return -1;
}

const char* ml::DrMdoEtcParamData::GetParamName(uint32 InIndex) const
{
	MM_ASSERT(InIndex < ParamCount);

	return mm::Mem::Offset<char>(BinParamsData, BinParams[InIndex].NameOffset);
}

float ml::DrMdoEtcParamData::GetParamValue(uint32 InIndex) const
{
	MM_ASSERT(InIndex < ParamCount);

	return Params[InIndex].Value;
}

void ml::DrMdoEtcParamData::SetParamValue(uint32 InIndex, float InValue)
{
	MM_ASSERT(InIndex < ParamCount);

	Params[InIndex].PendingValue_Dbl[ml::DrDblNext] = InValue;
	Params[InIndex].Flags.Set(ml::DrMdoEtcParamFlag_PendingValueEven + ml::DrDblNext);
}

void ml::DrMdoEtcParamData::SetParamValueOverride(uint32 InIndex, float InValue)
{
	MM_ASSERT(InIndex < ParamCount);

	Params[InIndex].PendingValueOverride_Dbl[ml::DrDblNext] = InValue;
	Params[InIndex].Flags.Set(ml::DrMdoEtcParamFlag_PendingValueOverrideEven + ml::DrDblNext);
}

void ml::DrMdoEtcParamData::ResetParamValue(uint32 InIndex, float InValue)
{
	MM_ASSERT(InIndex < ParamCount);

	Params[InIndex].Flags.Clear();
	Params[InIndex].PendingValue_Dbl[0] = InValue;
	Params[InIndex].PendingValue_Dbl[1] = InValue;
	Params[InIndex].PendingValueOverride_Dbl[0] = InValue;
	Params[InIndex].PendingValueOverride_Dbl[1] = InValue;
	Params[InIndex].Value = InValue;
}

void ml::DrMdoEtcParamData::SetVolumeFadeControl(bool bInEnable)
{
	Flags.Set(ml::DrMdoEtcParamDataFlag_VolumeFade, bInEnable);
}
