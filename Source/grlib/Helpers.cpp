#include "Helpers.h"

uint32 grlib::GetPixelSize(grlib::Format InFormat)
{
	switch (InFormat)
	{
		case grlib::Format_R8:
			return 1;
		case grlib::Format_R8SN:
			return 1;
		case grlib::Format_R8UI:
			return 1;
		case grlib::Format_R8I:
			return 1;
		case grlib::Format_R16F:
			return 2;
		case grlib::Format_R16:
			return 2;
		case grlib::Format_R16SN:
			return 2;
		case grlib::Format_R16UI:
			return 2;
		case grlib::Format_R16I:
			return 2;
		case grlib::Format_R32F:
			return 4;
		case grlib::Format_R32UI:
			return 4;
		case grlib::Format_R32I:
			return 4;
		case grlib::Format_RG8:
			return 2;
		case grlib::Format_RG8SN:
			return 2;
		case grlib::Format_RG8UI:
			return 2;
		case grlib::Format_RG8I:
			return 2;
		case grlib::Format_RG16F:
			return 4;
		case grlib::Format_RG16:
			return 4;
		case grlib::Format_RG16SN:
			return 4;
		case grlib::Format_RG16UI:
			return 4;
		case grlib::Format_RG16I:
			return 4;
		case grlib::Format_RG32F:
			return 8;
		case grlib::Format_RG32UI:
			return 8;
		case grlib::Format_RG32I:
			return 8;
		case grlib::Format_RGB8:
			return 3;
		case grlib::Format_RGB8SN:
			return 3;
		case grlib::Format_RGB8UI:
			return 3;
		case grlib::Format_RGB8I:
			return 3;
		case grlib::Format_RGB16F:
			return 6;
		case grlib::Format_RGB16:
			return 6;
		case grlib::Format_RGB16SN:
			return 6;
		case grlib::Format_RGB16UI:
			return 6;
		case grlib::Format_RGB16I:
			return 6;
		case grlib::Format_RGB32F:
			return 12;
		case grlib::Format_RGB32UI:
			return 12;
		case grlib::Format_RGB32I:
			return 12;
		case grlib::Format_RGBA8:
			return 4;
		case grlib::Format_RGBA8SN:
			return 4;
		case grlib::Format_RGBA8UI:
			return 4;
		case grlib::Format_RGBA8I:
			return 4;
		case grlib::Format_RGBA16F:
			return 8;
		case grlib::Format_RGBA16:
			return 8;
		case grlib::Format_RGBA16SN:
			return 8;
		case grlib::Format_RGBA16UI:
			return 8;
		case grlib::Format_RGBA16I:
			return 8;
		case grlib::Format_RGBA32F:
			return 16;
		case grlib::Format_RGBA32UI:
			return 16;
		case grlib::Format_RGBA32I:
			return 16;
		case grlib::Format_STENCIL8:
			return 1;
		case grlib::Format_DEPTH16:
			return 2;
		case grlib::Format_DEPTH24:
			return 3;
		case grlib::Format_DEPTH32F:
			return 4;
		case grlib::Format_DEPTH24_STENCIL8:
			return 4;
		case grlib::Format_DEPTH32F_STENCIL8:
			return 5;
		case grlib::Format_RGBA4:
			return 2;
		case grlib::Format_RGB5:
			return 2;
		case grlib::Format_RGB5A1:
			return 2;
		case grlib::Format_RGB565:
			return 2;
		case grlib::Format_RGB10A2:
			return 4;
		case grlib::Format_RGB10A2UI:
			return 4;
		case grlib::Format_R11G11B10F:
			return 4;
		case grlib::Format_RGB_DXT1:
			return 8;
		case grlib::Format_RGBA_DXT1:
			return 8;
		case grlib::Format_RGBA_DXT3:
			return 16;
		case grlib::Format_RGBA_DXT5:
			return 16;
		case grlib::Format_RGTC1_UNORM:
			return 8;
		case grlib::Format_RGTC1_SNORM:
			return 8;
		case grlib::Format_RGTC2_UNORM:
			return 16;
		case grlib::Format_RGTC2_SNORM:
			return 16;
		case grlib::Format_BPTC_UNORM:
			return 16;
		case grlib::Format_BPTC_UNORM_SRGB:
			return 16;
		case grlib::Format_BPTC_SFLOAT:
			return 16;
		case grlib::Format_BPTC_UFLOAT:
			return 16;
		case grlib::Format_RGBX8:
			return 4;
	}

	return 0;
}

