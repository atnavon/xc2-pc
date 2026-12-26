#pragma once

#include "idcoli.h"

#include "Query.h"

MM_NAMESPACE(idcoli)

class MoveQuery : public idcoli::Query
{
public:
	MoveQuery();
	~MoveQuery();
	void SetShapeParams(float InRadius, float InHeight);
	void SetDown(float InDown);
	void SetFloor(float InFloor);
	void SetAccurate(bool bInAccurate);
	bool Move(idcoli::ObjChar* InMoveObj, const mm::Vec3& InMoveVector);
	bool Move(const mm::Vec3& InPosition, const mm::Vec3& InMoveVector);
	void SetupParams(const mm::Vec3& InVector);
	void SetupBaseParams();
	void CalcShapeParams(idcoli::PrimitiveType InPrimitiveType, const idcoli::Primitive& InPrimitive);
	void CalcCheckParams(const mm::Vec3& InVector);
	void CalcDownVec();
	bool CalcBoundsCheck();
	bool CalcWallHit(const mm::Vec3& InPosition, const mm::Vec3& InNormal);
	void CalcDeceleration(float& InOutDeceleration, const mm::Vec3& InNormal);
	void CalcHitShapeParams();
	void CalcHitStartParams();
	void CalcHitBaseParams();
	void CalcHitFloorParams(float InTop);
	bool MoveShapeObj();
	bool MoveDataObj();
	bool TestWall(bool bInGrand, bool bInChar, bool bInGrandChar, idcoli::CheckType InCheckType);
	bool TestFloor(const mm::Vec3& InPos, idcoli::CheckType InCheckType);
	bool TestWallCheck();
	bool TestFloorCheck(const mm::Vec3& InPos);
	const mm::Vec3& GetMoveVector() const;

private:
	static constexpr uint32 HIT_BUFFER_SIZE = 32;

	mm::Vec3 ResultVector = mm::Vec3::Zero;
	mm::Vec3 MoveVector = mm::Vec3::Zero;
	mm::Vec3 QueryPos1 = mm::Vec3::Zero;
	mm::Vec3 QueryPos2 = mm::Vec3::Zero;
	mm::Vec3 ShapePos = mm::Vec3::Zero;
	mm::Vec3 ShapeVector = mm::Vec3::Zero;
	mm::Vec3 SubstepVector = mm::Vec3::Zero;
	mm::Vec2 DecelerationVector = mm::Vec2::Zero;
	float ShapeRadius = 1.0f;
	float ShapeHeight = 2.0f;
	bool bShapeCapsule = false;
	idcoli::ObjChar* MoveObj = nullptr;
	float QueryRadiusSqr = 0.0f;
	float QueryTop = 0.0f;
	float QueryDown = 0.0f;
	uint32 SubstepCount = 0;
	uint32 WallHitCount = 0;
	uint32 FloorGroundHitCount = 0;
	float SubstepLength = 0.0f;
	float SweepContactOffset = 0.0f;
	float Angle = 45.0f;
	float WalkableSlope = 0.0f;
	float Down = 0.05f;
	float Floor = 0.4f;
	bool bAccurate = false;
	bool bExtraAccurate = false;
	bool bDeceleration = false;
	bool bSlide = false;
	bool bLanding = false;
	bool bContactGround = false;
	bool bContactWall = false;
	bool bContactWallLanding = false;
	bool bContactWallStart = false;
	bool bContactWallSlide = false;
	bool bContactWallLandingStart = false;
	bool bStartCheck = false;
	mm::Vec2 WallHitBuffer[HIT_BUFFER_SIZE];
};

MM_NAMESPACE_END()
