#include "MoveQuery.h"

#include "DataBinary.h"
#include "InputUtil.h"
#include "Manager.h"
#include "ObjChar.h"
#include "ObjGrand.h"
#include "ObjGrandChar.h"
#include "Tree.h"

idcoli::MoveQuery::MoveQuery()
{
}

idcoli::MoveQuery::~MoveQuery()
{
}

void idcoli::MoveQuery::SetShapeParams(float InRadius, float InHeight)
{
	ShapeRadius = InRadius;
	ShapeHeight = InHeight;
}

void idcoli::MoveQuery::SetDown(float InDown)
{
	Down = InDown;
}

void idcoli::MoveQuery::SetFloor(float InFloor)
{
	Floor = InFloor;
}

void idcoli::MoveQuery::SetAccurate(bool bInAccurate)
{
	bAccurate = bInAccurate;
}

bool idcoli::MoveQuery::Move(idcoli::ObjChar* InMoveObj, const mm::Vec3& InMoveVector)
{
	mm::Vec3 HitPositionBuffer[HIT_BUFFER_SIZE];
	mm::Vec3 HitNormalBuffer[HIT_BUFFER_SIZE];
	uint32 EdgeBitmap[mm::Bit::GetWordCount<uint32>(HIT_BUFFER_SIZE)];

	if (InMoveObj->IsState(idcoli::ObjState_Deactivate))
	{
		ResultVector = InMoveVector;

		return true;
	}
	else
	{
		MoveObj = InMoveObj;
		Result.IgnoreObj = InMoveObj;

		SetTestResultMany(HIT_BUFFER_SIZE, HitPositionBuffer, HitNormalBuffer, nullptr, nullptr, EdgeBitmap);

		SetupParams(InMoveVector);

		SetOffMaterialPropertyBitmap(InMoveObj->GetOffMaterialPropertyBitmap());

		Down = InMoveObj->GetAdsorption();

		CalcShapeParams(InMoveObj->GetPrimitiveType(), InMoveObj->GetPrimitive());
		CalcCheckParams(MoveVector);

		bSlide = false;

		if (InMoveObj->IsState(idcoli::ObjState_Slide) and not InMoveObj->IsAttr(idcoli::ObjAttr_Landing))
		{
			bSlide = true;
		}

		if (InMoveObj->IsMultiPart())
		{
			return MoveDataObj();
		}
		else
		{
			return MoveShapeObj();
		}
	}
}

bool idcoli::MoveQuery::Move(const mm::Vec3& InPosition, const mm::Vec3& InMoveVector)
{
	mm::Vec3 HitPositionBuffer[HIT_BUFFER_SIZE];
	mm::Vec3 HitNormalBuffer[HIT_BUFFER_SIZE];
	uint32 EdgeBitmap[mm::Bit::GetWordCount<uint32>(HIT_BUFFER_SIZE)];

	MoveObj = nullptr;
	Result.IgnoreObj = nullptr;

	SetTestResultMany(HIT_BUFFER_SIZE, HitPositionBuffer, HitNormalBuffer, nullptr, nullptr, EdgeBitmap);

	SetupParams(InMoveVector);

	ShapePos = InPosition;
	QueryTop = ShapePos.Y + (ShapeRadius * 2.0f);
	QueryRadiusSqr = mm::Math::Sqr(ShapeRadius);

	CalcCheckParams(MoveVector);

	bShapeCapsule = false;
	QueryPos1 = ShapePos + mm::Vec3(0.0f, ShapeRadius, 0.0f);
	QueryPos2 = QueryPos1;

	for (uint32 i = 0; i < SubstepCount; ++i)
	{
		QueryPos1 += SubstepVector;

		if (TestWallCheck() and Result.HitCount)
		{
			WallHitCount = 0;
			bContactWallStart = false;
			bContactWallSlide = false;

			CalcHitBaseParams();
		}
	}

	CalcDownVec();

	if (TestFloorCheck(SubstepVector))
	{
		CalcHitFloorParams(SubstepVector.Y);
	}
	else
	{
		ResultVector = QueryPos1;
	}

	if (CalcBoundsCheck())
	{
		bLanding = true;
		bContactGround = true;
	}

	ResultVector -= ShapePos;

	return bLanding;
}

void idcoli::MoveQuery::SetupParams(const mm::Vec3& InVector)
{
	MoveVector = InVector;
	bLanding = false;
	bContactGround = false;
	bContactWall = false;
	bContactWallLanding = false;
	bContactWallStart = false;
	bContactWallSlide = false;
	bContactWallLandingStart = false;
	bExtraAccurate = false;
	FloorGroundHitCount = 0;
	WalkableSlope = mm::Math::Cos(mm::Math::DegToRad(Angle));

	if (bAccurate and (mm::Math::Abs(MoveVector.X) >= 0.001f or mm::Math::Abs(MoveVector.Z) >= 0.001f))
	{
		DecelerationVector = mm::Vec2::Normalize(-mm::Vec2(MoveVector));
		bDeceleration = true;
	}
	else
	{
		bDeceleration = false;
	}
}