uint32 grlib::GetBlockSize(grlib::Format InFormat)
{
	switch (InFormat)
	{
		case grlib::Format_RGB_DXT1:
			return 4;
		case grlib::Format_RGBA_DXT1:
			return 4;
		case grlib::Format_RGBA_DXT3:
			return 4;
		case grlib::Format_RGBA_DXT5:
			return 4;
		case grlib::Format_RGTC1_UNORM:
			return 4;
		case grlib::Format_RGTC1_SNORM:
			return 4;
		case grlib::Format_RGTC2_UNORM:
			return 4;
		case grlib::Format_RGTC2_SNORM:
			return 4;
		case grlib::Format_BPTC_UNORM:
			return 4;
		case grlib::Format_BPTC_UNORM_SRGB:
			return 4;
		case grlib::Format_BPTC_SFLOAT:
			return 4;
		case grlib::Format_BPTC_UFLOAT:
			return 4;
	}

	return 1;
}

bool grlib::IsDepthFormat(grlib::Format InFormat)
{
	switch (InFormat)
	{
		case grlib::Format_DEPTH16:
		case grlib::Format_DEPTH24:
		case grlib::Format_DEPTH32F:
		case grlib::Format_DEPTH24_STENCIL8:
		case grlib::Format_DEPTH32F_STENCIL8:
			return true;
	}

	return false;
}

bool grlib::IsStencilFormat(grlib::Format InFormat)
{
	switch (InFormat)
	{
		case grlib::Format_STENCIL8:
		case grlib::Format_DEPTH24_STENCIL8:
		case grlib::Format_DEPTH32F_STENCIL8:
			return true;
	}

	return false;
}

VkPrimitiveTopology grlib::GetPrimitiveTopologyVk(grlib::PrimitiveType InPrimitiveType)
{
	switch (InPrimitiveType)
	{
		case grlib::PrimitiveType_TriangleList:
			return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		case grlib::PrimitiveType_TriangleStrip:
			return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
		case grlib::PrimitiveType_TriangleFan:
			return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
		case grlib::PrimitiveType_PointList:
			return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
		case grlib::PrimitiveType_LineList:
			return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
		case grlib::PrimitiveType_LineStrip:
			return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
		default:
			MM_ASSERT(false);
	}

	return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
}

VkIndexType grlib::GetIndexTypeVk(grlib::IndexType InIndexType)
{
	switch (InIndexType)
	{
		case grlib::IndexType_Int8:
			return VK_INDEX_TYPE_UINT8;
		case grlib::IndexType_Int16:
			return VK_INDEX_TYPE_UINT16;
		case grlib::IndexType_Int32:
			return VK_INDEX_TYPE_UINT32;
		default:
			MM_ASSERT(false);
	}

	return VK_INDEX_TYPE_UINT16;
}

