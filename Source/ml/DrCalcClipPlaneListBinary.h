#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrCalcClipPlaneList
{
	uint32 PlanesOffset;
	uint32 PlanesExtOffset;
	uint32 PlaneCount;
};

struct DrCalcClipPlane
{
	DirectX::XMFLOAT3 Position;
	float Radius;
	DirectX::XMFLOAT3 MainPlaneNormal;
	float MainPlaneDistance;
	DirectX::XMFLOAT3 LocalWidthPlaneNormal;
	float LocalWidthPlaneDistance;
	DirectX::XMFLOAT3 LocalHeightPlaneNormal;
	float LocalHeightPlaneDistance;
};

struct DrCalcClipPlaneExt
{
	MM_UNUSED_FIELD(uint32);
	uint32 NameOffset;
	float MaxCameraDistance;
	uint32 PartId;
	float RotationX;
	float RotationY;
	float RotationZ;
	float MinCameraDistance;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