void idcoli::MoveQuery::SetupBaseParams()
{
	QueryRadiusSqr = mm::Math::Sqr(ShapeRadius);
	QueryTop = ShapePos.Y + (ShapeRadius * 2.0f);
	bShapeCapsule = (ShapeHeight - (ShapeRadius * 2.0f)) > 0.01f;

	if (not bShapeCapsule)
	{
		ShapeHeight = ShapeRadius * 2.0f;
	}

	QueryPos1 = ShapePos;
	QueryPos2 = ShapePos;

	if (bShapeCapsule)
	{
		QueryPos2 += ShapeVector;
	}
}

void idcoli::MoveQuery::CalcShapeParams(idcoli::PrimitiveType InPrimitiveType, const idcoli::Primitive& InPrimitive)
{
	idcoli::Primitive::GetShape(ShapePos, ShapeVector, bShapeCapsule, ShapeRadius, ShapeHeight, InPrimitiveType, InPrimitive);
}

void idcoli::MoveQuery::CalcCheckParams(const mm::Vec3& InVector)
{
	SubstepVector = InVector;
	SubstepCount = 1;

	float MoveDistance = mm::Vec3::Length(InVector);

	SweepContactOffset = MoveDistance * 0.5f;

	if (MoveDistance >= 0.01f)
	{
		SubstepCount = mm::Math::Trunc(MoveDistance / ShapeRadius);

		uint32 SubstepMultiplier;

		if (bAccurate)
		{
			if (bExtraAccurate)
			{
				SubstepMultiplier = 8;

				bExtraAccurate = false;
			}
			else
			{
				SubstepMultiplier = 3;
			}
		}
		else
		{
			if (bExtraAccurate)
			{
				SubstepMultiplier = 5;

				bExtraAccurate = false;
			}
			else
			{
				SubstepMultiplier = 2;
			}
		}

		if (not SubstepCount)
		{
			SubstepCount = SubstepMultiplier;
			SubstepVector /= SubstepCount;
		}
		else
		{
			SubstepCount *= SubstepMultiplier;
			SubstepVector /= MoveDistance;
			SubstepVector *= mm::Math::FDiv(MoveDistance, SubstepCount);
		}
	}

	SubstepLength = mm::Vec3::Length(SubstepVector);
}

void idcoli::MoveQuery::CalcDownVec()
{
	QueryPos1.Y -= ShapeRadius;
	QueryDown = ShapeRadius * -2.0f;
	SubstepVector = QueryPos1 - mm::Vec3(0.0f, QueryDown, 0.0f);

	if (MoveVector.Y <= 0.0f)
	{
		if (not bContactWallLanding)
		{
			QueryDown -= Down;

			if (SubstepVector.Y > QueryTop)
			{
				QueryDown += QueryTop - SubstepVector.Y;
			}
		}
	}
	else
	{
		QueryDown = 0.0f;
	}
}

bool idcoli::MoveQuery::CalcBoundsCheck()
{
	idcoli::AABB GrandAABB;
	bool bOutOfBounds = false;

	if (idcoli::Manager::Get().GetGrandAABB(GrandAABB))
	{
		float WorldBottom = GrandAABB.Min.Y - 50.0f;

		if (ResultVector.Y <= WorldBottom)
		{
			ResultVector.Y = WorldBottom;

			bOutOfBounds = true;
		}
	}

	ResultVector.Y += ShapeRadius;

	return bOutOfBounds;
}