VkFormat grlib::GetFormatVk(grlib::Format InFormat)
{
	switch (InFormat)
	{
		case grlib::Format_R8:
			return VK_FORMAT_R8_UNORM;
		case grlib::Format_R8SN:
			return VK_FORMAT_R8_SNORM;
		case grlib::Format_R8UI:
			return VK_FORMAT_R8_UINT;
		case grlib::Format_R8I:
			return VK_FORMAT_R8_SINT;
		case grlib::Format_R16F:
			return VK_FORMAT_R16_SFLOAT;
		case grlib::Format_R16:
			return VK_FORMAT_R16_UNORM;
		case grlib::Format_R16SN:
			return VK_FORMAT_R16_SNORM;
		case grlib::Format_R16UI:
			return VK_FORMAT_R16_UINT;
		case grlib::Format_R16I:
			return VK_FORMAT_R16_SINT;
		case grlib::Format_R32F:
			return VK_FORMAT_R32_SFLOAT;
		case grlib::Format_R32UI:
			return VK_FORMAT_R32_UINT;
		case grlib::Format_R32I:
			return VK_FORMAT_R32_SINT;
		case grlib::Format_RG8:
			return VK_FORMAT_R8G8_UNORM;
		case grlib::Format_RG8SN:
			return VK_FORMAT_R8G8_SNORM;
		case grlib::Format_RG8UI:
			return VK_FORMAT_R8G8_UINT;
		case grlib::Format_RG8I:
			return VK_FORMAT_R8G8_SINT;
		case grlib::Format_RG16F:
			return VK_FORMAT_R16G16_SFLOAT;
		case grlib::Format_RG16:
			return VK_FORMAT_R16G16_UNORM;
		case grlib::Format_RG16SN:
			return VK_FORMAT_R16G16_SNORM;
		case grlib::Format_RG16UI:
			return VK_FORMAT_R16G16_UINT;
		case grlib::Format_RG16I:
			return VK_FORMAT_R16G16_SINT;
		case grlib::Format_RG32F:
			return VK_FORMAT_R32G32_SFLOAT;
		case grlib::Format_RG32UI:
			return VK_FORMAT_R32G32_UINT;
		case grlib::Format_RG32I:
			return VK_FORMAT_R32G32_SINT;
		case grlib::Format_RGB8:
			return VK_FORMAT_R8G8B8_UNORM;
		case grlib::Format_RGB8SN:
			return VK_FORMAT_R8G8B8_SNORM;
		case grlib::Format_RGB8UI:
			return VK_FORMAT_R8G8B8_UINT;
		case grlib::Format_RGB8I:
			return VK_FORMAT_R8G8B8_SINT;
		case grlib::Format_RGB16F:
			return VK_FORMAT_R16G16B16_SFLOAT;
		case grlib::Format_RGB16:
			return VK_FORMAT_R16G16B16_UNORM;
		case grlib::Format_RGB16SN:
			return VK_FORMAT_R16G16B16_SNORM;
		case grlib::Format_RGB16UI:
			return VK_FORMAT_R16G16B16_UINT;
		case grlib::Format_RGB16I:
			return VK_FORMAT_R16G16B16_SINT;
		case grlib::Format_RGB32F:
			return VK_FORMAT_R32G32B32_SFLOAT;
		case grlib::Format_RGB32UI:
			return VK_FORMAT_R32G32B32_UINT;
		case grlib::Format_RGB32I:
			return VK_FORMAT_R32G32B32_SINT;
		case grlib::Format_RGBA8:
			return VK_FORMAT_R8G8B8A8_UNORM;
		case grlib::Format_RGBA8SN:
			return VK_FORMAT_R8G8B8A8_SNORM;
		case grlib::Format_RGBA8UI:
			return VK_FORMAT_R8G8B8A8_UINT;
		case grlib::Format_RGBA8I:
			return VK_FORMAT_R8G8B8A8_SINT;
		case grlib::Format_RGBA16F:
			return VK_FORMAT_R16G16B16A16_SFLOAT;
		case grlib::Format_RGBA16:
			return VK_FORMAT_R16G16B16A16_UNORM;
		case grlib::Format_RGBA16SN:
			return VK_FORMAT_R16G16B16A16_SNORM;
		case grlib::Format_RGBA16UI:
			return VK_FORMAT_R16G16B16A16_UINT;
		case grlib::Format_RGBA16I:
			return VK_FORMAT_R16G16B16A16_SINT;
		case grlib::Format_RGBA32F:
			return VK_FORMAT_R32G32B32A32_SFLOAT;
		case grlib::Format_RGBA32UI:
			return VK_FORMAT_R32G32B32A32_UINT;
		case grlib::Format_RGBA32I:
			return VK_FORMAT_R32G32B32A32_SINT;
		case grlib::Format_STENCIL8:
			return VK_FORMAT_S8_UINT;
		case grlib::Format_DEPTH16:
			return VK_FORMAT_D16_UNORM;
		case grlib::Format_DEPTH24:
			return VK_FORMAT_X8_D24_UNORM_PACK32;
		case grlib::Format_DEPTH32F:
			return VK_FORMAT_D32_SFLOAT;
		case grlib::Format_DEPTH24_STENCIL8:
			return VK_FORMAT_D24_UNORM_S8_UINT;
		case grlib::Format_DEPTH32F_STENCIL8:
			return VK_FORMAT_D32_SFLOAT_S8_UINT;
		case grlib::Format_RGBA4:
			return VK_FORMAT_R4G4B4A4_UNORM_PACK16;
		case grlib::Format_RGB5:
			return VK_FORMAT_R5G5B5A1_UNORM_PACK16;
		case grlib::Format_RGB5A1:
			return VK_FORMAT_R5G5B5A1_UNORM_PACK16;
		case grlib::Format_RGB565:
			return VK_FORMAT_R5G6B5_UNORM_PACK16;
		case grlib::Format_RGB10A2:
			return VK_FORMAT_A2B10G10R10_UNORM_PACK32;
		case grlib::Format_RGB10A2UI:
			return VK_FORMAT_A2B10G10R10_UINT_PACK32;
		case grlib::Format_R11G11B10F:
			return VK_FORMAT_B10G11R11_UFLOAT_PACK32;
		case grlib::Format_RGB_DXT1:
			return VK_FORMAT_BC1_RGB_UNORM_BLOCK;
		case grlib::Format_RGBA_DXT1:
			return VK_FORMAT_BC1_RGBA_UNORM_BLOCK;
		case grlib::Format_RGBA_DXT3:
			return VK_FORMAT_BC2_UNORM_BLOCK;
		case grlib::Format_RGBA_DXT5:
			return VK_FORMAT_BC3_UNORM_BLOCK;
		case grlib::Format_RGTC1_UNORM:
			return VK_FORMAT_BC4_UNORM_BLOCK;
		case grlib::Format_RGTC1_SNORM:
			return VK_FORMAT_BC4_SNORM_BLOCK;
		case grlib::Format_RGTC2_UNORM:
			return VK_FORMAT_BC5_UNORM_BLOCK;
		case grlib::Format_RGTC2_SNORM:
			return VK_FORMAT_BC5_SNORM_BLOCK;
		case grlib::Format_BPTC_UNORM:
			return VK_FORMAT_BC7_UNORM_BLOCK;
		case grlib::Format_BPTC_UNORM_SRGB:
			return VK_FORMAT_BC7_SRGB_BLOCK;
		case grlib::Format_BPTC_SFLOAT:
			return VK_FORMAT_BC6H_SFLOAT_BLOCK;
		case grlib::Format_BPTC_UFLOAT:
			return VK_FORMAT_BC6H_UFLOAT_BLOCK;
		case grlib::Format_RGBX8:
			return VK_FORMAT_R8G8B8A8_UNORM;
	}

	return VK_FORMAT_UNDEFINED;
}

