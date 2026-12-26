#pragma once

#include "idcoli.h"

#include "Primitive.h"

MM_NAMESPACE(idcoli)

struct Hit
{
	mm::Vec3 Position;
	mm::Vec3 Normal;
	mm::Vec3 Force;
	const idcoli::Material* Material;
};

class IQueryCallback
{
public:
	virtual ~IQueryCallback() = default;
	virtual void HitCheck(void* InUserData) = 0;
	virtual void HitResult(void* InUserData, const idcoli::Hit& InHit) = 0;
};

enum ResultType : uint8
{
	ResultType_Check,
	ResultType_ResultOne,
	ResultType_ResultMany,
};

enum CheckType : uint8
{
	CheckType_Floor,
	CheckType_WallBase,
	CheckType_WallShape,
};

struct Result
{
	idcoli::ResultType Type = idcoli::ResultType_Check;
	uint32 OffMaterialPropertyBitmap = 0;
	bool bReturnForce = false;
	idcoli::Hit Hit;
	idcoli::Hit BackHit;
	bool bHit = false;
	bool bBackHit = false;
	float HitDistance = 100000.0f;
	float BackHitDistance = -100000.0f;
	void* HitUserData = nullptr;
	void* BackHitUserData = nullptr;
	uint32 HitCount = 0;
	uint32 HitBufferSize = 0;
	mm::Vec3* HitPositionBuffer = nullptr;
	mm::Vec3* HitNormalBuffer = nullptr;
	mm::Vec3* HitForceBuffer = nullptr;
	const idcoli::Material** HitMaterialBuffer = nullptr;
	uint32* HitEdgeBitmap = nullptr;
	idcoli::Obj* IgnoreObj = nullptr;
	idcoli::Obj* QueryObj = nullptr;
	void* QueryObjUserData = nullptr;
	idcoli::IQueryCallback* UserCallback = nullptr;
};

struct Input
{
	mm::Vec3 Position;
	mm::Vec3 Vector;
	mm::Vec3 Pos1;
	mm::Vec3 Pos2;
	float Length;
	float Param1;
	float Param2;
	float MinSizeSqr;
	idcoli::OBB OBB;
	idcoli::AABB AABB;
	idcoli::Primitive Primitive;
};

class Query : public mm::NoCopy
{
public:
	Query();
	~Query();
	void Reset();
	void SetTestCheck();
	void SetTestResultOne();
	void SetTestResultMany(uint32 InBufferSize = 0, mm::Vec3* InPositionBuffer = nullptr, mm::Vec3* InNormalBuffer = nullptr, mm::Vec3* InForceBuffer = nullptr, const idcoli::Material** InMaterialBuffer = nullptr, uint32* InHitEdgeBitmap = nullptr);
	void SetTestChar(bool bInEnable);
	void SetTestGrand(bool bInEnable);
	void SetTestGrandChar(bool bInEnable);
	void SetMinSize(float InMinSize);
	void SetReturnForce(bool bInEnable);
	void SetOffMaterialPropertyBitmap(uint32 InMask);
	void SetUserCallback(idcoli::IQueryCallback* InCallback);
	bool TestSphere(const mm::Vec3& InCenter, float InRadius);
	bool TestCapsule(const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius);
	bool TestLine(const mm::Vec3& InStart, const mm::Vec3& InEnd);
	bool TestChar(idcoli::ObjChar* InCharObj, float InContactOffset);
	const idcoli::Hit& GetHit() const;

protected:
	bool bTestChar = false;
	bool bTestGrand = true;
	bool bTestGrandChar = true;
	float MinSizeSqr = 0.0f;
	idcoli::Result Result;
	idcoli::IQueryCallback* UserCallback = nullptr;
};

MM_NAMESPACE_END()