bool idcoli::MoveQuery::CalcWallHit(const mm::Vec3& InPosition, const mm::Vec3& InNormal)
{
	if (MoveVector.Y > 0.0f)
	{
		return false;
	}

	mm::Vec2 Vector2D = mm::Vec2(InPosition - QueryPos1);
	float Distance2D = mm::Vec2::Length(Vector2D);

	if (Distance2D < 0.01f)
	{
		if (bStartCheck)
		{
			return false;
		}

		if (WallHitCount)
		{
			return true;
		}
		else
		{
			bContactWallStart = true;

			return false;
		}
	}

	if (bContactWallStart)
	{
		return true;
	}

	mm::Vec2 Dir2D = Vector2D / Distance2D;

	if (InNormal.Y > 0.01f)
	{
		bContactWallSlide = true;
	}

	if (bContactWallSlide)
	{
		float BackCosAngle = mm::Math::Cos(mm::Math::DegToRad(150.0f));

		for (uint32 i = 0; i < WallHitCount; ++i)
		{
			if (mm::Vec2::Dot(Dir2D, WallHitBuffer[i]) < BackCosAngle)
			{
				return true;
			}
		}

		constexpr float BackSideCheckAngle = mm::Math::DegToRad(120.0f);
		float BackSideMaxCosAngle = mm::Math::Cos(BackSideCheckAngle * 0.5f);
		float Angle = mm::Math::ATan2(Dir2D.X, Dir2D.Y);
		mm::Vec2 NormalLeft;
		mm::Vec2 NormalRight;

		mm::Math::SinCos(BackSideCheckAngle - Angle, NormalRight.Y, NormalRight.X);
		mm::Math::SinCos(-BackSideCheckAngle - Angle, NormalLeft.Y, NormalLeft.X);

		bool bBackRight = false;
		bool bBackLeft = false;

		if (WallHitCount > 1)
		{
			for (uint32 i = 0; i < WallHitCount; ++i)
			{
				if (not bBackRight)
				{
					if (mm::Vec2::Cross(WallHitBuffer[i], NormalRight) >= BackSideMaxCosAngle)
					{
						bBackRight = true;
					}
				}

				if (not bBackLeft)
				{
					if (mm::Vec2::Cross(WallHitBuffer[i], NormalLeft) >= BackSideMaxCosAngle)
					{
						bBackLeft = true;
					}
				}

				if (bBackRight and bBackLeft)
				{
					return true;
				}
			}
		}
	}

	if (WallHitCount < HIT_BUFFER_SIZE)
	{
		WallHitBuffer[WallHitCount++] = Dir2D;
	}

	return false;
}

void idcoli::MoveQuery::CalcDeceleration(float& InOutDeceleration, const mm::Vec3& InNormal)
{
	if (bDeceleration)
	{
		InOutDeceleration = mm::Math::Max(InOutDeceleration, mm::Vec2::Dot(DecelerationVector, mm::Vec2(InNormal)));
	}
}

void idcoli::MoveQuery::CalcHitShapeParams()
{
	WallHitCount = 0;

	float ShapeHeightSqrRcp;

	if (bShapeCapsule)
	{
		ShapeHeightSqrRcp = 1.0f / mm::Vec3::LengthSqr(ShapeVector);
	}
	else
	{
		ShapeHeightSqrRcp = 1.0f;
	}

	for (uint32 i = 0; i < Result.HitCount; ++i)
	{
		const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
		const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];
		mm::Vec3 ShapeHitPos = QueryPos1;

		if (bShapeCapsule)
		{
			ShapeHitPos += ShapeVector * mm::Math::Sat(ShapeHeightSqrRcp * mm::Vec3::Dot(HitPosition - QueryPos1, ShapeVector));
		}

		mm::Vec3 HitVector = ShapeHitPos - HitPosition;
		float HitDistanceSqr = mm::Vec3::LengthSqr(HitVector);

		if (HitDistanceSqr <= QueryRadiusSqr)
		{
			float HitDistance = mm::Math::Sqrt(HitDistanceSqr);

			if (HitDistance > 0.001f)
			{
				mm::Vec3 HitDir = mm::Vec3::Normalize(HitVector);

				if (mm::Vec3::Dot(HitDir, HitNormal) > -0.9888f)
				{
					float DepenDistance = (1.0f / HitDistance) * (ShapeRadius - HitDistance);
					mm::Vec3 DepenVector = HitVector * DepenDistance;

					QueryPos1 += DepenVector;
				}
				else
				{
					float DepenDistance = ShapeRadius - HitDistance;
					mm::Vec3 DepenVector = HitNormal * DepenDistance;

					QueryPos1 += DepenVector;
				}
			}
			else
			{
				float DepenDistance = ShapeRadius - HitDistance;
				mm::Vec3 DepenVector = HitVector * DepenDistance;

				QueryPos1 += DepenVector;
			}

			if (not bLanding)
			{
				if (HitNormal.Y > 0.0f)
				{
					bLanding = CalcWallHit(HitPosition, HitNormal);
				}
			}
		}
	}
}

void idcoli::MoveQuery::CalcHitStartParams()
{
	WallHitCount = 0;
	bStartCheck = true;

	bool bHitWallLanding = false;

	for (uint32 i = 0; i < Result.HitCount; ++i)
	{
		const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
		const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];
		bool bEdgeHit = mm::Bit::Test(Result.HitEdgeBitmap, i);

		if (not bHitWallLanding)
		{
			if (HitNormal.Y >= -0.01f and (bEdgeHit or HitNormal.Y <= WalkableSlope))
			{
				bHitWallLanding = CalcWallHit(HitPosition, HitNormal);
			}
		}
	}

	bStartCheck = false;

	if (MoveVector.Y < 0.0f)
	{
		bContactWallLandingStart |= bHitWallLanding;
	}
}