VkFormat grlib::GetImageLoadFormatVk(grlib::Format InFormat)
{
	switch (InFormat)
	{
		case grlib::Format_R8:
		case grlib::Format_R8SN:
		case grlib::Format_R8UI:
		case grlib::Format_R8I:
			return VK_FORMAT_R8_UINT;
		case grlib::Format_R16F:
		case grlib::Format_R16:
		case grlib::Format_R16SN:
		case grlib::Format_R16UI:
		case grlib::Format_R16I:
			return VK_FORMAT_R16_UINT;
		case grlib::Format_R32F:
		case grlib::Format_R32UI:
		case grlib::Format_R32I:
			return VK_FORMAT_R32_UINT;
		case grlib::Format_RG8:
		case grlib::Format_RG8SN:
		case grlib::Format_RG8UI:
		case grlib::Format_RG8I:
			return VK_FORMAT_R16_UINT;
		case grlib::Format_RG16F:
		case grlib::Format_RG16:
		case grlib::Format_RG16SN:
		case grlib::Format_RG16UI:
		case grlib::Format_RG16I:
			return VK_FORMAT_R32_UINT;
		case grlib::Format_RGB16F:
		case grlib::Format_RGB16:
		case grlib::Format_RGB16SN:
		case grlib::Format_RGB16UI:
		case grlib::Format_RGB16I:
			return VK_FORMAT_R32G32_UINT;
		case grlib::Format_RGB32F:
		case grlib::Format_RGB32UI:
		case grlib::Format_RGB32I:
			return VK_FORMAT_R32G32B32A32_UINT;
		case grlib::Format_RGBA8:
		case grlib::Format_RGBA8SN:
		case grlib::Format_RGBA8UI:
		case grlib::Format_RGBA8I:
			return VK_FORMAT_R32_UINT;
		case grlib::Format_RGBA16F:
		case grlib::Format_RGBA16:
		case grlib::Format_RGBA16SN:
		case grlib::Format_RGBA16UI:
		case grlib::Format_RGBA16I:
			return VK_FORMAT_R32G32_UINT;
		case grlib::Format_RGBA32F:
		case grlib::Format_RGBA32UI:
		case grlib::Format_RGBA32I:
			return VK_FORMAT_R32G32B32A32_UINT;
		case grlib::Format_RGBA4:
		case grlib::Format_RGB5:
		case grlib::Format_RGB5A1:
		case grlib::Format_RGB565:
			return VK_FORMAT_R16_UINT;
		case grlib::Format_RGB10A2:
		case grlib::Format_RGB10A2UI:
		case grlib::Format_R11G11B10F:
			return VK_FORMAT_R32_UINT;
		case grlib::Format_RGBX8:
			return VK_FORMAT_R32_UINT;
		default:
			MM_ASSERT(false);
	}

	return VK_FORMAT_UNDEFINED;
}

