#pragma once

#include "grlib.h"

#include <Volk/volk.h>

MM_NAMESPACE(grlib)

uint32 GetPixelSize(grlib::Format InFormat);
uint32 GetBlockSize(grlib::Format InFormat);
bool IsDepthFormat(grlib::Format InFormat);
bool IsStencilFormat(grlib::Format InFormat);

VkPrimitiveTopology GetPrimitiveTopologyVk(grlib::PrimitiveType InPrimitiveType);
VkIndexType GetIndexTypeVk(grlib::IndexType InIndexType);
VkFormat GetFormatVk(grlib::Format InFormat);
VkFormat GetImageLoadFormatVk(grlib::Format InFormat);
VkSamplerAddressMode GetTextureAddressModeVk(grlib::TextureAddress InAddress);
VkFilter GetTextureMagFilterVk(grlib::TextureMagFilter InFilter);
VkFilter GetTextureMinFilterVk(grlib::TextureMinFilter InFilter);
VkSamplerMipmapMode GetTextureMipmapModeVk(grlib::TextureMinFilter InFilter);
float GetTextureMaxLodVk(grlib::TextureMinFilter InFilter);
VkBorderColor GetBorderColorVk(grlib::BorderColor InBorderColor);
VkCompareOp GetCompareOpVk(grlib::ComparisonFunc InFunc);
VkStencilOp GetStencilOpVk(grlib::StencilOp InOp);
VkCullModeFlags GetCullModeVk(grlib::CullMode InCullMode);
VkPolygonMode GetPolygonModeVk(grlib::PolygonMode InPolygonMode);
VkBlendFactor GetBlendFactorVk(grlib::BlendFactor InBlendFactor);
VkBlendOp GetBlendOpVk(grlib::BlendOp InBlendOp);
VkLogicOp GetLogicOpVk(grlib::LogicOp InLogicOp);
VkComponentSwizzle GetTextureSwizzleVk(grlib::TextureSwizzle InSwizzle);
VkImageUsageFlags GetImageUsageVk(grlib::TextureUsageFlags InUsageFlags);

MM_NAMESPACE_END()