void idcoli::MoveQuery::CalcHitBaseParams()
{
	float TopWithoutCaps = QueryPos1.Y + ShapeHeight - (ShapeRadius * 2.0f);
	mm::Vec3 PrevQueryPos1 = QueryPos1;
	float Deceleration = 0.0f;
	bool bHitWall = false;
	bool bMovingUp = SubstepVector.Y > 0.0f;
	bool bHitWalkableFloor = false;
	bool bHitWallLanding = false;

	for (uint32 i = 0; i < Result.HitCount; ++i)
	{
		const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
		const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];
		bool bEdgeHit = mm::Bit::Test(Result.HitEdgeBitmap, i);

		if (not bMovingUp)
		{
			if (TopWithoutCaps <= HitPosition.Y and HitNormal.Y <= 0.0f)
			{
				CalcDeceleration(Deceleration, HitNormal);

				bHitWall = true;
				bMovingUp = true;
			}
		}

		if (not bEdgeHit and HitNormal.Y > WalkableSlope)
		{
			bHitWalkableFloor = true;
		}

		if (not bHitWallLanding)
		{
			if (HitNormal.Y >= -0.01f and (bEdgeHit or HitNormal.Y <= WalkableSlope))
			{
				bHitWallLanding = CalcWallHit(HitPosition, HitNormal);
			}
		}
	}

	if (MoveObj)
	{
		bContactWallLanding |= bHitWallLanding;
	}

	bool bHitLanding = bHitWallLanding or bHitWalkableFloor;
	bool bAnyEdgeHit = false;
	float QueryBottom = QueryPos1.Y - 0.01f;

	for (uint32 i = 0; i < Result.HitCount; ++i)
	{
		const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
		const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];

		if (mm::Bit::Test(Result.HitEdgeBitmap, i))
		{
			bAnyEdgeHit = true;
		}
		else
		{
			mm::Vec3 ShapeCheckPos = QueryPos1;

			if (bShapeCapsule)
			{
				float HeightWithoutCaps = ShapeHeight - (ShapeRadius * 2.0f);

				ShapeCheckPos.Y += (HeightWithoutCaps * mm::Math::Sat(((HitPosition.Y - QueryPos1.Y) * HeightWithoutCaps) / mm::Math::Sqr(HeightWithoutCaps)));
			}

			mm::Vec3 HitVector = ShapeCheckPos - HitPosition;
			float HitDistanceSqr = mm::Vec3::LengthSqr(HitVector);

			if (HitDistanceSqr <= QueryRadiusSqr)
			{
				float HitDistance = mm::Math::Sqrt(HitDistanceSqr);

				if (bMovingUp or bContactWallLanding)
				{
					if (HitNormal.Y < WalkableSlope)
					{
						CalcDeceleration(Deceleration, HitNormal);

						bHitWall = true;
					}

					float DepenDistance = ShapeRadius - HitDistance;
					mm::Vec3 DepenVector = HitNormal * DepenDistance;

					QueryPos1 += DepenVector;
				}
				else
				{
					float DepenDistance;

					if (HitDistance > 0.001f)
					{
						DepenDistance = (ShapeRadius - HitDistance) / HitDistance;
					}
					else
					{
						DepenDistance = ShapeRadius - HitDistance;
					}

					mm::Vec3 DepenVector = HitVector * DepenDistance;

					if (HitNormal.Y > WalkableSlope)
					{
						if (bSlide)
						{
							QueryPos1 += DepenVector;
						}
						else
						{
							QueryPos1.Y += DepenVector.Y;
						}
					}
					else
					{
						CalcDeceleration(Deceleration, HitNormal);

						if (bSlide or QueryBottom <= HitPosition.Y or ((QueryPos1.Y - ShapeRadius) + Floor) < HitPosition.Y)
						{
							QueryPos1 += DepenVector;
						}
						else
						{
							QueryPos1.Y += DepenVector.Y;
						}

						bHitWall = true;
					}
				}
			}
		}
	}

	if (bAnyEdgeHit)
	{
		for (uint32 i = 0; i < Result.HitCount; ++i)
		{
			const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
			const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];

			if (mm::Bit::Test(Result.HitEdgeBitmap, i))
			{
				mm::Vec3 ShapeCheckPos = QueryPos1;

				if (bShapeCapsule)
				{
					float HeightWithoutCaps = ShapeHeight - (ShapeRadius * 2.0f);

					ShapeCheckPos.Y += (HeightWithoutCaps * mm::Math::Sat(((HitPosition.Y - QueryPos1.Y) * HeightWithoutCaps) / mm::Math::Sqr(HeightWithoutCaps)));
				}

				mm::Vec3 HitVector = ShapeCheckPos - HitPosition;
				float HitDistanceSqr = mm::Vec3::LengthSqr(HitVector);

				if (HitDistanceSqr <= QueryRadiusSqr)
				{
					float HitDistance = mm::Math::Sqrt(HitDistanceSqr);
					float DepenDistance;

					if (HitDistance > 0.001f)
					{
						DepenDistance = (ShapeRadius - HitDistance) / HitDistance;
					}
					else
					{
						DepenDistance = ShapeRadius - HitDistance;
					}

					mm::Vec3 DepenVector = HitVector * DepenDistance;

					if (bMovingUp or bContactWallLanding)
					{
						if (((QueryPos1.Y - ShapeRadius) + Floor) < HitPosition.Y)
						{
							CalcDeceleration(Deceleration, HitNormal);

							bHitWall = true;
						}

						QueryPos1 += DepenVector;
					}
					else
					{
						if (((QueryPos1.Y - ShapeRadius) + Floor) < HitPosition.Y)
						{
							QueryPos1 += DepenVector;

							bHitWall = true;
						}
						else if (bSlide)
						{
							QueryPos1 += DepenVector;
						}
						else
						{
							QueryPos1.Y += DepenVector.Y;
						}
					}
				}
			}
		}
	}

	if (Deceleration > 0.0f)
	{
		float DecelerationFactor = mm::Math::Min(((1.0f - Deceleration) + 3.0f) * 0.25f, 1.0f);

		SubstepVector.X *= DecelerationFactor;
		SubstepVector.Z *= DecelerationFactor;
	}

	bContactWall |= bHitWall;

	if (bContactWallLanding and SubstepVector.Y < 0.0f)
	{
		SubstepVector.Y = 0.0f;
	}

	QueryPos2 += (QueryPos1 - PrevQueryPos1);

	bLanding |= bHitLanding;
	bContactGround |= bHitLanding;
}