VkSamplerAddressMode grlib::GetTextureAddressModeVk(grlib::TextureAddress InAddress)
{
	switch (InAddress)
	{
		case grlib::TextureAddress_Repeat:
			return VK_SAMPLER_ADDRESS_MODE_REPEAT;
		case grlib::TextureAddress_MirrorRepeat:
			return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
		case grlib::TextureAddress_ClampToEdge:
			return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
		case grlib::TextureAddress_MirrorClampToEdge:
			return VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
		case grlib::TextureAddress_ClampToBorder:
			return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
		default:
			MM_ASSERT(false);
	}

	return VK_SAMPLER_ADDRESS_MODE_REPEAT;
}

VkFilter grlib::GetTextureMagFilterVk(grlib::TextureMagFilter InFilter)
{
	switch (InFilter)
	{
		case grlib::TextureMagFilter_Point:
			return VK_FILTER_NEAREST;
		case grlib::TextureMagFilter_Linear:
			return VK_FILTER_LINEAR;
		default:
			MM_ASSERT(false);
	}

	return VK_FILTER_NEAREST;
}

VkFilter grlib::GetTextureMinFilterVk(grlib::TextureMinFilter InFilter)
{
	switch (InFilter)
	{
		case grlib::TextureMinFilter_Point:
			return VK_FILTER_NEAREST;
		case grlib::TextureMinFilter_Linear:
			return VK_FILTER_LINEAR;
		case grlib::TextureMinFilter_Point_MipPoint:
			return VK_FILTER_NEAREST;
		case grlib::TextureMinFilter_Linear_MipPoint:
			return VK_FILTER_LINEAR;
		case grlib::TextureMinFilter_Point_MipLinear:
			return VK_FILTER_NEAREST;
		case grlib::TextureMinFilter_Linear_MipLinear:
			return VK_FILTER_LINEAR;
		default:
			MM_ASSERT(false);
	}

	return VK_FILTER_NEAREST;
}

