#pragma once

#include "idcoli.h"

#include "Query.h"

MM_NAMESPACE(idcoli)

class QueryObj : public mm::NoCopy
{
public:
	QueryObj();
	~QueryObj();
	void Reset();
	void SetTestCheck();
	void SetTestResultOne();
	void SetTestResultMany(uint32 InBufferSize = 0, mm::Vec3* InPositionBuffer = nullptr, mm::Vec3* InNormalBuffer = nullptr, mm::Vec3* InForceBuffer = nullptr, const idcoli::Material** InMaterialBuffer = nullptr, uint32* InHitEdgeBitmap = nullptr);
	void SetMinSize(float InMinSize);
	void SetOffMaterialPropertyBitmap(uint32 InMask);
	void SetUserCallback(idcoli::IQueryCallback* InCallback);
	bool TestSphere(idcoli::Obj* InObj, const mm::Vec3& InCenter, float InRadius);
	bool TestCapsule(idcoli::Obj* InObj, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius);
	bool TestLine(idcoli::Obj* InObj, const mm::Vec3& InStart, const mm::Vec3& InEnd);

protected:
	float MinSizeSqr = 0.0f;
	idcoli::Result Result;
	idcoli::IQueryCallback* UserCallback = nullptr;
};

MM_NAMESPACE_END()
