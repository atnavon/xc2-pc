#pragma once

#include "fw.h"

#include "ColiCommon.h"

MM_NAMESPACE(fw)

inline constexpr uint32 COLI_QUERY_HIT_MAX = 64;

struct ColiQueryHit
{
	mm::Vec3 Position;
	mm::Vec3 Normal;
	mm::Vec3 Force;
	const idcoli::Material* Material;
	fw::ColiUserData* UserData;
	fw::ColiObj* ColiObj;
};

struct ColiQueryResult
{
	fw::ColiQueryHit Hits[fw::COLI_QUERY_HIT_MAX];
	uint16 HitCount = 0;
	bool bHit = false;
};

enum ColiQueryType : uint32
{
	ColiQueryType_Check,
	ColiQueryType_ResultOne,
	ColiQueryType_ResultMany,
};

enum ColiQueryFlags : uint32
{
	ColiQueryFlag_None = 0x0,
	ColiQueryFlag_Grand = 0x1,
	ColiQueryFlag_Char = 0x2,
	ColiQueryFlag_Phantom = 0x4,
	ColiQueryFlag_GrandChar = 0x8,
};

struct ColiQueryParams
{
	fw::ColiQueryType Type = fw::ColiQueryType_ResultMany;
	fw::ColiQueryFlags Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_Char | fw::ColiQueryFlag_GrandChar;
	fw::ColiMaterialFlags MaterialFlags = fw::ColiMaterialFlag_All;
	bool bReturnForce = false;
	float MinSize = 0.0f;
	float ContactOffset = 0.0f;
};

class ColiQuery : public mm::NoInstance
{
public:
	static bool TestSphere(fw::ColiQueryResult& InResult, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestSphereChar(fw::ColiQueryResult& InResult, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestSpherePhantom(fw::ColiQueryResult& InResult, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestSphereObject(fw::ColiQueryResult& InResult, idcoli::Obj* InObj, const mm::Vec3& InCenter, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestCapsule(fw::ColiQueryResult& InResult, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestCapsuleChar(fw::ColiQueryResult& InResult, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestCapsulePhantom(fw::ColiQueryResult& InResult, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestCapsuleObject(fw::ColiQueryResult& InResult, idcoli::Obj* InObj, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius, const fw::ColiQueryParams& InParams);
	static bool TestLine(fw::ColiQueryResult& InResult, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams);
	static bool TestLineChar(fw::ColiQueryResult& InResult, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams);
	static bool TestLinePhantom(fw::ColiQueryResult& InResult, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams);
	static bool TestLineObject(fw::ColiQueryResult& InResult, idcoli::Obj* InObj, const mm::Vec3& InStart, const mm::Vec3& InEnd, const fw::ColiQueryParams& InParams);
	static bool TestObject(fw::ColiQueryResult& InResult, fw::ColiObj* InColiObj, const fw::ColiQueryParams& InParams);
	static bool TestObjectChar(fw::ColiQueryResult& InResult, fw::ColiObj* InColiObj, const fw::ColiQueryParams& InParams);
	static bool TestObjectPhantom(fw::ColiQueryResult& InResult, fw::ColiObj* InColiObj, const fw::ColiQueryParams& InParams);
	static bool GetSnapPos(mm::Vec3& OutPos, const mm::Vec3& InPos, float InRange, fw::ColiMaterialFlags InMaterialFlags = fw::ColiMaterialFlag_All);
};

MM_NAMESPACE_END()