void idcoli::MoveQuery::CalcHitFloorParams(float InTop)
{
	bool bStepUp = false;
	float StepUpHeight = QueryPos1.Y;
	bool bHitLanding = false;
	bool bHitGround = false;

	if (Result.HitCount)
	{
		bool bHitCeiling = false;

		for (uint32 i = 0; i < Result.HitCount; ++i)
		{
			const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
			const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];

			if (HitNormal.Y < 0.0f)
			{
				if (HitPosition.Y < InTop and HitPosition.Y > QueryPos1.Y)
				{
					InTop = HitPosition.Y;

					bHitCeiling = true;
				}
			}
		}

		if (bHitCeiling)
		{
			InTop += 0.1f;
		}

		for (uint32 i = 0; i < Result.HitCount; ++i)
		{
			const mm::Vec3& HitPosition = Result.HitPositionBuffer[i];
			const mm::Vec3& HitNormal = Result.HitNormalBuffer[i];

			if (HitNormal.Y > 0.0f)
			{
				if (HitPosition.Y >= QueryPos1.Y and HitPosition.Y < (QueryPos1.Y + (ShapeRadius * 2.0f)))
				{
					StepUpHeight = mm::Math::Max(StepUpHeight, HitPosition.Y);

					if (HitNormal.Y > WalkableSlope)
					{
						bHitGround |= i < FloorGroundHitCount;
						bHitLanding = true;
					}

					bStepUp = true;
				}
				else if (HitPosition.Y < InTop)
				{
					if (HitNormal.Y > WalkableSlope)
					{
						bHitGround |= i < FloorGroundHitCount;
						bHitLanding = true;
					}
				}
			}
		}
	}

	ResultVector = QueryPos1;

	if (bStepUp)
	{
		ResultVector.Y = StepUpHeight;
	}

	if (MoveVector.Y <= 0.01f)
	{
		bLanding |= bHitLanding;
		bContactGround |= bHitGround;
	}
}

