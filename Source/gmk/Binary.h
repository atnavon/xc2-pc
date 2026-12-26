#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)
MM_NAMESPACE(bin)

enum BlockFlags : uint32
{
	BlockFlag_None = 0x0,
	BlockFlag_NoData = 0x1,
};

struct BlockHeader
{
	uint32 Magic;
	uint32 Size;
	uint32 Version;
	uint32 Count;
	uint32 Stride;
	uint32 FirstInfoIndex;
	BlockFlags Flags;
	MM_UNUSED_FIELD(uint32);
};

struct Info
{
	const char* Name;
	uint32 TransformIndex;
	gmk::ShapeType ShapeType;
};

struct Transform
{
	DirectX::XMFLOAT4 Position;
	DirectX::XMFLOAT4 Rotation;
	DirectX::XMFLOAT4 Scale;
	uint32 Id;
	MM_UNUSED_FIELDS(uint32, 3);
};

enum RouteFlags : uint32
{
	RouteFlag_None = 0x0,
	RouteFlag_Closed = 0x1,
	RouteFlag_Forward = 0x2,
	RouteFlag_Backward = 0x4,
};

enum RouteShape : uint8
{
	RouteShape_Both,
	RouteShape_Left,
	RouteShape_Right,
};

struct Obj
{
};

struct ObjRoute
{
	uint32 PointIndexStart;
	uint32 PointIndexEnd;
	float MaxCurveLength;
	RouteFlags Flags;
	RouteShape Shape;
};

enum RoutePointFlags : uint32
{
	RoutePointFlag_None = 0x0,
	RoutePointFlag_NoCurve = 0x1,
};

struct ObjRoutePoint
{
	DirectX::XMFLOAT4 Position;
	DirectX::XMFLOAT3 Width;
	RoutePointFlags Flags;
};

struct ObjEnemy
{
	float WalkDistance;
	bool bSnapToGround;
};

enum RoutedEnemyFlags : uint32
{
	RoutedEnemyFlag_None = 0x0,
	RoutedEnemyFlag_Closed = 0x1,
	RoutedEnemyFlag_Forward = 0x2,
	RoutedEnemyFlag_Backward = 0x4,
	RoutedEnemyFlag_StopAtEnd = 0x8,
};

struct ObjRoutedEnemy
{
	uint32 PointIndexStart;
	uint32 PointIndexEnd;
	float MaxCurveLength;
	RoutedEnemyFlags Flags;
	RouteShape Shape;
	int32 PopPointIndex;
};

enum RoutedEnemyPointFlags : uint32
{
	RoutedEnemyPointFlag_None = 0x0,
	RoutedEnemyPointFlag_NoCurve = 0x1,
	RoutedEnemyPointFlag_Idle = 0x2,
	RoutedEnemyPointFlag_IdleTurn = 0x4,
};

struct ObjRoutedEnemyPoint
{
	DirectX::XMFLOAT4 Position;
	DirectX::XMFLOAT3 Normal;
	RoutedEnemyPointFlags Flags;
	float IdleTurnAngle;
	float IdleDuration;
	uint8 IdleType;
};

enum DropEmitType : uint32
{
	DropEmitType_None,
	DropEmitType_360,
	DropEmitType_180,
};

struct ObjCollection
{
	DropEmitType DropEmitType;
	float EmitHeightOffset;
};

struct ObjTreasureBox
{
	DropEmitType DropEmitType;
	uint8 Scale;
};

struct ObjBattleLock
{
	uint8 Type;
};

struct ObjGrave
{
	uint8 Scale;
};

struct ObjMob
{
	bool bSnapToGround;
};

struct ObjFormPc
{
	DirectX::XMFLOAT3 Position;
	float Rotation;
	uint32 FormNpcIndexStart;
	uint32 FormNpcIndexEnd;
};

struct ObjFormNpc
{
	DirectX::XMFLOAT3 Position;
	float Rotation;
};

