#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoMorphParamsData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoMorphParamsData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Update(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray, ml::DrMdoEtcParamData* InEtcParamData);
	void UpdateParams(ml::DrMdoEtcParamData* InEtcParamData);
	void CommitParams();
	ml::DrMdoMorphState CheckState();
	void BlendDefault(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray);
	void BlendOld(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray);
	void Blend(ml::DrMdoGeometryData* InGeometryData, grlib::BufferArray1* InMorphBufferArray);
	void SetParamValue(uint32 InIndex, float InValue);
	uint32 GetParamCount() const;
	float GetParamValue(uint32 InIndex) const;

private:
	ml::DrMdoMorphParam* Params = nullptr;
	uint32 ParamCount = 0;
	bool bBlended = false;
	bool bBlendOld = false;
};

struct DrMdoMorphParam
{
	const char* Name = nullptr;
	const char* EtcParamName = nullptr;
	const ml::bin::DrMdoMorphParam* BinParam = nullptr;
	float PendingValue = 0;
	float CommittedValue = 0;
};

enum DrMdoMorphState : uint32
{
	DrMdoMorphState_Unchanged,
	DrMdoMorphState_Reset,
	DrMdoMorphState_Blend,
};

MM_NAMESPACE_END()
