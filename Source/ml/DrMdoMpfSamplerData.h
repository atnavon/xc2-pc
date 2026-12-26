#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

enum DrMdoMpfSamplerType : uint8
{
	DrMdoMpfSamplerType_Color,
	DrMdoMpfSamplerType_Mask,
	DrMdoMpfSamplerType_Normal,
	DrMdoMpfSamplerType_COUNT,
};

class DrMdoMpfSamplerData : public mm::NoCopy
{
public:
	~DrMdoMpfSamplerData();
	void Initialize(const ml::bin::DrMdoMpfMaterial* InBinMaterial);
	void Finalize();
	grlib::Sampler* GetSampler(ml::DrMdoMpfSamplerType InType);

private:
	grlib::Sampler* Samplers[ml::DrMdoMpfSamplerType_COUNT] = {};
};

MM_NAMESPACE_END()