struct ObjJump
{
	DirectX::XMFLOAT3 StartPosition;
	float StartRotation;
	DirectX::XMFLOAT3 EndPosition;
	float EndRotation;
	float Height;
	float Duration;
};

struct ObjWarp
{
	DirectX::XMFLOAT3 Position0;
	float Rotation0;
	DirectX::XMFLOAT3 Position1;
	float Rotation1;
};

struct ObjElevator
{
	uint16 LocatorIndexStart;
	uint16 LocatorIndexEnd;
};

enum SquadType : uint32
{
	SquadType_None,
	SquadType_Formation,
	SquadType_Circle,
};

struct ObjSquadLeader
{
	SquadType Type;
	float Size;
	uint32 FirstMemberIndex;
	uint32 LastMemberIndex;
};

struct ObjSquadMember
{
	DirectX::XMFLOAT3 Translation;
	float Rotation;
};

struct ObjSalvage
{
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 FormPcIndexStart;
	uint32 FormPcIndexEnd;
	uint32 LocatorIndexStart;
	uint32 LocatorIndexEnd;
};

enum SalvageLocatorType : uint8
{
	SalvageLocatorType_None,
	SalvageLocatorType_Collect,
	SalvageLocatorType_TreasureBox,
	SalvageLocatorType_Origin,
	SalvageLocatorType_Enemy,
};

struct ObjSalvageLocator
{
	SalvageLocatorType Type;
};

struct ObjEffect
{
	const char* EffectName;
	float Scale;
	uint32 StartTime;
	uint32 Color;
	bool bWeatherDefault;
	bool bWeatherA;
	bool bWeatherB;
	bool bWeatherC;
	bool bWeatherD;
	bool bMorning;
	bool bNoontime;
	bool bAfternoon;
	bool bEvening;
	bool bLateNight;
	bool bDawn;
	bool bIndoor;
	bool bOutdoor;
	bool bCloudSeaLow;
	bool bCloudSeaHigh;
	float DepopDist;
	float FadeInStart;
	float FadeInEnd;
	float FadeOutStart;
	float FadeOutEnd;
	bool bSnapToGround;
	int32 LocatorIndex;
};

struct ObjSe
{
	float DistanceFar;
	float DistanceNear;
};

struct ObjSeLine
{
	DirectX::XMFLOAT3 BoundsMin;
	uint32 PointIndexStart;
	DirectX::XMFLOAT3 BoundsMax;
	uint32 PointIndexEnd;
	float DistanceFar;
	float DistanceNear;
};

struct ObjSeLinePoint
{
	DirectX::XMFLOAT3 Position;
};

struct ObjDmgGimmick
{
	uint16 PhantomIndexStart;
	uint16 PhantomIndexEnd;
	uint16 EffectIndexStart;
	uint16 EffectIndexEnd;
	uint16 SeIndexStart;
	uint16 SeIndexEnd;
};

struct ObjTrigger
{
	uint32 MapGimmickIndexStart;
	uint32 MapGimmickIndexEnd;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 EnemyIndexStart;
	uint32 EnemyIndexEndIndex;
	uint32 RoutedEnemyIndexStart;
	uint32 RoutedEnemyIndexEnd;
};

struct ObjRoutedFootPrint
{
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 PointIndexStart;
	uint32 PointIndexEnd;
};

struct ObjRoutedFootPrintPoint
{
	DirectX::XMFLOAT3 Position;
	float RotationY;
};

enum EnemyWaveAccessType : uint32
{
	EnemyWaveAccessType_None,
	EnemyWaveAccessType_Use,
	EnemyWaveAccessType_Area,
};

struct ObjTutorial
{
	const char* ScriptName;
	uint32 TutorialId;
};

struct ObjEnemyWave
{
	EnemyWaveAccessType AccessType;
	float Range;
	MM_UNUSED_FIELD(uint32);
	uint32 EnemyIndexStart;
	uint32 EnemyIndexEnd;
};

struct ObjBattleChallenge
{
	MM_UNUSED_FIELD(uint32);
	uint32 EnemyWaveIndexStart;
	uint32 EnemyWaveIndexEnd;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
