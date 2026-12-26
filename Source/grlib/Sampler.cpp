#include "Sampler.h"

#include "Debug.h"
#include "Helpers.h"
#include "PipelineVk.h"

#include <Volk/volk.h>

grlib::Sampler::~Sampler()
{
	Finalize();
}

void grlib::Sampler::Initialize(grlib::TextureAddress InAddressU, grlib::TextureAddress InAddressV, grlib::TextureAddress InAddressW, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter, uint32 InAnisotropy, float InLodBias)
{
	VkSamplerCreateInfo SamplerCreateInfo = {};

	SamplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	SamplerCreateInfo.magFilter = grlib::GetTextureMagFilterVk(InMagFilter);
	SamplerCreateInfo.minFilter = grlib::GetTextureMinFilterVk(InMinFilter);
	SamplerCreateInfo.mipmapMode = grlib::GetTextureMipmapModeVk(InMinFilter);
	SamplerCreateInfo.addressModeU = grlib::GetTextureAddressModeVk(InAddressU);
	SamplerCreateInfo.addressModeV = grlib::GetTextureAddressModeVk(InAddressV);
	SamplerCreateInfo.addressModeW = grlib::GetTextureAddressModeVk(InAddressW);
	SamplerCreateInfo.mipLodBias = InLodBias;
	SamplerCreateInfo.anisotropyEnable = InAnisotropy > 1 ? VK_TRUE : VK_FALSE;
	SamplerCreateInfo.maxAnisotropy = InAnisotropy;
	SamplerCreateInfo.minLod = 0.0f;
	SamplerCreateInfo.maxLod = grlib::GetTextureMaxLodVk(InMinFilter);

	DescriptorIndex = grlib::PipelineVk::AllocSamplerDescriptor(SamplerCreateInfo);
}

void grlib::Sampler::Initialize(grlib::TextureAddress InAddress, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter)
{
	Initialize(InAddress, InAddress, InAddress, InMinFilter, InMagFilter, 1, 0.0f);
}

void grlib::Sampler::InitializeBorder(grlib::BorderColor InBorderColor, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter)
{
	VkSamplerCreateInfo SamplerCreateInfo = {};

	SamplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	SamplerCreateInfo.magFilter = grlib::GetTextureMagFilterVk(InMagFilter);
	SamplerCreateInfo.minFilter = grlib::GetTextureMinFilterVk(InMinFilter);
	SamplerCreateInfo.mipmapMode = grlib::GetTextureMipmapModeVk(InMinFilter);
	SamplerCreateInfo.addressModeU = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.addressModeV = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.addressModeW = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.mipLodBias = 0.0f;
	SamplerCreateInfo.minLod = 0.0f;
	SamplerCreateInfo.maxLod = grlib::GetTextureMaxLodVk(InMinFilter);
	SamplerCreateInfo.borderColor = grlib::GetBorderColorVk(InBorderColor);

	DescriptorIndex = grlib::PipelineVk::AllocSamplerDescriptor(SamplerCreateInfo);
}

void grlib::Sampler::InitializeBorder(const mm::Col4& InBorderColor, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter)
{
	VkSamplerCustomBorderColorCreateInfoEXT BorderColorCreateInfo = {};

	BorderColorCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_CREATE_INFO_EXT;
	BorderColorCreateInfo.customBorderColor.float32[0] = InBorderColor.R;
	BorderColorCreateInfo.customBorderColor.float32[1] = InBorderColor.G;
	BorderColorCreateInfo.customBorderColor.float32[2] = InBorderColor.B;
	BorderColorCreateInfo.customBorderColor.float32[3] = InBorderColor.A;

	vkRegisterCustomBorderColorEXT(grlib::PipelineVk::GetDevice(), &BorderColorCreateInfo, VK_FALSE, &CustomBorderColorIndex);

	VkSamplerCustomBorderColorIndexCreateInfoEXT BorderColorIndexCreateInfo = {};

	BorderColorIndexCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CUSTOM_BORDER_COLOR_INDEX_CREATE_INFO_EXT;
	BorderColorIndexCreateInfo.pNext = &BorderColorCreateInfo;
	BorderColorIndexCreateInfo.index = CustomBorderColorIndex;

	VkSamplerCreateInfo SamplerCreateInfo = {};

	SamplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	SamplerCreateInfo.pNext = &BorderColorIndexCreateInfo;
	SamplerCreateInfo.magFilter = grlib::GetTextureMagFilterVk(InMagFilter);
	SamplerCreateInfo.minFilter = grlib::GetTextureMinFilterVk(InMinFilter);
	SamplerCreateInfo.mipmapMode = grlib::GetTextureMipmapModeVk(InMinFilter);
	SamplerCreateInfo.addressModeU = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.addressModeV = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.addressModeW = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.mipLodBias = 0.0f;
	SamplerCreateInfo.minLod = 0.0f;
	SamplerCreateInfo.maxLod = grlib::GetTextureMaxLodVk(InMinFilter);
	SamplerCreateInfo.borderColor = VK_BORDER_COLOR_FLOAT_CUSTOM_EXT;

	DescriptorIndex = grlib::PipelineVk::AllocSamplerDescriptor(SamplerCreateInfo);
}

void grlib::Sampler::InitializeComparison(grlib::BorderColor InBorderColor, grlib::TextureMinFilter InMinFilter, grlib::TextureMagFilter InMagFilter, grlib::ComparisonFunc InComparison)
{
	VkSamplerCreateInfo SamplerCreateInfo = {};

	SamplerCreateInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	SamplerCreateInfo.magFilter = grlib::GetTextureMagFilterVk(InMagFilter);
	SamplerCreateInfo.minFilter = grlib::GetTextureMinFilterVk(InMinFilter);
	SamplerCreateInfo.mipmapMode = grlib::GetTextureMipmapModeVk(InMinFilter);
	SamplerCreateInfo.addressModeU = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.addressModeV = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.addressModeW = grlib::GetTextureAddressModeVk(grlib::TextureAddress_ClampToBorder);
	SamplerCreateInfo.mipLodBias = 0.0f;
	SamplerCreateInfo.compareEnable = VK_TRUE;
	SamplerCreateInfo.compareOp = grlib::GetCompareOpVk(InComparison);
	SamplerCreateInfo.minLod = 0.0f;
	SamplerCreateInfo.maxLod = grlib::GetTextureMaxLodVk(InMinFilter);
	SamplerCreateInfo.borderColor = grlib::GetBorderColorVk(InBorderColor);

	DescriptorIndex = grlib::PipelineVk::AllocSamplerDescriptor(SamplerCreateInfo);
}

void grlib::Sampler::Finalize()
{
	if (DescriptorIndex != NO_INDEX)
	{
		grlib::PipelineVk::FreeSamplerDescriptor(DescriptorIndex, CustomBorderColorIndex);

		DescriptorIndex = NO_INDEX;
		CustomBorderColorIndex = NO_INDEX;
	}
}

void grlib::Sampler::BindSampler(uint32 InLocation) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(DescriptorIndex != NO_INDEX);

	grlib::PipelineVk::SetSampler(InLocation, DescriptorIndex);
}
