#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

constexpr uint32 DEBUG_MARKER_ID = 0x25081988;
constexpr uint32 COLOR_TARGET_MAX = 8;
constexpr uint32 VERTEX_BUFFER_MAX = 4;
constexpr uint32 VERTEX_ATTRIBUTE_MAX = 16;
constexpr uint32 UNIFORM_BLOCK_MAX = 10;
constexpr uint32 STORAGE_BUFFER_MAX = 10;
#ifndef SWITCH2_EDITION
constexpr uint32 STREAM_OUT_BUFFER_MAX = 4;
#endif
constexpr uint32 TEXTURE_MAX = 32;
constexpr uint32 IMAGE_MAX = 10;
constexpr uint32 GPU_QUERY_MAX = 2048;
constexpr uint32 CPU_QUERY_MAX = 2048;
constexpr uint32 QUERY_MAX = grlib::GPU_QUERY_MAX + grlib::CPU_QUERY_MAX;
constexpr uint32 QUERY_RESULT_SIZE = 4;

enum Format : uint32
{
	Format_NONE,
	Format_R8,
	Format_R8SN,
	Format_R8UI,
	Format_R8I,
	Format_R16F,
	Format_R16,
	Format_R16SN,
	Format_R16UI,
	Format_R16I,
	Format_R32F,
	Format_R32UI,
	Format_R32I,
	Format_RG8,
	Format_RG8SN,
	Format_RG8UI,
	Format_RG8I,
	Format_RG16F,
	Format_RG16,
	Format_RG16SN,
	Format_RG16UI,
	Format_RG16I,
	Format_RG32F,
	Format_RG32UI,
	Format_RG32I,
	Format_RGB8,
	Format_RGB8SN,
	Format_RGB8UI,
	Format_RGB8I,
	Format_RGB16F,
	Format_RGB16,
	Format_RGB16SN,
	Format_RGB16UI,
	Format_RGB16I,
	Format_RGB32F,
	Format_RGB32UI,
	Format_RGB32I,
	Format_RGBA8,
	Format_RGBA8SN,
	Format_RGBA8UI,
	Format_RGBA8I,
	Format_RGBA16F,
	Format_RGBA16,
	Format_RGBA16SN,
	Format_RGBA16UI,
	Format_RGBA16I,
	Format_RGBA32F,
	Format_RGBA32UI,
	Format_RGBA32I,
	Format_STENCIL8 = 0x31,
	Format_DEPTH16 = 0x32,
	Format_DEPTH24 = 0x33,
	Format_DEPTH32F = 0x34,
	Format_DEPTH24_STENCIL8 = 0x35,
	Format_DEPTH32F_STENCIL8 = 0x36,
	Format_RGBA4 = 0x39,
	Format_RGB5 = 0x3A,
	Format_RGB5A1 = 0x3B,
	Format_RGB565 = 0x3C,
	Format_RGB10A2 = 0x3D,
	Format_RGB10A2UI = 0x3E,
	Format_R11G11B10F = 0x3F,
	Format_RGB_DXT1 = 0x41,
	Format_RGBA_DXT1 = 0x42,
	Format_RGBA_DXT3 = 0x43,
	Format_RGBA_DXT5 = 0x44,
	Format_RGTC1_UNORM = 0x49,
	Format_RGTC1_SNORM = 0x4A,
	Format_RGTC2_UNORM = 0x4B,
	Format_RGTC2_SNORM = 0x4C,
	Format_BPTC_UNORM = 0x4D,
	Format_BPTC_UNORM_SRGB = 0x4E,
	Format_BPTC_SFLOAT = 0x4F,
	Format_BPTC_UFLOAT = 0x50,
	Format_RGBX8 = 0x6D,
	Format_COUNT,
};

enum IndexType : uint32
{
	IndexType_Int8,
	IndexType_Int16,
	IndexType_Int32,
	IndexType_COUNT,
};

enum PrimitiveType : uint32
{
	PrimitiveType_TriangleList,
	PrimitiveType_TriangleStrip,
	PrimitiveType_TriangleFan,
	PrimitiveType_PointList,
	PrimitiveType_LineList,
	PrimitiveType_LineStrip,
	PrimitiveType_COUNT,
};

enum BufferUsageFlags : uint32
{
	BufferUsageFlag_None = 0x0,
	BufferUsageFlag_Uniform = 0x1,
	BufferUsageFlag_Storage = 0x2,
	BufferUsageFlag_Vertex = 0x4,
	BufferUsageFlag_Index = 0x8,
#ifndef SWITCH2_EDITION
	BufferUsageFlag_StreamOut = 0x10,
#endif
	BufferUsageFlag_TextureRead = 0x20,
};

enum BufferAccessFlags : uint32
{
	BufferAccessFlag_None = 0x0,
	BufferAccessFlag_Read = 0x1,
	BufferAccessFlag_Write = 0x2,
};

enum TextureUsageFlags : uint32
{
	TextureUsageFlag_None = 0x0,
	TextureUsageFlag_Mix = 0x1,
	TextureUsageFlag_ColorTarget = 0x2,
	TextureUsageFlag_DepthStencilTarget = 0x4,
	TextureUsageFlag_Texture = 0x8,
	TextureUsageFlag_Image = 0x10,
	TextureUsageFlag_Transfer = 0x20,
	TextureUsageFlag_Copy = 0x40,
	TextureUsageFlag_Clear = 0x80,
};