VkSamplerMipmapMode grlib::GetTextureMipmapModeVk(grlib::TextureMinFilter InFilter)
{
	switch (InFilter)
	{
		case grlib::TextureMinFilter_Point:
			return VK_SAMPLER_MIPMAP_MODE_NEAREST;
		case grlib::TextureMinFilter_Linear:
			return VK_SAMPLER_MIPMAP_MODE_NEAREST;
		case grlib::TextureMinFilter_Point_MipPoint:
			return VK_SAMPLER_MIPMAP_MODE_NEAREST;
		case grlib::TextureMinFilter_Linear_MipPoint:
			return VK_SAMPLER_MIPMAP_MODE_NEAREST;
		case grlib::TextureMinFilter_Point_MipLinear:
			return VK_SAMPLER_MIPMAP_MODE_LINEAR;
		case grlib::TextureMinFilter_Linear_MipLinear:
			return VK_SAMPLER_MIPMAP_MODE_LINEAR;
		default:
			MM_ASSERT(false);
	}

	return VK_SAMPLER_MIPMAP_MODE_NEAREST;
}

float grlib::GetTextureMaxLodVk(grlib::TextureMinFilter InFilter)
{
	switch (InFilter)
	{
		case grlib::TextureMinFilter_Point:
		case grlib::TextureMinFilter_Linear:
			return 0.25f;
		case grlib::TextureMinFilter_Point_MipPoint:
		case grlib::TextureMinFilter_Linear_MipPoint:
		case grlib::TextureMinFilter_Point_MipLinear:
		case grlib::TextureMinFilter_Linear_MipLinear:
			return 15.999f;
		default:
			MM_ASSERT(false);
	}

	return 0.0f;
}

VkBorderColor grlib::GetBorderColorVk(grlib::BorderColor InBorderColor)
{
	switch (InBorderColor)
	{
		case grlib::BorderColor_White:
			return VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;
		case grlib::BorderColor_Black:
			return VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK;
		case grlib::BorderColor_Transparent:
			return VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
		default:
			MM_ASSERT(false);
	}

	return VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
}

VkCompareOp grlib::GetCompareOpVk(grlib::ComparisonFunc InFunc)
{
	switch (InFunc)
	{
		case grlib::ComparisonFunc_Never:
			return VK_COMPARE_OP_NEVER;
		case grlib::ComparisonFunc_Less:
			return VK_COMPARE_OP_LESS;
		case grlib::ComparisonFunc_Equal:
			return VK_COMPARE_OP_EQUAL;
		case grlib::ComparisonFunc_LessEqual:
			return VK_COMPARE_OP_LESS_OR_EQUAL;
		case grlib::ComparisonFunc_Greater:
			return VK_COMPARE_OP_GREATER;
		case grlib::ComparisonFunc_NotEqual:
			return VK_COMPARE_OP_NOT_EQUAL;
		case grlib::ComparisonFunc_GreaterEqual:
			return VK_COMPARE_OP_GREATER_OR_EQUAL;
		case grlib::ComparisonFunc_Always:
			return VK_COMPARE_OP_ALWAYS;
		default:
			MM_ASSERT(false);
	}

	return VK_COMPARE_OP_NEVER;
}

VkStencilOp grlib::GetStencilOpVk(grlib::StencilOp InOp)
{
	switch (InOp)
	{
		case grlib::StencilOp_Keep:
			return VK_STENCIL_OP_KEEP;
		case grlib::StencilOp_Zero:
			return VK_STENCIL_OP_ZERO;
		case grlib::StencilOp_Replace:
			return VK_STENCIL_OP_REPLACE;
		case grlib::StencilOp_Increment:
			return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
		case grlib::StencilOp_Decrement:
			return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
		case grlib::StencilOp_Invert:
			return VK_STENCIL_OP_INVERT;
		case grlib::StencilOp_IncrementWrap:
			return VK_STENCIL_OP_INCREMENT_AND_WRAP;
		case grlib::StencilOp_DecrementWrap:
			return VK_STENCIL_OP_DECREMENT_AND_WRAP;
		default:
			MM_ASSERT(false);
	}

	return VK_STENCIL_OP_KEEP;
}