bool idcoli::MoveQuery::MoveShapeObj()
{
	SetupBaseParams();

	mm::Vec3 BaseQueryPos1 = QueryPos1;
	mm::Vec3 BaseQueryPos2 = QueryPos2;

	bool bCollisionGround = MoveObj->IsState(idcoli::ObjState_CollisionGround);
	bool bCollisionChar = MoveObj->IsState(idcoli::ObjState_CollisionChar);
	bool bHitShape = false;

	for (uint32 i = 0; i < SubstepCount; ++i)
	{
		QueryPos1 += SubstepVector;
		QueryPos2 += SubstepVector;

		if (TestWall(false, bCollisionChar, false, idcoli::CheckType_WallShape) and Result.HitCount)
		{
			CalcHitShapeParams();

			bHitShape = true;
		}
	}

	if (bHitShape)
	{
		if (bAccurate)
		{
			bExtraAccurate = true;
		}

		CalcCheckParams(QueryPos1 - BaseQueryPos1);
	}

	QueryPos1 = BaseQueryPos1;
	QueryPos2 = BaseQueryPos2;

	if (bAccurate)
	{
		mm::Vec3 Offset = ((SubstepVector * SubstepCount) - mm::Vec3(0.0f, Down, 0.0f)) * 0.5f;

		QueryPos1 += Offset;
		QueryPos2 += Offset;

		if (TestWall(bCollisionGround, false, bCollisionGround, idcoli::CheckType_WallBase) and Result.HitCount)
		{
			CalcHitStartParams();

			bExtraAccurate = true;

			CalcCheckParams(SubstepVector * SubstepCount);
		}
	}

	QueryPos1 = BaseQueryPos1;
	QueryPos2 = BaseQueryPos2;

	for (uint32 i = 0; i < SubstepCount; ++i)
	{
		mm::Vec3 PrevQueryPos1 = QueryPos1;
		mm::Vec3 PrevQueryPos2 = QueryPos2;

		QueryPos1 += SubstepVector;
		QueryPos2 += SubstepVector;

		WallHitCount = 0;
		bContactWallStart = false;
		bContactWallSlide = false;

		if (TestWall(false, bCollisionChar, bCollisionGround, idcoli::CheckType_WallBase) and Result.HitCount)
		{
			CalcHitBaseParams();

			mm::Vec3 MovedVector = QueryPos1 - PrevQueryPos1;

			QueryPos1 = PrevQueryPos1 + MovedVector;
			QueryPos2 = PrevQueryPos2 + MovedVector;
		}

		if (TestWall(bCollisionGround, false, false, idcoli::CheckType_WallBase) and Result.HitCount)
		{
			CalcHitBaseParams();
		}
	}

	CalcDownVec();

	if (TestFloor(SubstepVector, idcoli::CheckType_Floor))
	{
		CalcHitFloorParams(SubstepVector.Y);
	}
	else
	{
		ResultVector = QueryPos1;
	}

	bool bOutOfBounds = CalcBoundsCheck();

	MoveObj->SetAttr(idcoli::ObjAttr_OutOfBounds, bOutOfBounds);

	if (bOutOfBounds)
	{
		bLanding = true;
		bContactGround = true;
	}

	ResultVector -= ShapePos;

	bLanding |= bContactWallLandingStart;
	bContactGround |= bContactWallLandingStart;

	MoveObj->SetAttr(idcoli::ObjAttr_Landing, bLanding);
	MoveObj->SetAttr(idcoli::ObjAttr_ContactGround, bContactGround);
	MoveObj->SetAttr(idcoli::ObjAttr_ContactWall, bContactWall);

	return bLanding;
}

