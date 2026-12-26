#pragma once

#include "gf.h"

#include "fw/ColiCommon.h"

MM_NAMESPACE(gf)

static constexpr uint32 GF_ENV_FOOT_SIDE_MAX = 3;
static constexpr uint32 GF_ENV_FOOT_MAX = GF_ENV_FOOT_SIDE_MAX * 2;

enum GfEnvMaterialId : uint32
{
	GfEnvMaterialId_None = 0,
	GfEnvMaterialId_Water = 1,
	GfEnvMaterialId_Soil = 2,
	GfEnvMaterialId_Sand = 3,
	GfEnvMaterialId_Grass = 4,
	GfEnvMaterialId_Wood = 5,
	GfEnvMaterialId_Iron = 6,
	GfEnvMaterialId_WireMesh = 7,
	GfEnvMaterialId_Snow = 8,
	GfEnvMaterialId_Carpet = 9,
	GfEnvMaterialId_Gel = 10,
	GfEnvMaterialId_Cloud = 11,
	GfEnvMaterialId_Ice = 12,
	GfEnvMaterialId_FxLuminescence = 13,
	GfEnvMaterialId_FxSpore = 14,
	GfEnvMaterialId_FxCloud = 15,
	GfEnvMaterialId_FxLiquidWater = 16,
	GfEnvMaterialId_FxLiquidCloud = 17,
	GfEnvMaterialId_FxLiquidLuminescence = 18,
	GfEnvMaterialId_COUNT,
};

enum GfEnvEffectId : uint32
{
	GfEnvEffectId_None = 0,
	GfEnvEffectId_Luminescence = 1,
	GfEnvEffectId_Spore = 2,
	GfEnvEffectId_Cloud = 3,
	GfEnvEffectId_LiquidWater = 4,
	GfEnvEffectId_LiquidCloud = 5,
	GfEnvEffectId_LiquidLuminescence = 6,
	GfEnvEffectId_COUNT,
};

struct GfEnvSensorParams
{
	float SearchVertUp;
	float SearchVertDown;
	float ObstacleHeightBase;
	float ObstacleHeightJump;
	float ObstacleSearchLength;
	float WallEndHeight;
	float WallEndMoveDist;
	float WallEndSearchDown;
	float DescendWallSearchFront;
	float DescendWallSearchDown;
	float DescendWallSearchDist;
};

struct GfEnvFootParams
{
	float Length;
	float RayUp;
	float RayDown;
	float RayUpSubBody;
	float RayDownSubBody;
};

struct GfEnvGroundInfo
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Plane Plane = mm::Plane::UnitY;
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_None;
	GfEnvMaterialId MaterialId = GfEnvMaterialId_None;
	GfEnvEffectId EffectId = GfEnvEffectId_None;
	GfObjHandle MapObjHandle;
	mm::Vec3 Force = mm::Vec3::Zero;
	mm::Col4 Color = mm::Col4(0.0f);
};

struct GfEnvWaterInfo
{
	float Height = 0.0f;
	mm::Plane Plane = mm::Plane::UnitY;
	uint32 DamageId = NO_INDEX;
	GfEnvMaterialId MaterialId = GfEnvMaterialId_None;
	GfEnvEffectId EffectId = GfEnvEffectId_None;
};

struct GfEnvKillInfo
{
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Plane Plane = mm::Plane::UnitY;
};

struct GfEnvDamageInfo
{
	float Height = 0.0f;
	mm::Plane Plane = mm::Plane::UnitY;
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_None;
};

struct GfEnvObstacleInfo
{
	mm::Plane Plane = mm::Plane::UnitY;
	float Distance = 0.0f;
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_None;
};

MM_NAMESPACE_END()
