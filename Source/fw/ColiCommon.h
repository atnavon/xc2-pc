#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

enum ColiMaterialFlags : uint32
{
	ColiMaterialFlag_None = 0x0,
	ColiMaterialFlag_Water = 0x1,
	ColiMaterialFlag_Damage = 0x2,
	ColiMaterialFlag_Kill = 0x4,
	ColiMaterialFlag_Obstacle = 0x8,
	ColiMaterialFlag_Climb = 0x10,
	ColiMaterialFlag_Slide = 0x20,
	ColiMaterialFlag_Move = 0x40,
	ColiMaterialFlag_Ladder = 0x80,
	ColiMaterialFlag_Pc = 0x10000,
	ColiMaterialFlag_Enemy = 0x20000,
	ColiMaterialFlag_Npc = 0x40000,
	ColiMaterialFlag_Gimmick = 0x80000,
	ColiMaterialFlag_Trigger = 0x100000,
	ColiMaterialFlag_Barrier = 0x200000,
	ColiMaterialFlag_Solid = 0x80000000,
	ColiMaterialFlag_All = 0xFFFFFFFF,
};

enum ColiShapeType : uint32
{
	ColiShapeType_Sphere,
	ColiShapeType_Capsule,
	ColiShapeType_Box,
	ColiShapeType_Char,
	ColiShapeType_Grand,
	ColiShapeType_Data,
	ColiShapeType_COUNT,
};

struct ColiShape
{
	fw::ColiShapeType Type;
	union
	{
		struct
		{
			float Radius;
		} Sphere;
		struct
		{
			float Height;
			float Radius;
			bool bInvert;
		} Capsule;
		struct
		{
			mm::Vec3 Size;
			bool bInvert;
		} Box;
		struct
		{
			float Height;
			float Radius;
		} Char;
		struct
		{
		} Grand;
		struct
		{
			const void* BinData;
		} Data;
	};

	ColiShape()
	{
		mm::Mem::Zero(this, sizeof(fw::ColiShape));

		Type = fw::ColiShapeType_COUNT;
	}
};

MM_NAMESPACE_END()
