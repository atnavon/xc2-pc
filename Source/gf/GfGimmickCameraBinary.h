#pragma once

#include "gf.h"

MM_NAMESPACE(gf)
MM_NAMESPACE(bin)

inline constexpr uint32 GCP_MAGIC = 'PCG';

struct GfGimmickCameraKeyFrame
{
	DirectX::XMFLOAT3 Position;
	DirectX::XMFLOAT3 Rotation;
	float Fov;
	uint32 BlendType;
	uint32 AxisRotate;
	uint32 SpeedType;
	float Time;
};

struct GfGimmickCamera
{
	uint32 Magic;
	uint32 KeyFrameCount;
	uint32 Size;
	MM_UNUSED_FIELD(uint32);
	GfGimmickCameraKeyFrame KeyFrames[];
};

struct GfGimmickCameraInfo
{
	uint32 ParamsOffset;
	uint32 NameOffset;
};

struct GfGimmickCameraArchive
{
	uint32 Magic;
	uint32 Count;
	uint32 ParamsOffset;
	uint32 NamesOffset;
	GfGimmickCameraInfo CameraInfos[];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