bool idcoli::MoveQuery::MoveDataObj()
{
	const idcoli::bin::ColliderHeader* BinData = MoveObj->GetBinData();
	const idcoli::bin::Collider* BinCollider = MoveObj->GetBinCollider();
	bool bCollisionGround = MoveObj->IsState(idcoli::ObjState_CollisionGround);
	bool bCollisionChar = MoveObj->IsState(idcoli::ObjState_CollisionChar);

	if (BinCollider->ShapePartIndicesCount)
	{
		mm::Vec3 MovedVector = mm::Vec3::Zero;

		for (uint32 i = 0; i < SubstepCount; ++i)
		{
			MovedVector += SubstepVector;

			for (uint32 j = 0; j < BinCollider->ShapePartIndicesCount; ++j)
			{
				uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->ShapePartIndicesOffset, j);
				const idcoli::DataPart& Part = MoveObj->GetPart(PartIndex);

				CalcShapeParams(Part.PrimitiveType, Part.Primitive);

				ShapePos += MovedVector;

				SetupBaseParams();

				if (TestWall(false, bCollisionChar, false, idcoli::CheckType_WallShape) and Result.HitCount)
				{
					CalcHitShapeParams();
				}

				MovedVector += (QueryPos1 - ShapePos);
			}
		}

		CalcCheckParams(MovedVector);
	}

	if (BinCollider->SubBasePartIndicesCount)
	{
		mm::Vec3 PrevMoveVector = SubstepVector * SubstepCount;
		mm::Vec3 MovedVector = mm::Vec3::Zero;

		for (uint32 i = 0; i < BinCollider->SubBasePartIndicesCount; ++i)
		{
			uint16 PartIndex = *mm::Mem::Offset<uint16>(BinData, BinCollider->SubBasePartIndicesOffset, i);
			const idcoli::DataPart& Part = MoveObj->GetPart(PartIndex);

			CalcShapeParams(Part.PrimitiveType, Part.Primitive);

			mm::Vec3 NewMoveVector = PrevMoveVector + Part.Primitive.SubBase.Move;

			ShapePos -= Part.Primitive.SubBase.Move;

			SetupBaseParams();
			CalcCheckParams(NewMoveVector);

			mm::Vec3 QueryEndPos = QueryPos1 + (SubstepVector * SubstepCount);

			for (uint32 j = 0; j < SubstepCount; ++j)
			{
				QueryPos1 += SubstepVector;
				QueryPos2 += SubstepVector;

				WallHitCount = 0;
				bContactWallStart = false;
				bContactWallSlide = false;

				if (TestWall(bCollisionGround, bCollisionChar, bCollisionGround, idcoli::CheckType_WallBase) and Result.HitCount)
				{
					CalcHitBaseParams();
				}
			}

			MovedVector += (QueryPos1 - QueryEndPos);
		}

		CalcCheckParams(PrevMoveVector + MovedVector);
	}

	CalcShapeParams(MoveObj->GetPrimitiveType(), MoveObj->GetPrimitive());
	SetupBaseParams();

	mm::Vec3 BaseQueryPos1 = QueryPos1;
	mm::Vec3 BaseQueryPos2 = QueryPos2;

	if (bAccurate)
	{
		mm::Vec3 Offset = ((SubstepVector * SubstepCount) - mm::Vec3(0.0f, Down, 0.0f)) * 0.5f;

		QueryPos1 += Offset;
		QueryPos2 += Offset;

		if (TestWall(bCollisionGround, false, bCollisionGround, idcoli::CheckType_WallBase) and Result.HitCount)
		{
			CalcHitStartParams();

			bExtraAccurate = true;

			CalcCheckParams(SubstepVector * SubstepCount);
		}
	}

	QueryPos1 = BaseQueryPos1;
	QueryPos2 = BaseQueryPos2;

	for (uint32 i = 0; i < SubstepCount; ++i)
	{
		mm::Vec3 PrevQueryPos1 = QueryPos1;
		mm::Vec3 PrevQueryPos2 = QueryPos2;

		QueryPos1 += SubstepVector;
		QueryPos2 += SubstepVector;

		WallHitCount = 0;
		bContactWallStart = false;
		bContactWallSlide = false;

		if (TestWall(false, bCollisionChar, bCollisionGround, idcoli::CheckType_WallBase) and Result.HitCount)
		{
			CalcHitBaseParams();

			mm::Vec3 MovedVector = QueryPos1 - PrevQueryPos1;

			QueryPos1 = PrevQueryPos1 + MovedVector;
			QueryPos2 = PrevQueryPos2 + MovedVector;
		}

		if (TestWall(bCollisionGround, false, false, idcoli::CheckType_WallBase) and Result.HitCount)
		{
			CalcHitBaseParams();
		}
	}

	CalcDownVec();

	if (TestFloor(SubstepVector, idcoli::CheckType_Floor))
	{
		CalcHitFloorParams(SubstepVector.Y);
	}
	else
	{
		ResultVector = QueryPos1;
	}

	bool bOutOfBounds = CalcBoundsCheck();

	MoveObj->SetAttr(idcoli::ObjAttr_OutOfBounds, bOutOfBounds);

	if (bOutOfBounds)
	{
		bLanding = true;
		bContactGround = true;
	}

	ResultVector -= ShapePos;

	bLanding |= bContactWallLandingStart;
	bContactGround |= bContactWallLandingStart;

	MoveObj->SetAttr(idcoli::ObjAttr_Landing, bLanding);
	MoveObj->SetAttr(idcoli::ObjAttr_ContactGround, bContactGround);
	MoveObj->SetAttr(idcoli::ObjAttr_ContactWall, bContactWall);

	return bLanding;
}

bool idcoli::MoveQuery::TestWall(bool bInGrand, bool bInChar, bool bInGrandChar, idcoli::CheckType InCheckType)
{
	Reset();

	bool bAnyHit = false;

	if (bShapeCapsule)
	{
		idcoli::Input Input = idcoli::InputUtil::MakeCapsule(QueryPos1, QueryPos2, ShapeRadius);

		Input.MinSizeSqr = MinSizeSqr;

		if (bInGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				bAnyHit |= GrandObj->TestWallCapsule(Result, Input, false);
			}
		}

		if (bInGrandChar)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				bAnyHit |= GrandObj->TestWallCapsule(Result, Input, true);
			}

			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				bAnyHit |= GrandCharObj->TestWallCapsule(Result, Input);
			}
		}

		if (bInChar)
		{
			idcoli::SweepIterator Iter = MoveObj->SweeepIterStart(0, SweepContactOffset);

			while (idcoli::ObjChar* IterObj = MoveObj->SweepIterNext(Iter))
			{
				bAnyHit |= IterObj->TestTypeCapsule(Result, Input, InCheckType);
			}
		}
	}
	else
	{
		idcoli::Input Input = idcoli::InputUtil::MakeSphere(QueryPos1, ShapeRadius);

		Input.MinSizeSqr = MinSizeSqr;

		if (bInGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				bAnyHit |= GrandObj->TestWallSphere(Result, Input, false);
			}
		}

		if (bInGrandChar)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				bAnyHit |= GrandObj->TestWallSphere(Result, Input, true);
			}

			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				bAnyHit |= GrandCharObj->TestWallSphere(Result, Input);
			}
		}

		if (bInChar)
		{
			idcoli::SweepIterator Iter = MoveObj->SweeepIterStart(0, SweepContactOffset);

			while (idcoli::ObjChar* IterObj = MoveObj->SweepIterNext(Iter))
			{
				bAnyHit |= IterObj->TestTypeSphere(Result, Input, InCheckType);
			}
		}
	}

	return bAnyHit;
}

