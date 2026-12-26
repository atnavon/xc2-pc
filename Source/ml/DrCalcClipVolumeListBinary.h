#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrCalcClipVolumeList
{
	uint32 Magic;
	uint32 Version;
	uint32 VolumeCount;
	uint32 VolumesOffset;
	uint32 BoxShapeCount;
	uint32 BoxShapesOffset;
	uint32 SphereShapeCount;
	uint32 SphereShapesOffset;
	uint32 CylinderShapeCount;
	uint32 CylinderShapesOffset;
	uint32 BoxNoRotShapeCount;
	uint32 BoxNoRotShapesOffset;
	uint32 CylinderNoRotShapeCount;
	uint32 CylinderNoRotShapesOffset;
	uint32 VolumeNodeCount;
	uint32 VolumeNodesOffset;
	uint32 ActiveGroupMax;
	MM_UNUSED_FIELD(uint32);
	uint32 VolumesExtOffset;
	uint32 GroupCount;
	uint32 GroupsOffset;
	uint32 IncludeNodeCount;
	uint32 IncludeNodesOffset;
	uint32 ExcludeNodeCount;
	uint32 ExcludeNodesOffset;
};

struct DrCalcClipVolumeListNode
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 ChildNodeIndicesOffset;
	uint32 VolumeIndicesOffset;
	uint16 ChildNodeIndexCount;
	uint16 VolumeIndexCount;
};

enum DrCalcClipVolumeListVolumeType : uint16
{
	DrCalcClipVolumeListVolumeType_Box,
	DrCalcClipVolumeListVolumeType_Sphere,
	DrCalcClipVolumeListVolumeType_Cylinder,
	DrCalcClipVolumeListVolumeType_BoxNoRot,
	DrCalcClipVolumeListVolumeType_CylinderNoRot,
};

struct DrCalcClipVolumeListVolume
{
	uint32 ShapeOffset;
	uint16 GroupIndex;
	DrCalcClipVolumeListVolumeType Type;
};

struct DrCalcClipVolumeListVolumeExt
{
	MM_UNUSED_FIELD(uint16);
	uint16 PartId;
};

enum DrCalcClipVolumeListGroupFlags : uint16
{
	DrCalcClipVolumeListGroupFlag_None = 0x0,
	DrCalcClipVolumeListGroupFlag_CancelClip = 0x1,
	DrCalcClipVolumeListGroupFlag_NoInclude = 0x2,
	DrCalcClipVolumeListGroupFlag_ClipSeamLow = 0x4,
	DrCalcClipVolumeListGroupFlag_ClipSeamBase = 0x8,
};

struct DrCalcClipVolumeListGroup
{
	float MaxVolumeRadius;
	DrCalcClipVolumeListGroupFlags Flags;
	uint16 Priority;
};

struct DrCalcClipVolumeListBox
{
	DirectX::XMFLOAT3X4 Rotation;
	DirectX::XMFLOAT3 Center;
	float OuterRadiusSqr;
	DirectX::XMFLOAT3 Size;
};

struct DrCalcClipVolumeListSphere
{
	DirectX::XMFLOAT3 Center;
	float RadiusSqr;
};

struct DrCalcClipVolumeListCylinder
{
	DirectX::XMFLOAT3X4 Rotation;
	DirectX::XMFLOAT3 Center;
	float OuterRadiusSqr;
	float RadiusSqr;
	float HalfHeight;
};

struct DrCalcClipVolumeListBoxNoRot
{
	DirectX::XMFLOAT3 Center;
	float OuterRadiusSqr;
	DirectX::XMFLOAT3 Size;
};

struct DrCalcClipVolumeListCylinderNoRot
{
	DirectX::XMFLOAT3 Center;
	float RadiusSqr;
	float HalfHeight;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
