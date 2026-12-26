#pragma once

#include "idcoli.h"

#include "AABB.h"

MM_NAMESPACE(idcoli)
MM_NAMESPACE(bin)

inline constexpr uint32 CHCL_MAGIC = 'LCHC';

enum ColliderFlags : uint32
{
	ColliderFlag_None = 0x0,
	ColliderFlag_SinglePart = 0x1,
	ColliderFlag_GrandChar = 0x2,
};

struct ColliderHeader
{
	uint32 Magic;
	uint32 Version;
	ColliderFlags Flags;
	uint32 DataOffset;
};

struct Collider
{
	uint32 PrimitivePartsOffset;
	uint32 PrimitivePartCount;
	uint32 BonesOffset;
	uint32 BoneCount;
	uint32 BasePartIndicesOffset;
	uint32 BasePartIndicesCount;
	uint32 WallPartIndicesOffset;
	uint32 WallPartIndicesCount;
	uint32 TestPartIndicesOffset;
	uint32 TestPartIndicesCount;
	uint32 ShapePartIndicesOffset;
	uint32 ShapePartIndicesCount;
	uint32 GrandPartsOffset;
	uint32 GrandPartCount;
	uint32 SubBasePartIndicesOffset;
	uint32 SubBasePartIndicesCount;
};

struct ColliderBone
{
	DirectX::XMFLOAT4X4 Matrix;
	uint32 NameOffset;
};

struct PrimitivePartData
{
	DirectX::XMFLOAT4 Size;
	DirectX::XMFLOAT4X4 Matrix;
};

enum PrimitiveType : uint16
{
	PrimitiveType_Sphere,
	PrimitiveType_Capsule,
	PrimitiveType_BoneCapsule,
	PrimitiveType_Box,
	PrimitiveType_Base,
	PrimitiveType_Poli,
	PrimitiveType_SubBase,
};

enum PrimitiveFlags : uint32
{
	PrimitiveFlag_None = 0x0,
	PrimitiveFlag_Bone = 0x2,
	PrimitiveFlag_Matrix = 0x4,
};

struct PrimitivePartInfo
{
	PrimitiveType Type;
	MM_UNUSED_FIELD(uint16);
	uint16 BoneIndex;
	uint16 LinkBoneIndex;
	PrimitiveFlags Flags;
	uint32 GrandPartIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct GrandPartData
{
	DirectX::XMFLOAT4 BoundsMax;
	DirectX::XMFLOAT4 BoundsMin;
	DirectX::XMFLOAT4 BoundsCenter;
};

struct GrandPartInfo
{
	float BoundsRadius;
	uint32 DataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
