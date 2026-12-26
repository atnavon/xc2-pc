#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)
MM_NAMESPACE(bin)

inline constexpr uint32 SHADER_LIST_MAGIC = 'SPCH';

struct ShaderList
{
	uint32 Magic;
	uint32 Version;
	uint32 ShaderInfosOffset;
	uint32 ShaderCount;
	uint32 CategoriesOffset;
	uint32 CategoryCount;
	uint32 ShaderSectionOffset;
	uint32 ShaderSectionSize;
	uint32 ProgramDataSectionOffset;
	uint32 ProgramDataSectionSize;
	uint32 ControlDataSectionOffset;
	uint32 ControlDataSectionSize;
	uint32 NameOffsetsOffset;
	uint32 Tag;
	MM_UNUSED_FIELDS(uint32, 4);
};

struct ShaderCategory
{
	uint32 ShaderCount;
	uint32 FirstShaderIndex;
	MM_UNUSED_FIELD(uint32);
};

struct ShaderInfo
{
	uint32 Offset;
	uint16 FetchType;
	uint16 FetchMode;
};

inline constexpr uint32 SHADER_MAGIC = 'TCLS';

struct Shader
{
	uint32 Magic;
	uint32 Version;
	uint32 DeclarationCount;
	uint32 DeclarationsOffset;
	uint32 ProgramCount;
	uint32 ProgramInfosOffset;
	uint32 ShaderMode;
	uint32 NvnDataInfosOffset;
	uint32 ProgramSectionOffset;
	uint32 ProgramSectionSize;
	uint32 ControlDataSectionOffset;
	uint32 ControlDataSectionSize;
	uint32 ProgramDataSectionOffset;
	uint32 ProgramDataSectionSize;
	MM_UNUSED_FIELDS(uint32, 4);
};

struct ShaderDeclaration
{
	uint32 ValueMax;
	uint32 IndexMultiplier;
	uint32 NameOffset;
};

struct ShaderNvnDataInfo
{
	uint32 ProgramDataOffset;
	uint32 ControlDataOffset;
};

struct ShaderProgramInfo
{
	uint32 Offset;
	uint32 Size;
};

struct ShaderProgram
{
	uint32 CacheControlDataOffset;
	uint32 CacheProgramDataOffset;
	uint32 CacheBindingDataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 StagesOffset;
	uint32 StageCount;
	uint16 UniformBlockCount;
	uint16 UniformBlockLocationCount;
	uint32 UniformBlocksOffset;
	uint32 UniformBlockLocationsOffset;
	uint16 StorageBufferCount;
	uint16 StorageBufferLocationCount;
	uint32 StorageBuffersOffset;
	uint32 StorageBufferLocationsOffset;
	uint16 TextureCount;
	uint16 TextureLocationCount;
	uint32 TexturesOffset;
	uint32 TextureLocationsOffset;
	uint16 ImageCount;
	uint16 ImageLocationCount;
	uint32 ImagesOffset;
	uint32 ImageLocationsOffset;
	uint32 InputCount;
	uint32 InputsOffset;
	uint32 ValueCount;
	uint32 ValuesOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 ProgramDataSize;
	uint32 ControlDataSize;
	uint32 ProgramDataMagic;
	uint32 ProgramDataVersion;
};

struct ShaderProgramStage
{
	grlib::ShaderStage Type;
	uint32 ProgramDataOffset;
	uint32 ProgramDataSize;
	uint32 ControlDataOffset;
	uint32 ControlDataSize;
};

struct ShaderBuffer
{
	uint32 NameOffset;
	uint16 ValueCount;
	uint16 FirstValueIndex;
	uint32 BindingsOffset;
	int8 Location;
	uint8 BindingCount;
	uint16 Size;
};

struct ShaderTexture
{
	uint32 NameOffset;
	uint32 BindingsOffset;
	int8 Location;
	uint8 BindingCount;
};

struct ShaderBinding
{
	uint8 Stage;
	int8 Index;
};

struct ShaderValue
{
	uint32 NameOffset;
	uint32 Offset;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
