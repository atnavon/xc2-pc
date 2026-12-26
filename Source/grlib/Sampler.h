#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class Sampler : public mm::NoCopy
{
public:
	~Sampler();
	void Initialize(grlib::TextureAddress InAddressU, grlib::TextureAddress InAddressV, grlib::TextureAddress InAddressW, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter, uint32 InAnisotropy, float InLodBias);
	void Initialize(grlib::TextureAddress InAddress, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter);
	void InitializeBorder(grlib::BorderColor InBorderColor, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter);
	void InitializeBorder(const mm::Col4& InBorderColor, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter);
	void InitializeComparison(grlib::BorderColor InBorderColor, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter, grlib::ComparisonFunc InComparison);
	void Finalize();
	void BindSampler(uint32 InLocation) const;

private:
	uint32 DescriptorIndex = NO_INDEX;
	uint32 CustomBorderColorIndex = NO_INDEX;
};

MM_NAMESPACE_END()
