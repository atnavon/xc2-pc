#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoEtcParamDataFlag : uint8
{
	DrMdoEtcParamDataFlag_VolumeFade,
	DrMdoEtcParamDataFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoEtcParamDataFlag, DrMdoEtcParamDataFlags);

enum DrMdoEtcParamFlag : uint8
{
	DrMdoEtcParamFlag_PendingValueEven,
	DrMdoEtcParamFlag_PendingValueOdd,
	DrMdoEtcParamFlag_PendingValueOverrideEven,
	DrMdoEtcParamFlag_PendingValueOverrideOdd,
	DrMdoEtcParamFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoEtcParamFlag, DrMdoEtcParamFlags);

class DrMdoEtcParamData : public mm::NoCopy
{
public:
	DrMdoEtcParamData();
	~DrMdoEtcParamData();
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoEtcParamData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Update();
	void UpdateCallbacks(ml::DrMdoPartData* InPartData, ml::DrMdoVolumeFadeData* InVolumeFadeData);
	void Callback_PartDisp(const ml::DrMdoEtcParam& InParam, ml::DrMdoPart& InPart);
	void Callback_PartVolumeFade(const ml::DrMdoEtcParam& InParam, ml::DrMdoPart& InPart, ml::DrMdoVolumeFadeData* InVolumeFadeData);
	uint32 GetParamCount() const;
	int32 GetParamIndex(const char* InName) const;
	const char* GetParamName(uint32 InIndex) const;
	float GetParamValue(uint32 InIndex) const;
	void SetParamValue(uint32 InIndex, float InValue);
	void SetParamValueOverride(uint32 InIndex, float InValue);
	void ResetParamValue(uint32 InIndex, float InValue);
	void SetVolumeFadeControl(bool bInEnable);

private:
	const ml::bin::DrMdoEtcParamsData* BinParamsData = nullptr;
	const ml::bin::DrMdoEtcParam* BinParams = nullptr;
	ml::DrMdoEtcParam* Params = nullptr;
	uint32 ParamCount = 0;
	ml::DrMdoEtcParamDataFlags Flags;
};

struct DrMdoEtcParam
{
	ml::DrMdoEtcParamFlags Flags;
	float Value = 0;
	float PendingValue_Dbl[2] = {};
	float PendingValueOverride_Dbl[2] = {};
};

MM_NAMESPACE_END()
