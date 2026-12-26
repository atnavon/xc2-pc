#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoGeometryData
{
	uint32 VertexBuffersOffset;
	uint32 VertexBufferCount;
	uint32 IndexBuffersOffset;
	uint32 IndexBufferCount;
	uint16 WeightVertexBufferIndices[5];
	uint32 ExtBufferInfosOffset;
	uint32 EtcVertexBuffersOffset;
	uint32 EtcVertexBufferCount;
	uint32 MorphDataOffset;
	uint32 DataSize;
	uint32 DataOffset;
	uint32 ParticleMeshDataOffset;
	uint32 WeightDataOffset;
};

struct DrMdoVertexBuffer
{
	uint32 DataOffset;
	uint32 DataCount;
	uint32 DataStride;
	uint32 InputsOffset;
	uint32 InputCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoEtcVertexBuffer
{
	uint32 DataOffset;
	uint32 DataCount;
	uint32 DataStride;
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoIndexType : uint16
{
	DrMdoIndexType_TriangleList,
	DrMdoIndexType_QuadList,
	DrMdoIndexType_TriangleStrip,
};

enum DrMdoIndexFormat : uint8
{
	DrMdoIndexFormat_Int16,
	DrMdoIndexFormat_Int32,
};

struct DrMdoIndexBuffer
{
	uint32 DataOffset;
	uint32 DataCount;
	DrMdoIndexType Type;
	DrMdoIndexFormat Format;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoExtBufferInfoFlags : uint16
{
	DrMdoExtBufferInfoFlag_None = 0x0,
	DrMdoExtBufferInfoFlag_EtcVertexBuffer = 0x1,
	DrMdoExtBufferInfoFlag_MorphVertexBuffer = 0x2,
};

struct DrMdoExtBufferInfo
{
	DrMdoExtBufferInfoFlags Flags;
	uint16 EtcVertexBufferIndex;
	uint16 MorphBuffersFirstIndex;
	uint16 MorphBuffersCount;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoMorphData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
	uint32 BufferCount;
	uint32 BuffersOffset;
};

struct DrMdoMorphGroup
{
	uint32 VertexBufferIndex;
	uint32 FirstBufferIndex;
	uint32 ParamCount;
	uint32 ParamIndicesOffset;
	uint8 NormalsDeclarationValue;
};

enum DrMdoMorphBufferFlags : uint16
{
	DrMdoMorphBufferFlag_None = 0x0,
	DrMdoMorphBufferFlag_BlendTargetBuffer = 0x1,
	DrMdoMorphBufferFlag_DefaultBuffer = 0x2,
	DrMdoMorphBufferFlag_ParamBuffer = 0x4,
};

struct DrMdoMorphBuffer
{
	uint32 DataOffset;
	uint32 DataCount;
	uint32 DataStride;
	MM_UNUSED_FIELD(uint16);
	DrMdoMorphBufferFlags Flags;
};

struct DrMdoWeightData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
	uint16 VertexBufferIndex;
	uint16 LodCount;
	uint32 LodsOffset;
};

enum DrMdoWeightPass : uint8
{
	DrMdoWeightPass_Opacity,
	DrMdoWeightPass_Alpha,
	DrMdoWeightPass_Refraction,
	DrMdoWeightPass_GBufferLast,
	DrMdoWeightPass_OpacityAlphaThickness,
};

struct DrMdoWeightGroup
{
	uint32 OutputIndex;
	uint32 InputIndex;
	uint32 PointCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	DrMdoWeightPass PassIndex;
	uint8 LodIndex;
	uint8 WeightCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoWeightLod
{
	uint16 PassGroupIndices[5];
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
};

struct DrMdoParticleMeshData
{
	MM_UNUSED_FIELD(uint32);
	uint32 VertexDataOffset;
	uint32 VertexDataSize;
	uint32 UniformDataOffset;
	uint32 UniformDataSize;
	uint32 VertexDataCount;
	uint32 VertexDataStride;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