VkCullModeFlags grlib::GetCullModeVk(grlib::CullMode InCullMode)
{
	switch (InCullMode)
	{
		case grlib::CullMode_None:
			return VK_CULL_MODE_NONE;
		case grlib::CullMode_Front:
			return VK_CULL_MODE_FRONT_BIT;
		case grlib::CullMode_Back:
			return VK_CULL_MODE_BACK_BIT;
		case grlib::CullMode_Both:
			return VK_CULL_MODE_FRONT_AND_BACK;
		default:
			MM_ASSERT(false);
	}

	return VK_CULL_MODE_NONE;
}

VkPolygonMode grlib::GetPolygonModeVk(grlib::PolygonMode InPolygonMode)
{
	switch (InPolygonMode)
	{
		case grlib::PolygonMode_Point:
			return VK_POLYGON_MODE_POINT;
		case grlib::PolygonMode_Line:
			return VK_POLYGON_MODE_LINE;
		case grlib::PolygonMode_Fill:
			return VK_POLYGON_MODE_FILL;
		default:
			MM_ASSERT(false);
	}

	return VK_POLYGON_MODE_FILL;
}

VkBlendFactor grlib::GetBlendFactorVk(grlib::BlendFactor InBlendFactor)
{
	switch (InBlendFactor)
	{
		case grlib::BlendFactor_Zero:
			return VK_BLEND_FACTOR_ZERO;
		case grlib::BlendFactor_One:
			return VK_BLEND_FACTOR_ONE;
		case grlib::BlendFactor_SrcColor:
			return VK_BLEND_FACTOR_SRC_COLOR;
		case grlib::BlendFactor_OneMinusSrcColor:
			return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
		case grlib::BlendFactor_SrcAlpha:
			return VK_BLEND_FACTOR_SRC_ALPHA;
		case grlib::BlendFactor_OneMinusSrcAlpha:
			return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
		case grlib::BlendFactor_DstAlpha:
			return VK_BLEND_FACTOR_DST_ALPHA;
		case grlib::BlendFactor_OneMinusDstAlpha:
			return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
		case grlib::BlendFactor_DstColor:
			return VK_BLEND_FACTOR_DST_COLOR;
		case grlib::BlendFactor_OneMinusDstColor:
			return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
		case grlib::BlendFactor_SrcAlphaSaturate:
			return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
		case grlib::BlendFactor_Src1Color:
			return VK_BLEND_FACTOR_SRC1_COLOR;
		case grlib::BlendFactor_OneMinusSrc1Color:
			return VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR;
		case grlib::BlendFactor_Src1Alpha:
			return VK_BLEND_FACTOR_SRC1_ALPHA;
		case grlib::BlendFactor_OneMinusSrc1Alpha:
			return VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA;
		case grlib::BlendFactor_ConstantColor:
			return VK_BLEND_FACTOR_CONSTANT_COLOR;
		case grlib::BlendFactor_OneMinusConstantColor:
			return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
		case grlib::BlendFactor_ConstantAlpha:
			return VK_BLEND_FACTOR_CONSTANT_ALPHA;
		case grlib::BlendFactor_OneMinusConstantAlpha:
			return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
		default:
			MM_ASSERT(false);
	}

	return VK_BLEND_FACTOR_ZERO;
}

VkBlendOp grlib::GetBlendOpVk(grlib::BlendOp InBlendOp)
{
	switch (InBlendOp)
	{
		case grlib::BlendOp_Add:
			return VK_BLEND_OP_ADD;
		case grlib::BlendOp_Sub:
			return VK_BLEND_OP_SUBTRACT;
		case grlib::BlendOp_ReverseSub:
			return VK_BLEND_OP_REVERSE_SUBTRACT;
		case grlib::BlendOp_Min:
			return VK_BLEND_OP_MIN;
		case grlib::BlendOp_Max:
			return VK_BLEND_OP_MAX;
		default:
			MM_ASSERT(false);
	}

	return VK_BLEND_OP_ADD;
}

