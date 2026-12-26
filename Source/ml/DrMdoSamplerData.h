#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrMdoSamplerData : public mm::NoCopy
{
public:
	explicit DrMdoSamplerData(const void* InBinSamplerData, float InLodBias);
	~DrMdoSamplerData();
	uint32 AddRef();
	uint32 DecRef();
	void Initialize();
	void Finalize();
	void InitializeSamplers();
	void FinalizeSamplers();
	void SetLodBias(float InLodBias);
	const ml::bin::DrMdoMaterialSamplerData* GetBinSamplerData();
	grlib::Sampler* GetSampler(uint32 InIndex);

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrMdoSamplerData);
	const ml::bin::DrMdoMaterialSamplerData* BinSamplerData = nullptr;
	grlib::Sampler* Samplers = nullptr;
	uint32 RefCount = 1;
	uint32 SamplerCount = 0;
	float LodBias = 0.0f;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