enum ShaderStage : uint32
{
	ShaderStage_Vertex,
	ShaderStage_Fragment,
	ShaderStage_Geometry,
	ShaderStage_TessControl,
	ShaderStage_TessEvaluation,
	ShaderStage_Compute,
	ShaderStage_COUNT,
};

enum TextureTarget : uint32
{
	TextureTarget_None,
	TextureTarget_2D,
	TextureTarget_2DArray,
	TextureTarget_3D,
	TextureTarget_Cube,
	TextureTarget_CubeArray,
};

enum TextureAddress : uint32
{
	TextureAddress_Repeat,
	TextureAddress_MirrorRepeat,
	TextureAddress_ClampToEdge,
	TextureAddress_MirrorClampToEdge,
	TextureAddress_ClampToBorder,
	TextureAddress_COUNT,
};

enum TextureMinFilter : uint32
{
	TextureMinFilter_Point,
	TextureMinFilter_Linear,
	TextureMinFilter_Point_MipPoint,
	TextureMinFilter_Linear_MipPoint,
	TextureMinFilter_Point_MipLinear,
	TextureMinFilter_Linear_MipLinear,
	TextureMinFilter_COUNT,
};

enum TextureMagFilter : uint32
{
	TextureMagFilter_Point,
	TextureMagFilter_Linear,
	TextureMagFilter_COUNT,
};

enum BorderColor : uint8
{
	BorderColor_Transparent,
	BorderColor_White,
	BorderColor_Black,
};

enum BlendFactor : uint32
{
	BlendFactor_Zero,
	BlendFactor_One,
	BlendFactor_SrcColor,
	BlendFactor_OneMinusSrcColor,
	BlendFactor_SrcAlpha,
	BlendFactor_OneMinusSrcAlpha,
	BlendFactor_DstAlpha,
	BlendFactor_OneMinusDstAlpha,
	BlendFactor_DstColor,
	BlendFactor_OneMinusDstColor,
	BlendFactor_SrcAlphaSaturate,
	BlendFactor_Src1Color,
	BlendFactor_OneMinusSrc1Color,
	BlendFactor_Src1Alpha,
	BlendFactor_OneMinusSrc1Alpha,
	BlendFactor_ConstantColor,
	BlendFactor_OneMinusConstantColor,
	BlendFactor_ConstantAlpha,
	BlendFactor_OneMinusConstantAlpha,
	BlendFactor_COUNT,
};

enum BlendOp : uint32
{
	BlendOp_Add,
	BlendOp_Sub,
	BlendOp_ReverseSub,
	BlendOp_Min,
	BlendOp_Max,
	BlendOp_COUNT,
};

enum LogicOp : uint32
{
	LogicOp_Clear,
	LogicOp_And,
	LogicOp_AndReverse,
	LogicOp_Copy,
	LogicOp_AndInverted,
	LogicOp_Noop,
	LogicOp_Xor,
	LogicOp_Or,
	LogicOp_Nor,
	LogicOp_Equiv,
	LogicOp_Invert,
	LogicOp_OrReverse,
	LogicOp_CopyInverted,
	LogicOp_OrInverted,
	LogicOp_Nand,
	LogicOp_Set,
	LogicOp_COUNT,
};

enum ComparisonFunc : uint32
{
	ComparisonFunc_Never,
	ComparisonFunc_Less,
	ComparisonFunc_Equal,
	ComparisonFunc_LessEqual,
	ComparisonFunc_Greater,
	ComparisonFunc_NotEqual,
	ComparisonFunc_GreaterEqual,
	ComparisonFunc_Always,
	ComparisonFunc_COUNT,
};

enum StencilOp : uint32
{
	StencilOp_Keep,
	StencilOp_Zero,
	StencilOp_Replace,
	StencilOp_Increment,
	StencilOp_Decrement,
	StencilOp_Invert,
	StencilOp_IncrementWrap,
	StencilOp_DecrementWrap,
	StencilOp_COUNT,
};

enum CullMode : uint32
{
	CullMode_None,
	CullMode_Back,
	CullMode_Both,
	CullMode_Front,
	CullMode_COUNT,
};

enum PolygonMode : uint32
{
	PolygonMode_Point,
	PolygonMode_Line,
	PolygonMode_Fill,
	PolygonMode_COUNT,
};

enum CubeFace : uint32
{
	CubeFace_XP,
	CubeFace_XN,
	CubeFace_YP,
	CubeFace_YN,
	CubeFace_ZP,
	CubeFace_ZN,
	CubeFace_COUNT,
};

enum TextureSwizzle : uint8
{
	TextureSwizzle_Identity,
	TextureSwizzle_Red,
	TextureSwizzle_Green,
	TextureSwizzle_Blue,
	TextureSwizzle_Alpha,
	TextureSwizzle_Zero,
	TextureSwizzle_One,
};

enum FrameGenerationMethod : uint8
{
	FrameGenerationMethod_None,
	FrameGenerationMethod_DLSS,
	FrameGenerationMethod_FSR,
};

MM_NAMESPACE_END()