VkLogicOp grlib::GetLogicOpVk(grlib::LogicOp InLogicOp)
{
	switch (InLogicOp)
	{
		case grlib::LogicOp_Clear:
			return VK_LOGIC_OP_CLEAR;
		case grlib::LogicOp_And:
			return VK_LOGIC_OP_AND;
		case grlib::LogicOp_AndReverse:
			return VK_LOGIC_OP_AND_REVERSE;
		case grlib::LogicOp_Copy:
			return VK_LOGIC_OP_COPY;
		case grlib::LogicOp_AndInverted:
			return VK_LOGIC_OP_AND_INVERTED;
		case grlib::LogicOp_Noop:
			return VK_LOGIC_OP_NO_OP;
		case grlib::LogicOp_Xor:
			return VK_LOGIC_OP_XOR;
		case grlib::LogicOp_Or:
			return VK_LOGIC_OP_OR;
		case grlib::LogicOp_Nor:
			return VK_LOGIC_OP_NOR;
		case grlib::LogicOp_Equiv:
			return VK_LOGIC_OP_EQUIVALENT;
		case grlib::LogicOp_Invert:
			return VK_LOGIC_OP_INVERT;
		case grlib::LogicOp_OrReverse:
			return VK_LOGIC_OP_OR_REVERSE;
		case grlib::LogicOp_CopyInverted:
			return VK_LOGIC_OP_COPY_INVERTED;
		case grlib::LogicOp_OrInverted:
			return VK_LOGIC_OP_OR_INVERTED;
		case grlib::LogicOp_Nand:
			return VK_LOGIC_OP_NAND;
		case grlib::LogicOp_Set:
			return VK_LOGIC_OP_SET;
		default:
			MM_ASSERT(false);
	}

	return VK_LOGIC_OP_CLEAR;
}

VkComponentSwizzle grlib::GetTextureSwizzleVk(grlib::TextureSwizzle InSwizzle)
{
	switch (InSwizzle)
	{
		case grlib::TextureSwizzle_Identity:
			return VK_COMPONENT_SWIZZLE_IDENTITY;
		case grlib::TextureSwizzle_Red:
			return VK_COMPONENT_SWIZZLE_R;
		case grlib::TextureSwizzle_Green:
			return VK_COMPONENT_SWIZZLE_G;
		case grlib::TextureSwizzle_Blue:
			return VK_COMPONENT_SWIZZLE_B;
		case grlib::TextureSwizzle_Alpha:
			return VK_COMPONENT_SWIZZLE_A;
		case grlib::TextureSwizzle_Zero:
			return VK_COMPONENT_SWIZZLE_ZERO;
		case grlib::TextureSwizzle_One:
			return VK_COMPONENT_SWIZZLE_ONE;
		default:
			MM_ASSERT(false);
	}

	return VK_COMPONENT_SWIZZLE_IDENTITY;
}

VkImageUsageFlags grlib::GetImageUsageVk(grlib::TextureUsageFlags InUsageFlags)
{
	VkImageUsageFlags UsageVk = 0;

	if (InUsageFlags & (grlib::TextureUsageFlag_Transfer | grlib::TextureUsageFlag_Clear))
	{
		UsageVk |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
	}

	if (InUsageFlags & grlib::TextureUsageFlag_Copy)
	{
		UsageVk |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
	}

	if (InUsageFlags & grlib::TextureUsageFlag_ColorTarget)
	{
		UsageVk |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
	}

	if (InUsageFlags & grlib::TextureUsageFlag_DepthStencilTarget)
	{
		UsageVk |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
	}

	if (InUsageFlags & grlib::TextureUsageFlag_Texture)
	{
		UsageVk |= VK_IMAGE_USAGE_SAMPLED_BIT;
	}

	if (InUsageFlags & grlib::TextureUsageFlag_Image)
	{
		UsageVk |= VK_IMAGE_USAGE_STORAGE_BIT;
	}

	return UsageVk;
}