bool idcoli::MoveQuery::TestFloor(const mm::Vec3& InPos, idcoli::CheckType InCheckType)
{
	if (QueryDown == 0.0f)
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < 2; ++i)
	{
		Reset();

		mm::Vec3 LineStart;
		mm::Vec3 LineEnd;

		if (i)
		{
			LineStart = InPos + mm::Vec3(0.01f, 0.0f, 0.01f);
		}
		else
		{
			LineStart = InPos;
		}

		LineEnd = LineStart + mm::Vec3(0.0f, QueryDown - 0.05f, 0.0f);

		idcoli::Input Input = idcoli::InputUtil::MakeLine(LineStart, LineEnd);

		Input.MinSizeSqr = MinSizeSqr;

		if (MoveObj->IsState(idcoli::ObjState_CollisionGround))
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				bAnyHit |= GrandObj->TestLine(Result, Input);
			}

			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				bAnyHit |= GrandCharObj->TestLine(Result, Input);
			}
		}

		if (bAnyHit)
		{
			FloorGroundHitCount = Result.HitCount;
		}

		if (MoveObj->IsState(idcoli::ObjState_CollisionChar))
		{
			idcoli::SweepIterator Iter = MoveObj->SweeepIterStart(0, SweepContactOffset);

			while (idcoli::ObjChar* IterObj = MoveObj->SweepIterNext(Iter))
			{
				bAnyHit |= IterObj->TestTypeLine(Result, Input, InCheckType);
			}
		}

		if (bAnyHit)
		{
			break;
		}
	}

	return bAnyHit;
}

bool idcoli::MoveQuery::TestWallCheck()
{
	Reset();

	idcoli::Input Input = idcoli::InputUtil::MakeSphere(QueryPos1, ShapeRadius);

	Input.MinSizeSqr = MinSizeSqr;

	bool bAnyHit = false;

	if (bTestGrand)
	{
		for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
		{
			bAnyHit |= GrandObj->TestSphere(Result, Input, true);
		}
	}

	if (bTestGrandChar)
	{
		for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
		{
			bAnyHit |= GrandCharObj->TestWallSphere(Result, Input);
		}
	}

	if (bTestChar)
	{
		idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
		idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

		while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
		{
			bAnyHit |= IterObj->TestResultSphere(Result, Input);
		}
	}

	return bAnyHit;
}

bool idcoli::MoveQuery::TestFloorCheck(const mm::Vec3& InPos)
{
	if (QueryDown == 0.0f)
	{
		return false;
	}

	bool bAnyHit = false;

	for (uint32 i = 0; i < 2; ++i)
	{
		Reset();

		mm::Vec3 LineStart;
		mm::Vec3 LineEnd;

		if (i)
		{
			LineStart = InPos + mm::Vec3(0.02f, 0.0f, 0.04f);
			LineEnd = LineStart + mm::Vec3(0.0f, QueryDown - 0.01f, 0.0f);
		}
		else
		{
			LineStart = InPos;
			LineEnd = InPos + mm::Vec3(-0.03f, QueryDown - 0.01f, -0.02f);
		}

		idcoli::Input Input = idcoli::InputUtil::MakeLine(LineStart, LineEnd);

		Input.MinSizeSqr = MinSizeSqr;

		if (bTestGrand)
		{
			for (idcoli::ObjGrand* GrandObj : idcoli::Manager::Get().GetGrandObjects())
			{
				bAnyHit |= GrandObj->TestLine(Result, Input);
			}
		}

		if (bTestGrandChar)
		{
			for (idcoli::ObjGrandChar* GrandCharObj : idcoli::Manager::Get().GetGrandCharObjects())
			{
				bAnyHit |= GrandCharObj->TestLine(Result, Input);
			}
		}

		if (bAnyHit)
		{
			FloorGroundHitCount = Result.HitCount;
		}

		if (bTestChar)
		{
			idcoli::Tree* CharacterTree = idcoli::Manager::Get().GetCharacterTree();
			idcoli::TreeIterator Iter = CharacterTree->IterStart(Input.AABB);

			while (idcoli::ObjChar* IterObj = CharacterTree->IterNext<idcoli::ObjChar>(Iter))
			{
				bAnyHit |= IterObj->TestResultLine(Result, Input);
			}
		}

		if (bAnyHit)
		{
			break;
		}
	}

	return bAnyHit;
}

const mm::Vec3& idcoli::MoveQuery::GetMoveVector() const
{
	return ResultVector;
}
