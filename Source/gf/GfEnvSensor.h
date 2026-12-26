#pragma once

#include "gf.h"

#include "GfEnvCommon.h"

#include "fw/Transform.h"

MM_NAMESPACE(gf)

enum GfEnvSensorFlag : uint8
{
	GfEnvSensorFlag_Ground,
	GfEnvSensorFlag_Water,
	GfEnvSensorFlag_Kill,
	GfEnvSensorFlag_Damage,
	GfEnvSensorFlag_Obstacle,
	GfEnvSensorFlag_ObstacleJump,
	GfEnvSensorFlag_Wall,
	GfEnvSensorFlag_WallDescend,
	GfEnvSensorFlag_GroundWallEnd,
	GfEnvSensorFlag_COUNT,
};

MM_ENUM_BITMAP(GfEnvSensorFlag, GfEnvSensorFlags);

struct GfEnvSensorVertInfo
{
	GfEnvGroundInfo Ground;
	GfEnvWaterInfo Water;
	GfEnvKillInfo Kill;
	GfEnvDamageInfo Damage;
};

struct GfEnvSensorVertPacket
{
	GfEnvSensorFlags CheckFlags;
	GfEnvSensorFlags ResultFlags;
	mm::Vec3 DownDir = mm::Vec3::Zero;
	float StartDistance = 0.0f;
	float EndDistance = 0.0f;
	GfEnvSensorVertInfo* Data = nullptr;
};

struct GfEnvSensorHorzInfo
{
	GfEnvObstacleInfo Obstacle;
	GfEnvObstacleInfo ObstacleJump;
	GfEnvObstacleInfo Wall;
	GfObjHandle WallObjHandle;
};

struct GfEnvSensorHorzPacket
{
	GfEnvSensorFlags CheckFlags;
	GfEnvSensorFlags ResultFlags;
	mm::Vec3 ForwardDir = mm::Vec3::Zero;
	float StartDistance = 0.0f;
	float EndDistance = 0.0f;
	float ObstacleHeight = 0.0f;
	float ObstacleJumpHeight = 0.0f;
	float WallHeight = 0.0f;
	GfEnvSensorHorzInfo* Data = nullptr;
};

struct GfEnvSensorGroundWallEndPacket
{
	GfEnvSensorFlags CheckFlags;
	GfEnvSensorFlags ResultFlags;
	mm::Vec3 Offset = mm::Vec3::Zero;
	mm::Vec3 ForwardDir = mm::Vec3::Zero;
	mm::Vec3 DownDir = mm::Vec3::Zero;
	float StartDistanceHorz = 0.0f;
	float EndDistanceHorz = 0.0f;
	float StartDistanceVert = 0.0f;
	float EndDistanceVert = 0.0f;
	GfEnvGroundInfo* Data = nullptr;
};

struct GfEnvSensorWallDescendPacket
{
	GfEnvSensorFlags CheckFlags;
	GfEnvSensorFlags ResultFlags;
	mm::Vec3 Offset = mm::Vec3::Zero;
	mm::Vec3 ForwardDir = mm::Vec3::Zero;
	mm::Vec3 DownDir = mm::Vec3::Zero;
	float StartDistanceHorz = 0.0f;
	float EndDistanceHorz = 0.0f;
	float StartDistanceVert = 0.0f;
	float EndDistanceVert = 0.0f;
	GfEnvObstacleInfo* Data = nullptr;
};

class GfEnvSensor : public mm::NoCopy
{
public:
	static void SearchVertical(const mm::Vec3& InPosition, GfEnvSensorVertPacket& InOutPacket);
	static void SearchHorizontal(const mm::Vec3& InPosition, GfEnvSensorHorzPacket& InOutPacket);
	static void SearchGroundWallEnd(const mm::Vec3& InPosition, GfEnvSensorGroundWallEndPacket& InOutPacket);
	static void SearchWallDescend(const mm::Vec3& InPosition, GfEnvSensorWallDescendPacket& InOutPacket);

	GfEnvSensor();
	~GfEnvSensor();
	void Check(const fw::Transform& InTransform, const GfEnvSensorParams& InParams);
	void WriteBackProperty(bool bInLanding, GfEnvProperty* InEnvProperty);
	void SetCheckFlag(GfEnvSensorFlag InFlag, bool bInEnable);
	void SetWallHeight(float InHeight);
	const GfEnvGroundInfo* GetGroundInfo() const;
	const GfEnvWaterInfo* GetWaterInfo() const;
	const GfEnvKillInfo* GetKillInfo() const;
	const GfEnvDamageInfo* GetDamageInfo() const;
	const GfEnvObstacleInfo* GetObstacleInfo() const;
	const GfEnvObstacleInfo* GetWallInfo() const;
	const GfEnvGroundInfo* GetWallEndGroundInfo() const;
	const GfEnvObstacleInfo* GetDescendWallInfo() const;
	GfObjHandle GetWallObjHandle() const;
	bool IsGround() const;
	bool IsWater() const;
	bool IsDamage() const;
	bool IsKill() const;
	bool IsObstacle() const;
	bool IsObstacleJump() const;
	bool IsWallDescend() const;
	float GetWallHeight() const;

private:
	GfEnvSensorFlags CheckFlags;
	GfEnvSensorFlags ResultFlags;
	fw::Transform Transform;
	GfEnvSensorVertInfo VerticalInfo;
	GfEnvSensorHorzInfo HorizontalInfo;
	GfEnvGroundInfo GroundWallEnd;
	GfEnvObstacleInfo WallDescend;
	float WallHeight = 1.0f;
};

MM_NAMESPACE_END()
