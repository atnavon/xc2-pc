#include "Primitive.h"

#include "DataBinary.h"
#include "Obj.h"
#include "ObjGrandChar.h"
#include "Query.h"

static constexpr float INVERTED_RESULT_DIST_MAX = 4.0f;

static void InitBox(idcoli::PrimitiveBox& InBox, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	InBox.Scale = mm::Mat44::Length(InMatrix);
	InBox.ScaleRcp = 1.0f / InBox.Scale;
	InBox.Center = mm::Mat44::GetTranslation(InMatrix);
	InBox.Size = InSize;
	InBox.RotationScaleMatrix = mm::Mat44::RotationMatrix(InMatrix);
	InBox.InvRotationScaleMatrix = mm::Mat44::Invert(InBox.RotationScaleMatrix);

	mm::Vec3 Corners[8];

	mm::Math::GetBoxCornersSize(Corners, InBox.Size);

	idcoli::AABB::Invalidate(InBox.AABB);

	for (uint32 i = 0; i < mm::CountOf(Corners); ++i)
	{
		idcoli::AABB::AddPoint(InBox.AABB, mm::Mat44::TransformDir(InBox.RotationScaleMatrix, Corners[i]));
	}

	idcoli::AABB::Translate(InBox.AABB, InBox.Center);
}

static void InitCapsule(idcoli::PrimitiveCapsule& InCapsule)
{
	InCapsule.Vector = InCapsule.Top - InCapsule.Bottom;
	InCapsule.HeightSqr = mm::Vec3::LengthSqr(InCapsule.Vector);
	InCapsule.HeightSqrRcp = 1.0f / InCapsule.HeightSqr;

	idcoli::AABB::CreateSphere(InCapsule.AABB, InCapsule.Bottom, InCapsule.Radius);
	idcoli::AABB::AddSphere(InCapsule.AABB, InCapsule.Top, InCapsule.Radius);
}

static void HitCheck(idcoli::Result& InResult)
{
	if (InResult.UserCallback)
	{
		InResult.UserCallback->HitCheck(InResult.QueryObjUserData);
	}
}

static void HitResult(idcoli::Result& InResult, const mm::Vec3& InPosition, const mm::Vec3& InNormal, float InDistance, bool bInBack)
{
	if (InResult.Type == idcoli::ResultType_ResultMany)
	{
		if (InResult.HitCount < InResult.HitBufferSize)
		{
			if (InResult.HitPositionBuffer)
			{
				InResult.HitPositionBuffer[InResult.HitCount] = InPosition;
			}

			if (InResult.HitNormalBuffer)
			{
				InResult.HitNormalBuffer[InResult.HitCount] = InNormal;
			}

			if (InResult.HitForceBuffer)
			{
				InResult.HitForceBuffer[InResult.HitCount] = mm::Vec3::Zero;
			}

			if (InResult.HitMaterialBuffer)
			{
				InResult.HitMaterialBuffer[InResult.HitCount] = InResult.QueryObj->GetMaterial();
			}

			InResult.HitCount++;
			InResult.bHit = true;
		}

		if (InResult.UserCallback)
		{
			idcoli::Hit Hit;

			Hit.Position = InPosition;
			Hit.Normal = InNormal;
			Hit.Force = mm::Vec3::Zero;
			Hit.Material = InResult.QueryObj->GetMaterial();

			InResult.UserCallback->HitResult(InResult.QueryObjUserData, Hit);
		}
	}
	else
	{
		if (bInBack)
		{
			if (InDistance >= InResult.BackHitDistance)
			{
				return;
			}

			InResult.BackHit.Position = InPosition;
			InResult.BackHit.Normal = InNormal;
			InResult.BackHit.Force = mm::Vec3::Zero;
			InResult.BackHit.Material = InResult.QueryObj->GetMaterial();
			InResult.BackHitDistance = InDistance;
			InResult.BackHitUserData = InResult.QueryObjUserData;
			InResult.bBackHit = true;
		}
		else
		{
			if (InDistance >= InResult.HitDistance)
			{
				return;
			}

			InResult.Hit.Position = InPosition;
			InResult.Hit.Normal = InNormal;
			InResult.Hit.Force = mm::Vec3::Zero;
			InResult.Hit.Material = InResult.QueryObj->GetMaterial();
			InResult.HitDistance = InDistance;
			InResult.HitUserData = InResult.QueryObjUserData;
			InResult.bHit = true;
		}
	}
}

static void HitResultBox(idcoli::Result& InResult, const idcoli::PrimitiveBox& InBox, const mm::Vec3& InLocalBoxDir, float InBoxDistance, const mm::Vec3& InCenter, float InRadius, bool bInInvert)
{
	mm::Vec3 WorldBoxDir = mm::Mat44::TransformDir(InBox.RotationScaleMatrix, InLocalBoxDir);
	mm::Vec3 HitNormal = mm::Vec3::Normalize(WorldBoxDir);
	mm::Vec3 HitVector = (HitNormal * InRadius) - (WorldBoxDir * InBoxDistance);
	mm::Vec3 HitPosition = InCenter - HitVector;
	float HitDistance = mm::Vec3::Length(HitVector);

	if (bInInvert)
	{
		HitNormal = -HitNormal;
	}

	HitResult(InResult, HitPosition, HitNormal, HitDistance, false);
}

static bool TestSphereSphereImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveSphere& InSphere, const idcoli::PrimitiveSphere& InHitSphere)
{
	mm::Vec3 SphereToSphere = InSphere.Center - InHitSphere.Center;
	float ClosestDistanceSqr = mm::Vec3::LengthSqr(SphereToSphere);

	if (ClosestDistanceSqr > mm::Math::Sqr(InSphere.Radius + InHitSphere.Radius))
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		mm::Vec3 HitPosition;
		mm::Vec3 HitNormal;
		float HitDistance;

		if (ClosestDistanceSqr > MM_SMALL_FLOAT)
		{
			float ClosestDistance = mm::Math::Sqrt(ClosestDistanceSqr);
			float HitAlpha = InHitSphere.Radius;

			if (ClosestDistance <= InHitSphere.Radius)
			{
				HitAlpha = ClosestDistance - InSphere.Radius * 0.4f;
			}

			HitNormal = SphereToSphere / ClosestDistance;
			HitPosition = InHitSphere.Center + HitNormal * HitAlpha;
			HitDistance = ClosestDistance - InSphere.Radius;
		}
		else
		{
			HitNormal = mm::Vec3::UnitZ;
			HitPosition = InHitSphere.Center + HitNormal * InHitSphere.Radius * 0.5f;
			HitDistance = 0.0f;
		}

		HitResult(InResult, HitPosition, HitNormal, HitDistance, false);
	}

	return true;
}

static bool TestSphereBoxImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveSphere& InSphere, const idcoli::PrimitiveBox& InHitBox)
{
	if (not idcoli::AABB::IntersectsSphere(InHitBox.AABB, InSphere.Center, InSphere.Radius))
	{
		return false;
	}

	float Radius = InSphere.Radius * InHitBox.ScaleRcp;
	mm::Vec3 Vector = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, InSphere.Center - InHitBox.Center);
	mm::Vec3 Offset;
	uint32 InAxisCount = 0;

	for (uint32 i = 0; i < 3; ++i)
	{
		if (Vector[i] > InHitBox.Size[i])
		{
			Offset[i] = InHitBox.Size[i];
		}
		else if (Vector[i] < -InHitBox.Size[i])
		{
			Offset[i] = -InHitBox.Size[i];
		}
		else
		{
			Offset[i] = Vector[i];
			InAxisCount++;
		}
	}

	if (InAxisCount == 3)
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			float BestDistance = FLT_MAX;
			uint32 BestAxis = 0;

			for (uint32 i = 0; i < 3; ++i)
			{
				float Distance;

				if (Vector[i] > 0.0f)
				{
					Distance = InHitBox.Size[i] - Vector[i];
				}
				else
				{
					Distance = InHitBox.Size[i] + Vector[i];
				}

				if (Distance < BestDistance)
				{
					BestAxis = i;
					BestDistance = Distance;
				}
			}

			mm::Vec3 HitDir = mm::Vec3::Zero;

			HitDir[BestAxis] = mm::Math::Sign(Vector[BestAxis]);

			HitResultBox(InResult, InHitBox, HitDir, Radius * 0.9, InSphere.Center, InSphere.Radius, false);
		}

		return true;
	}

	mm::Vec3 HitDir = Vector - Offset;
	float HitDistSqr = mm::Vec3::LengthSqr(HitDir);

	if (HitDistSqr < mm::Math::Sqr(Radius))
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			float HitDist;

			if (mm::Math::IsNearlyZero(HitDistSqr))
			{
				HitDist = 0.0f;
				HitDir = mm::Vec3::UnitZ;
			}
			else
			{
				HitDist = mm::Math::Sqrt(HitDistSqr);
				HitDir /= HitDist;
			}

			HitResultBox(InResult, InHitBox, HitDir, Radius - HitDist, InSphere.Center, InSphere.Radius, false);
		}

		return true;
	}

	return false;
}

static bool TestSphereCapsuleImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveSphere& InSphere, const idcoli::PrimitiveCapsule& InHitCapsule)
{
	if (not idcoli::AABB::IntersectsSphere(InHitCapsule.AABB, InSphere.Center, InSphere.Radius))
	{
		return false;
	}

	mm::Vec3 CapsuleToSphere = InSphere.Center - InHitCapsule.Bottom;
	float CapsuleAlpha = mm::Math::Sat(InHitCapsule.HeightSqrRcp * mm::Vec3::Dot(CapsuleToSphere, InHitCapsule.Vector));
	mm::Vec3 ClosestVector = CapsuleToSphere - (InHitCapsule.Vector * CapsuleAlpha);
	float ClosestDistanceSqr = mm::Vec3::LengthSqr(ClosestVector);

	if (ClosestDistanceSqr > mm::Math::Sqr(InSphere.Radius + InHitCapsule.Radius))
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		mm::Vec3 HitPosition;
		mm::Vec3 HitNormal;
		float HitDistance;

		if (ClosestDistanceSqr > MM_SMALL_FLOAT)
		{
			float ClosestDistance = mm::Math::Sqrt(ClosestDistanceSqr);
			float HitAlpha = InHitCapsule.Radius;

			if (ClosestDistance <= InHitCapsule.Radius)
			{
				HitAlpha = ClosestDistance - InSphere.Radius * 0.4f;
			}

			HitNormal = ClosestVector / ClosestDistance;
			HitPosition = InHitCapsule.Bottom + InHitCapsule.Vector * CapsuleAlpha + HitNormal * HitAlpha;
			HitDistance = ClosestDistance - InSphere.Radius;
		}
		else
		{
			HitNormal = mm::Vec3::UnitZ;
			HitPosition = InHitCapsule.Bottom + InHitCapsule.Vector * CapsuleAlpha + HitNormal * InHitCapsule.Radius * 0.5f;
			HitDistance = 0.0f;
		}

		HitResult(InResult, HitPosition, HitNormal, HitDistance, false);
	}

	return true;
}

static bool TestSphereInvertedBoxImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveSphere& InSphere, const idcoli::PrimitiveBox& InHitBox)
{
	if (not idcoli::AABB::IntersectsSphere(InHitBox.AABB, InSphere.Center, InSphere.Radius))
	{
		return false;
	}

	mm::Vec3 Vector = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, InSphere.Center - InHitBox.Center);
	float Radius = InSphere.Radius * InHitBox.ScaleRcp;
	mm::Vec3 Offset;

	for (uint32 i = 0; i < 3; ++i)
	{
		float SizeMax = InHitBox.Size[i];

		if (not bInCheck)
		{
			SizeMax += INVERTED_RESULT_DIST_MAX * InHitBox.ScaleRcp;
		}

		if (Vector[i] > SizeMax or Vector[i] < -SizeMax)
		{
			return false;
		}

		if (Vector[i] >= 0.0f)
		{
			if (Vector[i] > InHitBox.Size[i])
			{
				Offset[i] = Vector[i] + (Radius * 0.75f);
			}
			else
			{
				Offset[i] = InHitBox.Size[i];
			}
		}
		else
		{
			if (Vector[i] < -InHitBox.Size[i])
			{
				Offset[i] = Vector[i] - (Radius * 0.75f);
			}
			else
			{
				Offset[i] = -InHitBox.Size[i];
			}
		}
	}

	bool bHit = false;

	for (uint32 i = 0; i < 3; ++i)
	{
		mm::Vec3 HitVector = mm::Vec3::Zero;

		HitVector[i] = Vector[i] - Offset[i];

		float HitDistanceSqr = mm::Vec3::LengthSqr(HitVector);

		if (HitDistanceSqr <= mm::Math::Sqr(Radius) and HitDistanceSqr > MM_SMALL_FLOAT)
		{
			if (not bInCheck)
			{
				float HitDistance = mm::Math::Sqrt(HitDistanceSqr);

				HitResultBox(InResult, InHitBox, HitVector / HitDistance, Radius - HitDistance, InSphere.Center, InSphere.Radius, false);
			}

			bHit = true;
		}
	}

	if (bInCheck and bHit)
	{
		HitCheck(InResult);
	}

	return bHit;
}

static bool TestSphereInvertedCapsuleImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveSphere& InSphere, const idcoli::PrimitiveCapsule& InHitCapsule)
{
	if (not idcoli::AABB::IntersectsSphere(InHitCapsule.AABB, InSphere.Center, InSphere.Radius))
	{
		return false;
	}

	mm::Vec3 BottomVector = InSphere.Center - InHitCapsule.Bottom;
	float ClosestAlpha = mm::Math::Sat(InHitCapsule.HeightSqrRcp * mm::Vec3::Dot(BottomVector, InHitCapsule.Vector));
	mm::Vec3 ClosestVector = BottomVector - (InHitCapsule.Vector * ClosestAlpha);
	float ClosestDistanceSqr = mm::Vec3::LengthSqr(ClosestVector);

	if (ClosestDistanceSqr > mm::Math::Sqr(InHitCapsule.Radius))
	{
		if (not bInCheck and ClosestDistanceSqr <= mm::Math::Sqr(InHitCapsule.Radius + INVERTED_RESULT_DIST_MAX))
		{
			mm::Vec3 HitNormal = -mm::Vec3::Normalize(ClosestVector);
			float HitDistance = InSphere.Radius * 0.75f;
			mm::Vec3 HitPosition = InSphere.Center - (HitNormal * HitDistance);

			HitResult(InResult, HitPosition, HitNormal, HitDistance, false);

			return true;
		}

		return false;
	}

	if (ClosestDistanceSqr <= MM_SMALL_FLOAT)
	{
		return false;
	}

	mm::Vec3 HitPosition = InHitCapsule.Bottom + ((InHitCapsule.Vector * ClosestAlpha) + (mm::Vec3::Normalize(ClosestVector) * InHitCapsule.Radius));
	mm::Vec3 HitVector = InSphere.Center - HitPosition;
	float SphereDistanceSqr = mm::Vec3::LengthSqr(HitVector);

	if (SphereDistanceSqr > mm::Math::Sqr(InSphere.Radius))
	{
		return false;
	}

	if (SphereDistanceSqr <= MM_SMALL_FLOAT)
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		float HitDistance = mm::Math::Sqrt(SphereDistanceSqr);
		mm::Vec3 HitNormal = HitVector / HitDistance;

		HitResult(InResult, HitPosition, HitNormal, HitDistance - InSphere.Radius, false);
	}

	return true;
}

static bool TestCapsuleSphereImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveCapsule& InCapsule, const idcoli::PrimitiveSphere& InHitSphere)
{
	if (not idcoli::AABB::IntersectsSphere(InCapsule.AABB, InHitSphere.Center, InHitSphere.Radius))
	{
		return false;
	}

	mm::Vec3 CapsuleToSphere = InHitSphere.Center - InCapsule.Bottom;
	float CapsuleAlpha = mm::Math::Sat(InCapsule.HeightSqrRcp * mm::Vec3::Dot(CapsuleToSphere, InCapsule.Vector));
	mm::Vec3 ClosestVector = (InCapsule.Vector * CapsuleAlpha) - CapsuleToSphere;
	float ClosestDistanceSqr = mm::Vec3::LengthSqr(ClosestVector);

	if (ClosestDistanceSqr > mm::Math::Sqr(InCapsule.Radius + InHitSphere.Radius))
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		mm::Vec3 HitPosition;
		mm::Vec3 HitNormal;
		float HitDistance;

		if (ClosestDistanceSqr > MM_SMALL_FLOAT)
		{
			float ClosestDistance = mm::Math::Sqrt(ClosestDistanceSqr);
			float HitAlpha = InHitSphere.Radius;

			if (ClosestDistance <= InHitSphere.Radius)
			{
				HitAlpha = ClosestDistance - InCapsule.Radius * 0.4f;
			}

			HitNormal = ClosestVector / ClosestDistance;
			HitPosition = InHitSphere.Center + HitNormal * HitAlpha;
			HitDistance = ClosestDistance - InCapsule.Radius;
		}
		else
		{
			HitNormal = mm::Vec3::UnitZ;
			HitPosition = InHitSphere.Center + HitNormal * InHitSphere.Radius * 0.5f;
			HitDistance = 0.0f;
		}

		HitResult(InResult, HitPosition, HitNormal, HitDistance, false);
	}

	return true;
}

static bool TestCapsuleBoxImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveCapsule& InCapsule, const idcoli::PrimitiveBox& InHitBox)
{
	if (not idcoli::AABB::IntersectsAABB(InCapsule.AABB, InHitBox.AABB))
	{
		return false;
	}

	float Radius = InCapsule.Radius * InHitBox.ScaleRcp;
	mm::Vec3 BottomVector = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, InCapsule.Bottom - InHitBox.Center);
	mm::Vec3 BottomOffset;
	uint32 BottomInAxisCount = 0;

	for (uint32 i = 0; i < 3; ++i)
	{
		if (BottomVector[i] > InHitBox.Size[i])
		{
			BottomOffset[i] = InHitBox.Size[i];
		}
		else if (BottomVector[i] < -InHitBox.Size[i])
		{
			BottomOffset[i] = -InHitBox.Size[i];
		}
		else
		{
			BottomOffset[i] = BottomVector[i];
			BottomInAxisCount++;
		}
	}

	if (BottomInAxisCount == 3)
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			float BestDistance = FLT_MAX;
			uint32 BestAxis = 0;

			for (uint32 i = 0; i < 3; ++i)
			{
				float Distance;

				if (BottomVector[i] > 0.0f)
				{
					Distance = InHitBox.Size[i] - BottomVector[i];
				}
				else
				{
					Distance = InHitBox.Size[i] + BottomVector[i];
				}

				if (Distance < BestDistance)
				{
					BestAxis = i;
					BestDistance = Distance;
				}
			}

			mm::Vec3 BottomHitDir = mm::Vec3::Zero;

			BottomHitDir[BestAxis] = mm::Math::Sign(BottomVector[BestAxis]);

			HitResultBox(InResult, InHitBox, BottomHitDir, Radius * 0.9f, InCapsule.Bottom, InCapsule.Radius, false);
		}

		return true;
	}

	mm::Vec3 BottomHitDir = BottomVector - BottomOffset;
	float BottomHitDistSqr = mm::Vec3::LengthSqr(BottomHitDir);

	if (BottomHitDistSqr < mm::Math::Sqr(Radius))
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			float BottomHitDist;

			if (mm::Math::IsNearlyZero(BottomHitDistSqr))
			{
				BottomHitDist = 0.0f;
				BottomHitDir = mm::Vec3::UnitZ;
			}
			else
			{
				BottomHitDist = mm::Math::Sqrt(BottomHitDistSqr);
				BottomHitDir /= BottomHitDist;
			}

			HitResultBox(InResult, InHitBox, BottomHitDir, Radius - BottomHitDist, InCapsule.Bottom, InCapsule.Radius, false);
		}

		return true;
	}

	mm::Vec3 TopVector = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, InCapsule.Top - InHitBox.Center);
	mm::Vec3 TopOffset;
	uint32 TopInAxisCount = 0;

	for (uint32 i = 0; i < 3; ++i)
	{
		if (TopVector[i] > InHitBox.Size[i])
		{
			TopOffset[i] = InHitBox.Size[i];
		}
		else if (TopVector[i] < -InHitBox.Size[i])
		{
			TopOffset[i] = -InHitBox.Size[i];
		}
		else
		{
			TopOffset[i] = TopVector[i];
			TopInAxisCount++;
		}
	}

	if (TopInAxisCount == 3)
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			float BestDistance = FLT_MAX;
			uint32 BestAxis = 0;

			for (uint32 i = 0; i < 3; ++i)
			{
				float Distance;

				if (TopVector[i] > 0.0f)
				{
					Distance = InHitBox.Size[i] - TopVector[i];
				}
				else
				{
					Distance = InHitBox.Size[i] + TopVector[i];
				}

				if (Distance < BestDistance)
				{
					BestAxis = i;
					BestDistance = Distance;
				}
			}

			mm::Vec3 TopHitDir = mm::Vec3::Zero;

			TopHitDir[BestAxis] = mm::Math::Sign(TopVector[BestAxis]);

			HitResultBox(InResult, InHitBox, TopHitDir, Radius * 0.9f, InCapsule.Top, InCapsule.Radius, false);
		}

		return true;
	}

	mm::Vec3 TopHitDir = TopVector - TopOffset;
	float TopHitDistSqr = mm::Vec3::LengthSqr(TopHitDir);

	if (TopHitDistSqr < mm::Math::Sqr(Radius))
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			float TopHitDist;

			if (mm::Math::IsNearlyZero(TopHitDistSqr))
			{
				TopHitDist = 0.0f;
				TopHitDir = mm::Vec3::UnitZ;
			}
			else
			{
				TopHitDist = mm::Math::Sqrt(TopHitDistSqr);
				TopHitDir /= TopHitDist;
			}

			HitResultBox(InResult, InHitBox, TopHitDir, Radius - TopHitDist, InCapsule.Top, InCapsule.Radius, false);
		}

		return true;
	}

	int32 MiddleIterCount = mm::Math::Trunc(mm::Vec3::Distance(BottomVector, TopVector) / Radius);

	for (int32 i = 1; i < MiddleIterCount; ++i)
	{
		mm::Vec3 MiddleVector = mm::Vec3::Lerp(BottomVector, TopVector, mm::Math::FDiv(i, MiddleIterCount));
		mm::Vec3 MiddleOffset;
		uint32 MiddleInAxisCount = 0;

		for (uint32 j = 0; j < 3; ++j)
		{
			if (MiddleVector[j] > InHitBox.Size[j])
			{
				MiddleOffset[j] = InHitBox.Size[j];
			}
			else if (MiddleVector[j] < -InHitBox.Size[j])
			{
				MiddleOffset[j] = -InHitBox.Size[j];
			}
			else
			{
				MiddleOffset[j] = MiddleVector[j];
				MiddleInAxisCount++;
			}
		}

		if (MiddleInAxisCount == 3)
		{
			if (bInCheck)
			{
				HitCheck(InResult);
			}
			else
			{
				float BestDistance = FLT_MAX;
				uint32 BestAxis = 0;

				for (uint32 j = 0; j < 3; ++j)
				{
					float Distance;

					if (MiddleVector[j] > 0.0f)
					{
						Distance = InHitBox.Size[j] - MiddleVector[j];
					}
					else
					{
						Distance = InHitBox.Size[j] + MiddleVector[j];
					}

					if (Distance < BestDistance)
					{
						BestAxis = j;
						BestDistance = Distance;
					}
				}

				mm::Vec3 MiddleHitDir = mm::Vec3::Zero;

				MiddleHitDir[BestAxis] = mm::Math::Sign(MiddleVector[BestAxis]);

				HitResultBox(InResult, InHitBox, MiddleHitDir, Radius * 0.9f, InHitBox.Center + mm::Mat44::TransformDir(InHitBox.RotationScaleMatrix, MiddleVector), InCapsule.Radius, false);
			}

			return true;
		}

		mm::Vec3 MiddleHitDir = MiddleVector - MiddleOffset;
		float MiddleHitDistSqr = mm::Vec3::LengthSqr(MiddleHitDir);

		if (MiddleHitDistSqr < mm::Math::Sqr(Radius))
		{
			if (bInCheck)
			{
				HitCheck(InResult);
			}
			else
			{
				float MiddleHitDist;

				if (mm::Math::IsNearlyZero(MiddleHitDistSqr))
				{
					MiddleHitDist = 0.0f;
					MiddleHitDir = mm::Vec3::UnitZ;
				}
				else
				{
					MiddleHitDist = mm::Math::Sqrt(MiddleHitDistSqr);
					MiddleHitDir /= MiddleHitDist;
				}

				HitResultBox(InResult, InHitBox, MiddleHitDir, Radius - MiddleHitDist, InHitBox.Center + mm::Mat44::TransformDir(InHitBox.RotationScaleMatrix, MiddleVector), InCapsule.Radius, false);
			}

			return true;
		}
	}

	return false;
}

static bool TestCapsuleCapsuleImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveCapsule& InCapsule, const idcoli::PrimitiveCapsule& InHitCapsule)
{
	if (not idcoli::AABB::IntersectsAABB(InCapsule.AABB, InHitCapsule.AABB))
	{
		return false;
	}

	mm::Vec3 CapsuleClosestPoint;
	mm::Vec3 OtherCapsuleClosestPoint;

	mm::Math::ClosestPointsLineLine(CapsuleClosestPoint, OtherCapsuleClosestPoint, InCapsule.Bottom, InCapsule.Top, InHitCapsule.Bottom, InHitCapsule.Top);

	mm::Vec3 CapsuleToCapsule = CapsuleClosestPoint - OtherCapsuleClosestPoint;
	float ClosestDistanceSqr = mm::Vec3::LengthSqr(CapsuleToCapsule);

	if (ClosestDistanceSqr > mm::Math::Sqr(InCapsule.Radius + InHitCapsule.Radius))
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		mm::Vec3 HitPosition;
		mm::Vec3 HitNormal;
		float HitDistance;

		if (ClosestDistanceSqr > MM_SMALL_FLOAT)
		{
			float ClosestDistance = mm::Math::Sqrt(ClosestDistanceSqr);
			float HitAlpha = InHitCapsule.Radius;

			if (ClosestDistance <= InHitCapsule.Radius)
			{
				HitAlpha = ClosestDistance - InCapsule.Radius * 0.4f;
			}

			HitNormal = CapsuleToCapsule / ClosestDistance;
			HitPosition = OtherCapsuleClosestPoint + HitNormal * HitAlpha;
			HitDistance = ClosestDistance - InCapsule.Radius;
		}
		else
		{
			HitNormal = mm::Vec3::UnitZ;
			HitPosition = OtherCapsuleClosestPoint + HitNormal * InHitCapsule.Radius * 0.5f;
			HitDistance = 0.0f;
		}

		HitResult(InResult, HitPosition, HitNormal, HitDistance, false);
	}

	return true;
}

static bool TestCapsuleInvertedBoxImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveCapsule& InCapsule, const idcoli::PrimitiveBox& InHitBox)
{
	mm::Vec3 SphereCenter;

	if (InCapsule.Bottom.Y <= InCapsule.Top.Y)
	{
		SphereCenter = InCapsule.Bottom;
	}
	else
	{
		SphereCenter = InCapsule.Top;
	}

	if (not idcoli::AABB::IntersectsSphere(InHitBox.AABB, SphereCenter, InCapsule.Radius))
	{
		return false;
	}

	mm::Vec3 Vector = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, SphereCenter - InHitBox.Center);
	float Radius = InCapsule.Radius * InHitBox.ScaleRcp;
	mm::Vec3 Offset;

	for (uint32 i = 0; i < 3; ++i)
	{
		float SizeMax = InHitBox.Size[i];

		if (not bInCheck)
		{
			SizeMax += INVERTED_RESULT_DIST_MAX * InHitBox.ScaleRcp;
		}

		if (Vector[i] > SizeMax or Vector[i] < -SizeMax)
		{
			return false;
		}

		if (Vector[i] >= 0.0f)
		{
			if (Vector[i] > InHitBox.Size[i])
			{
				Offset[i] = Vector[i] + (Radius * 0.75f);
			}
			else
			{
				Offset[i] = InHitBox.Size[i];
			}
		}
		else
		{
			if (Vector[i] < -InHitBox.Size[i])
			{
				Offset[i] = Vector[i] - (Radius * 0.75f);
			}
			else
			{
				Offset[i] = -InHitBox.Size[i];
			}
		}
	}

	bool bHit = false;

	for (uint32 i = 0; i < 3; ++i)
	{
		mm::Vec3 HitVector = mm::Vec3::Zero;

		HitVector[i] = Vector[i] - Offset[i];

		float HitDistanceSqr = mm::Vec3::LengthSqr(HitVector);

		if (HitDistanceSqr <= mm::Math::Sqr(Radius) and HitDistanceSqr > MM_SMALL_FLOAT)
		{
			if (not bInCheck)
			{
				float HitDistance = mm::Math::Sqrt(HitDistanceSqr);

				HitResultBox(InResult, InHitBox, HitVector / HitDistance, Radius - HitDistance, SphereCenter, InCapsule.Radius, false);
			}

			bHit = true;
		}
	}

	if (bInCheck and bHit)
	{
		HitCheck(InResult);
	}

	return bHit;
}

static bool TestCapsuleInvertedCapsuleImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveCapsule& InCapsule, const idcoli::PrimitiveCapsule& InHitCapsule)
{
	mm::Vec3 SphereCenter;

	if (InCapsule.Bottom.Y <= InCapsule.Top.Y)
	{
		SphereCenter = InCapsule.Bottom;
	}
	else
	{
		SphereCenter = InCapsule.Top;
	}

	if (not idcoli::AABB::IntersectsSphere(InHitCapsule.AABB, SphereCenter, InCapsule.Radius))
	{
		return false;
	}

	mm::Vec3 BottomVector = SphereCenter - InHitCapsule.Bottom;
	float ClosestAlpha = mm::Math::Sat(InHitCapsule.HeightSqrRcp * mm::Vec3::Dot(BottomVector, InHitCapsule.Vector));
	mm::Vec3 ClosestVector = BottomVector - (InHitCapsule.Vector * ClosestAlpha);
	float ClosestDistanceSqr = mm::Vec3::LengthSqr(ClosestVector);

	if (ClosestDistanceSqr > mm::Math::Sqr(InHitCapsule.Radius))
	{
		if (not bInCheck and ClosestDistanceSqr <= mm::Math::Sqr(InHitCapsule.Radius + INVERTED_RESULT_DIST_MAX))
		{
			mm::Vec3 HitNormal = -mm::Vec3::Normalize(ClosestVector);
			float HitDistance = InCapsule.Radius * 0.75f;
			mm::Vec3 HitPosition = SphereCenter - (HitNormal * HitDistance);

			HitResult(InResult, HitPosition, HitNormal, HitDistance, false);

			return true;
		}

		return false;
	}

	if (ClosestDistanceSqr <= MM_SMALL_FLOAT)
	{
		return false;
	}

	mm::Vec3 HitPosition = InHitCapsule.Bottom + ((InHitCapsule.Vector * ClosestAlpha) + (mm::Vec3::Normalize(ClosestVector) * InHitCapsule.Radius));
	mm::Vec3 HitVector = SphereCenter - HitPosition;
	float SphereDistanceSqr = mm::Vec3::LengthSqr(HitVector);

	if (SphereDistanceSqr > mm::Math::Sqr(InCapsule.Radius))
	{
		return false;
	}

	if (SphereDistanceSqr <= MM_SMALL_FLOAT)
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		float HitDistance = mm::Math::Sqrt(SphereDistanceSqr);
		mm::Vec3 HitNormal = HitVector / HitDistance;

		HitResult(InResult, HitPosition, HitNormal, HitDistance - InCapsule.Radius, false);
	}

	return true;
}

static bool TestLineSphereImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveLine& InLine, const idcoli::PrimitiveSphere& InHitSphere, bool bInBack, bool bInInvert)
{
	mm::Vec3 LineStart;
	mm::Vec3 LineDirection;

	if (bInInvert)
	{
		LineStart = InLine.End;
		LineDirection = -InLine.Direction;
	}
	else
	{
		LineStart = InLine.Start;
		LineDirection = InLine.Direction;
	}

	mm::Vec3 SphereToLine = LineStart - InHitSphere.Center;
	float A0 = mm::Vec3::LengthSqr(SphereToLine) - mm::Math::Sqr(InHitSphere.Radius);
	float A1 = mm::Vec3::Dot(SphereToLine, LineDirection);

	if (A0 >= 0.0f and A1 >= 0.0f)
	{
		return false;
	}

	float Discriminant = mm::Math::Sqr(A1) - A0;

	if (Discriminant <= 0.0f)
	{
		return false;
	}

	float HitDistance = -A1 - mm::Math::Sqrt(Discriminant);

	if (HitDistance < 0.0f or HitDistance > InLine.Length)
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		mm::Vec3 HitPosition = LineStart + LineDirection * HitDistance;
		mm::Vec3 HitNormal;

		if (bInInvert)
		{
			HitNormal = mm::Vec3::Normalize(InHitSphere.Center - HitPosition);
		}
		else
		{
			HitNormal = mm::Vec3::Normalize(HitPosition - InHitSphere.Center);
		}

		HitResult(InResult, HitPosition, HitNormal, HitDistance, bInBack);
	}

	return true;
}

static bool TestLineBoxImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveLine& InLine, const idcoli::PrimitiveBox& InHitBox, bool bInBack, bool bInInvert)
{
	if (not idcoli::AABB::IntersectsAABB(InLine.AABB, InHitBox.AABB))
	{
		return false;
	}

	mm::Vec3 StartVector;
	mm::Vec3 EndVector;

	if (bInInvert)
	{
		StartVector = InLine.End - InHitBox.Center;
		EndVector = InLine.Start - InHitBox.Center;
	}
	else
	{
		StartVector = InLine.Start - InHitBox.Center;
		EndVector = InLine.End - InHitBox.Center;
	}

	mm::Vec3 LinePosition = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, StartVector);
	mm::Vec3 LineVector = mm::Mat44::TransformDir(InHitBox.InvRotationScaleMatrix, EndVector) - LinePosition;
	float LineLength = mm::Vec3::Length(LineVector);
	mm::Vec3 LineDir = LineVector / LineLength;
	mm::Vec3 LineDirRcp = mm::Vec3::Zero;

	if (mm::Math::Abs(LineDir.X) >= 0.001f)
	{
		LineDirRcp.X = 1.0f / LineDir.X;
	}

	if (mm::Math::Abs(LineDir.Y) >= 0.001f)
	{
		LineDirRcp.Y = 1.0f / LineDir.Y;
	}

	if (mm::Math::Abs(LineDir.Z) >= 0.001f)
	{
		LineDirRcp.Z = 1.0f / LineDir.Z;
	}

	float ExitDistance = 1000000.0f;
	float HitDistance = -1000000.0f;
	float BoxHitSign = 0.0f;
	uint32 BoxHitAxis = NO_INDEX;

	for (uint32 i = 0; i < 3; ++i)
	{
		if (LineDirRcp[i] == 0.0f)
		{
			if (not mm::Math::IsWithin(LinePosition[i], -InHitBox.Size[i], InHitBox.Size[i]))
			{
				return false;
			}
		}
		else
		{
			float DistanceNeg = LineDirRcp[i] * (-InHitBox.Size[i] - LinePosition[i]);
			float DistancePos = LineDirRcp[i] * (InHitBox.Size[i] - LinePosition[i]);

			if (DistancePos < DistanceNeg)
			{
				if (DistancePos >= 0.0f and DistancePos > HitDistance)
				{
					HitDistance = DistancePos;
					BoxHitSign = 1.0f;
					BoxHitAxis = i;
				}

				ExitDistance = mm::Math::Min(ExitDistance, DistanceNeg);
			}
			else
			{
				if (DistanceNeg >= 0.0f and DistanceNeg > HitDistance)
				{
					HitDistance = DistanceNeg;
					BoxHitSign = -1.0f;
					BoxHitAxis = i;
				}

				ExitDistance = mm::Math::Min(ExitDistance, DistancePos);
			}

			if (HitDistance > ExitDistance)
			{
				return false;
			}
		}
	}

	if (BoxHitAxis == NO_INDEX)
	{
		return false;
	}

	if (not mm::Math::IsWithin(HitDistance, 0.0f, LineLength))
	{
		return false;
	}

	if (bInCheck)
	{
		HitCheck(InResult);
	}
	else
	{
		mm::Vec3 HitPosition = InHitBox.Center + mm::Mat44::TransformDir(InHitBox.RotationScaleMatrix, LinePosition + (LineDir * HitDistance));
		mm::Vec3 BoxNormal = mm::Vec3::Zero;

		if (bInInvert)
		{
			BoxNormal[BoxHitAxis] = -BoxHitSign;
		}
		else
		{
			BoxNormal[BoxHitAxis] = BoxHitSign;
		}

		mm::Vec3 HitNormal = mm::Vec3::Normalize(mm::Mat44::TransformDir(InHitBox.RotationScaleMatrix, BoxNormal));

		HitResult(InResult, HitPosition, HitNormal, HitDistance * InHitBox.Scale, bInBack);
	}

	return true;
}

static bool TestLineCapsuleImpl(bool bInCheck, idcoli::Result& InResult, const idcoli::PrimitiveLine& InLine, const idcoli::PrimitiveCapsule& InHitCapsule, bool bInBack, bool bInInvert)
{
	if (not idcoli::AABB::IntersectsAABB(InLine.AABB, InHitCapsule.AABB))
	{
		return false;
	}

	mm::Vec3 LineStart;
	mm::Vec3 LineVector;

	if (bInInvert)
	{
		LineStart = InLine.End;
		LineVector = -InLine.Vector;
	}
	else
	{
		LineStart = InLine.Start;
		LineVector = InLine.Vector;
	}

	float LineProj = mm::Vec3::Dot(LineVector, InHitCapsule.Vector);
	float Alpha = (InHitCapsule.HeightSqr * InLine.LengthSqr) - mm::Math::Sqr(LineProj);

	if (mm::Math::Abs(Alpha) < 0.00001f)
	{
		idcoli::PrimitiveSphere Sphere;

		if (mm::Vec3::Dot(LineVector, InHitCapsule.Vector) >= 0.0f)
		{
			idcoli::Primitive::CreateSphere(Sphere, InHitCapsule.Bottom, InHitCapsule.Radius);
		}
		else
		{
			idcoli::Primitive::CreateSphere(Sphere, InHitCapsule.Top, InHitCapsule.Radius);
		}

		return TestLineSphereImpl(bInCheck, InResult, InLine, Sphere, bInBack, bInInvert);
	}

	mm::Vec3 CapsuleToLine = LineStart - InHitCapsule.Bottom;
	float CapsuleToLineProj = mm::Vec3::Dot(CapsuleToLine, InHitCapsule.Vector);
	float A0 = (Alpha * ((InHitCapsule.HeightSqr * (mm::Vec3::LengthSqr(CapsuleToLine) - mm::Math::Sqr(InHitCapsule.Radius))) - mm::Math::Sqr(CapsuleToLineProj)));
	float A1 = (mm::Vec3::Dot(LineVector, CapsuleToLine) * InHitCapsule.HeightSqr) - (LineProj * CapsuleToLineProj);
	float Discriminant = mm::Math::Sqr(A1) - A0;

	if (Discriminant < 0.0f)
	{
		return false;
	}

	float LineHitAlpha = (-A1 - mm::Math::Sqrt(Discriminant)) / Alpha;
	float CapsuleHeightAlpha = CapsuleToLineProj + (LineProj * LineHitAlpha);

	if (CapsuleHeightAlpha < 0.0f)
	{
		idcoli::PrimitiveSphere Sphere;

		idcoli::Primitive::CreateSphere(Sphere, InHitCapsule.Bottom, InHitCapsule.Radius);

		return TestLineSphereImpl(bInCheck, InResult, InLine, Sphere, bInBack, bInInvert);
	}
	else if (CapsuleHeightAlpha > InHitCapsule.HeightSqr)
	{
		idcoli::PrimitiveSphere Sphere;

		idcoli::Primitive::CreateSphere(Sphere, InHitCapsule.Top, InHitCapsule.Radius);

		return TestLineSphereImpl(bInCheck, InResult, InLine, Sphere, bInBack, bInInvert);
	}
	else if (LineHitAlpha >= 0.0f and LineHitAlpha <= 1.0f)
	{
		if (bInCheck)
		{
			HitCheck(InResult);
		}
		else
		{
			mm::Vec3 HitPosition = LineStart + LineVector * LineHitAlpha;
			float CapsuleHitAlpha = mm::Math::Sat(InHitCapsule.HeightSqrRcp * mm::Vec3::Dot(HitPosition - InHitCapsule.Bottom, InHitCapsule.Vector));
			mm::Vec3 CapsuleHitPosition = InHitCapsule.Bottom + InHitCapsule.Vector * CapsuleHitAlpha;
			mm::Vec3 HitNormal;

			if (bInInvert)
			{
				HitNormal = mm::Vec3::Normalize(CapsuleHitPosition - HitPosition);
			}
			else
			{
				HitNormal = mm::Vec3::Normalize(HitPosition - CapsuleHitPosition);
			}

			float HitDistance = LineHitAlpha * InLine.Length;

			HitResult(InResult, HitPosition, HitNormal, HitDistance, bInBack);
		}

		return true;
	}

	return false;
}

void idcoli::Primitive::CreateBase(idcoli::PrimitiveType InType, idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			CreateBaseSphere(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_Box:
			CreateBaseBox(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_Capsule:
			CreateBaseCapsule(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_CharCapsule:
			CreateBaseCharacter(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_CharSphere:
			CreateBaseSphere(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_Poli:
			CreateBasePoli(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_InvertedBox:
			CreateBaseInvertedBox(OutType, OutPrimitive, InMatrix, InSize);
			break;
		case idcoli::PrimitiveType_InvertedCapsule:
			CreateBaseInvertedCapsule(OutType, OutPrimitive, InMatrix, InSize);
			break;
	}
}

void idcoli::Primitive::CreateBaseSphere(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	mm::Vec3 Center = mm::Mat44::GetTranslation(InMatrix);
	float Scale = mm::Mat44::Length(InMatrix);

	OutPrimitive.Sphere.Radius = InSize.X * Scale;
	OutPrimitive.Sphere.Center = Center;

	OutType = idcoli::PrimitiveType_Sphere;
}

void idcoli::Primitive::CreateBaseBox(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	InitBox(OutPrimitive.Box, InMatrix, InSize);

	OutType = idcoli::PrimitiveType_Box;
}

void idcoli::Primitive::CreateBaseCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	mm::Vec3 Center = mm::Mat44::GetTranslation(InMatrix);
	float Scale = mm::Mat44::Length(InMatrix);
	float Radius = InSize.X * Scale;
	float Height = InSize.Y;

	if (Height > 0.01f)
	{
		OutPrimitive.Capsule.Radius = Radius;
		OutPrimitive.Capsule.Bottom = Center - mm::Mat44::TransformDir(InMatrix, mm::Vec3::UnitY * Height * 0.5f);
		OutPrimitive.Capsule.Top = Center + mm::Mat44::TransformDir(InMatrix, mm::Vec3::UnitY * Height * 0.5f);

		InitCapsule(OutPrimitive.Capsule);

		OutType = idcoli::PrimitiveType_Capsule;
	}
	else
	{
		OutPrimitive.Sphere.Radius = Radius;
		OutPrimitive.Sphere.Center = Center;

		OutType = idcoli::PrimitiveType_Sphere;
	}
}

void idcoli::Primitive::CreateBaseCharacter(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	mm::Vec3 Floor = mm::Mat44::GetTranslation(InMatrix);
	float Scale = mm::Mat44::Length(InMatrix);
	float Radius = InSize.X * Scale;
	float Height = InSize.Y * Scale - Radius * 2.0f;

	if (Height > 0.01f)
	{
		OutPrimitive.Capsule.Radius = Radius;
		OutPrimitive.Capsule.Bottom = Floor + mm::Vec3::UnitY * Radius;
		OutPrimitive.Capsule.Top = OutPrimitive.Capsule.Bottom + mm::Vec3::UnitY * Height;

		InitCapsule(OutPrimitive.Capsule);

		OutType = idcoli::PrimitiveType_CharCapsule;
	}
	else
	{
		OutPrimitive.Sphere.Radius = Radius;
		OutPrimitive.Sphere.Center = Floor + mm::Vec3::UnitY * Radius;

		OutType = idcoli::PrimitiveType_CharSphere;
	}
}

void idcoli::Primitive::CreateBaseInvertedBox(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	InitBox(OutPrimitive.Box, InMatrix, InSize);

	idcoli::AABB::Expand(OutPrimitive.Box.AABB, mm::Vec3(INVERTED_RESULT_DIST_MAX));

	OutType = idcoli::PrimitiveType_InvertedBox;
}

void idcoli::Primitive::CreateBaseInvertedCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	mm::Vec3 Center = mm::Mat44::GetTranslation(InMatrix);
	float Scale = mm::Mat44::Length(InMatrix);
	float Radius = InSize.X * Scale;
	float Height = InSize.Y;

	if (Height > 0.01f)
	{
		OutPrimitive.Capsule.Radius = Radius;
		OutPrimitive.Capsule.Bottom = Center - mm::Mat44::TransformDir(InMatrix, mm::Vec3::UnitY * Height * 0.5f);
		OutPrimitive.Capsule.Top = Center + mm::Mat44::TransformDir(InMatrix, mm::Vec3::UnitY * Height * 0.5f);

		InitCapsule(OutPrimitive.Capsule);

		idcoli::AABB::Expand(OutPrimitive.Capsule.AABB, mm::Vec3(INVERTED_RESULT_DIST_MAX));

		OutType = idcoli::PrimitiveType_InvertedCapsule;
	}
	else
	{
		OutPrimitive.Sphere.Radius = Radius;
		OutPrimitive.Sphere.Center = Center;

		OutType = idcoli::PrimitiveType_Sphere;
	}
}

void idcoli::Primitive::CreateBaseBoneCapsule(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Mat44& InLinkMatrix, const mm::Vec3& InSize)
{
	mm::Vec3 Bottom = mm::Mat44::GetTranslation(InMatrix);
	mm::Vec3 Top = mm::Mat44::GetTranslation(InLinkMatrix);
	float Scale = mm::Mat44::Length(InMatrix);
	float Radius = InSize.X * Scale;

	if (mm::Vec3::LengthSqr(Bottom - Top) > 0.001f)
	{
		OutPrimitive.Capsule.Radius = Radius;
		OutPrimitive.Capsule.Bottom = Bottom;
		OutPrimitive.Capsule.Top = Top;

		InitCapsule(OutPrimitive.Capsule);

		OutType = idcoli::PrimitiveType_Capsule;
	}
	else
	{
		OutPrimitive.Sphere.Radius = Radius;
		OutPrimitive.Sphere.Center = Bottom;

		OutType = idcoli::PrimitiveType_Sphere;
	}
}

void idcoli::Primitive::CreateBasePoli(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize)
{
	idcoli::Primitive::CreateInstance(OutPrimitive.Poli.Part->InstanceData, InMatrix, OutPrimitive.Poli.Part->BinPartData->BoundsMax, OutPrimitive.Poli.Part->BinPartData->BoundsMin);

	OutType = idcoli::PrimitiveType_Poli;
}

void idcoli::Primitive::CreateSubBaseCharacter(idcoli::PrimitiveType& OutType, idcoli::Primitive& OutPrimitive, const mm::Mat44& InMatrix, const mm::Vec3& InSize, bool bInMoveReset)
{
	mm::Vec3 Origin = mm::Mat44::GetTranslation(InMatrix);
	float Scale = mm::Mat44::Length(InMatrix);
	float Radius = InSize.X * Scale;
	float Height = InSize.Y * Scale;

	mm::Vec3 PrevMovePos;
	mm::Vec3 MovePos;

	if ((InSize.Y * Scale - Radius * 2.0f) > 0.01f)
	{
		PrevMovePos = OutPrimitive.Capsule.Bottom;

		OutPrimitive.Capsule.Radius = Radius;
		OutPrimitive.Capsule.Bottom = Origin + mm::Vec3::UnitY * Height;
		OutPrimitive.Capsule.Top = Origin;

		InitCapsule(OutPrimitive.Capsule);

		OutType = idcoli::PrimitiveType_CharCapsule;

		MovePos = OutPrimitive.Capsule.Bottom;
	}
	else
	{
		PrevMovePos = OutPrimitive.Sphere.Center;

		OutPrimitive.Sphere.Radius = Radius;
		OutPrimitive.Sphere.Center = Origin;

		OutType = idcoli::PrimitiveType_CharSphere;

		MovePos = OutPrimitive.Sphere.Center;
	}

	if (bInMoveReset)
	{
		OutPrimitive.SubBase.Move = mm::Vec3::Zero;
	}
	else
	{
		mm::Vec3 Move = MovePos - PrevMovePos;

		if (mm::Vec3::LengthSqr(Move) < 4.0f)
		{
			OutPrimitive.SubBase.Move = Move;
		}
		else
		{
			OutPrimitive.SubBase.Move = mm::Vec3::Zero;
		}
	}
}

void idcoli::Primitive::CreateSphere(idcoli::PrimitiveSphere& OutSphere, const mm::Vec3& InCenter, float InRadius)
{
	OutSphere.Center = InCenter;
	OutSphere.Radius = InRadius;
}

void idcoli::Primitive::CreateSphere(idcoli::PrimitiveSphere& OutSphere, const idcoli::Input& InInput)
{
	OutSphere.Center = InInput.Position;
	OutSphere.Radius = InInput.Param1;
}

void idcoli::Primitive::CreateCapsule(idcoli::PrimitiveCapsule& OutCapsule, const mm::Vec3& InBottom, const mm::Vec3& InTop, float InRadius)
{
	OutCapsule.Bottom = InBottom;
	OutCapsule.Top = InTop;
	OutCapsule.Vector = InTop - InBottom;
	OutCapsule.Radius = InRadius;
	OutCapsule.HeightSqr = mm::Vec3::LengthSqr(OutCapsule.Vector);
	OutCapsule.HeightSqrRcp = 1.0f / OutCapsule.HeightSqr;

	idcoli::AABB::CreateSphere(OutCapsule.AABB, InBottom, InRadius);
	idcoli::AABB::AddSphere(OutCapsule.AABB, InTop, InRadius);
}

void idcoli::Primitive::CreateCapsule(idcoli::PrimitiveCapsule& OutCapsule, const idcoli::Input& InInput)
{
	OutCapsule.Bottom = InInput.Pos1;
	OutCapsule.Top = InInput.Pos2;
	OutCapsule.Vector = InInput.Vector;
	OutCapsule.Radius = InInput.Param1;
	OutCapsule.HeightSqr = mm::Vec3::LengthSqr(InInput.Vector);
	OutCapsule.HeightSqrRcp = 1.0f / OutCapsule.HeightSqr;

	idcoli::AABB::CreateAABB(OutCapsule.AABB, InInput.AABB);
}

void idcoli::Primitive::CreateLine(idcoli::PrimitiveLine& OutLine, const mm::Vec3& InStart, const mm::Vec3& InEnd)
{
	OutLine.Start = InStart;
	OutLine.End = InEnd;
	OutLine.Vector = InEnd - InStart;
	OutLine.LengthSqr = mm::Vec3::LengthSqr(OutLine.Vector);
	OutLine.Length = mm::Math::Sqrt(OutLine.LengthSqr);
	OutLine.Direction = OutLine.Vector / OutLine.Length;

	idcoli::AABB::CreatePoint(OutLine.AABB, InStart);
	idcoli::AABB::AddPoint(OutLine.AABB, InEnd);
}

void idcoli::Primitive::CreateLine(idcoli::PrimitiveLine& OutLine, const mm::Vec3& InStart, const mm::Vec3& InDirection, float InLength)
{
	OutLine.Vector = InDirection * InLength;
	OutLine.Start = InStart;
	OutLine.End = InStart + OutLine.Vector;
	OutLine.LengthSqr = mm::Math::Sqr(InLength);
	OutLine.Length = InLength;
	OutLine.Direction = InDirection;

	idcoli::AABB::CreatePoint(OutLine.AABB, OutLine.Start);
	idcoli::AABB::AddPoint(OutLine.AABB, OutLine.End);
}

void idcoli::Primitive::CreateLine(idcoli::PrimitiveLine& OutLine, const idcoli::Input& InInput)
{
	OutLine.Start = InInput.Pos1;
	OutLine.End = InInput.Pos2;
	OutLine.Vector = InInput.Vector;
	OutLine.Length = InInput.Length;
	OutLine.LengthSqr = mm::Vec3::LengthSqr(InInput.Vector);

	if (OutLine.Length > 0.0001f)
	{
		OutLine.Direction = InInput.Vector / InInput.Length;
	}
	else
	{
		OutLine.Direction = mm::Vec3::UnitY;
	}

	idcoli::AABB::CreateAABB(OutLine.AABB, InInput.AABB);
}

void idcoli::Primitive::CreateRay(idcoli::PrimitiveRay& OutRay, const mm::Vec3& InStart, const mm::Vec3& InDirection, float InFrontLength, float InBackLength)
{
	CreateLine(OutRay.LineFront, InStart, InDirection, InFrontLength);
	CreateLine(OutRay.LineBack, InStart, -InDirection, InBackLength);
}

void idcoli::Primitive::CreateInstance(idcoli::bin::InstanceData& OutInstance, const mm::Mat44& InMatrix, const mm::Vec3& InBoundsMax, const mm::Vec3& InBoundsMin)
{
	DirectX::XMStoreFloat3x4(&OutInstance.WorldMatrix, InMatrix.XM);
	DirectX::XMStoreFloat3x4(&OutInstance.InvRotationScaleMatrix, mm::Mat44::Invert(mm::Mat44::RotationMatrix(InMatrix)).XM);

	mm::Vec3 Corners[8];

	mm::Math::GetBoxCornersMinMax(Corners, InBoundsMin, InBoundsMax);

	mm::Vec3 AABBMax = mm::Vec3(-100000.0f);
	mm::Vec3 AABBMin = mm::Vec3(100000.0f);

	for (uint32 i = 0; i < mm::CountOf(Corners); ++i)
	{
		mm::Vec3 RotatedCorner = mm::Mat44::TransformDir(InMatrix, Corners[i]);

		AABBMax = mm::Vec3::Max(AABBMax, RotatedCorner);
		AABBMin = mm::Vec3::Min(AABBMin, RotatedCorner);
	}

	mm::Vec3 Translation = mm::Mat44::GetTranslation(InMatrix);

	AABBMax += Translation;
	AABBMin += Translation;

	DirectX::XMStoreFloat4(&OutInstance.AABBMax, AABBMax.XV);
	DirectX::XMStoreFloat4(&OutInstance.AABBMin, AABBMin.XV);
}

void idcoli::Primitive::AddBounds(idcoli::AABB& InAABB, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			AddBoundsSphere(InAABB, InPrimitive);
			break;
		case idcoli::PrimitiveType_Box:
			AddBoundsBox(InAABB, InPrimitive);
			break;
		case idcoli::PrimitiveType_Capsule:
			AddBoundsCapsule(InAABB, InPrimitive);
			break;
		case idcoli::PrimitiveType_CharCapsule:
			AddBoundsCapsule(InAABB, InPrimitive);
			break;
		case idcoli::PrimitiveType_CharSphere:
			AddBoundsSphere(InAABB, InPrimitive);
			break;
		case idcoli::PrimitiveType_InvertedBox:
			AddBoundsBox(InAABB, InPrimitive);
			break;
		case idcoli::PrimitiveType_InvertedCapsule:
			AddBoundsCapsule(InAABB, InPrimitive);
			break;
	}
}

void idcoli::Primitive::AddBoundsSphere(idcoli::AABB& InAABB, const idcoli::Primitive& InPrimitive)
{
	idcoli::AABB::AddSphere(InAABB, InPrimitive.Sphere.Center, InPrimitive.Sphere.Radius);
}

void idcoli::Primitive::AddBoundsBox(idcoli::AABB& InAABB, const idcoli::Primitive& InPrimitive)
{
	idcoli::AABB::AddAABB(InAABB, InPrimitive.Box.AABB);
}

void idcoli::Primitive::AddBoundsCapsule(idcoli::AABB& InAABB, const idcoli::Primitive& InPrimitive)
{
	idcoli::AABB::AddAABB(InAABB, InPrimitive.Capsule.AABB);
}

void idcoli::Primitive::GetShape(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			GetShapeSphere(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_Box:
			GetShapeBox(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_Capsule:
			GetShapeCapsule(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_CharCapsule:
			GetShapeCapsule(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_CharSphere:
			GetShapeSphere(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_Poli:
			GetShapePoli(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_InvertedBox:
			GetShapeBox(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
		case idcoli::PrimitiveType_InvertedCapsule:
			GetShapeCapsule(OutPos, OutVec, bOutVec, OutRadius, OutHeight, InPrimitive);
			break;
	}
}

void idcoli::Primitive::GetShapeSphere(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive)
{
	OutPos = InPrimitive.Sphere.Center;
	OutVec = mm::Vec3::Zero;
	bOutVec = false;
	OutRadius = InPrimitive.Sphere.Radius;
	OutHeight = InPrimitive.Sphere.Radius * 2.0f;
}

void idcoli::Primitive::GetShapeBox(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive)
{
	OutPos = InPrimitive.Box.Center;
	OutVec = mm::Vec3::Zero;
	bOutVec = false;
	OutRadius = InPrimitive.Box.Size.X;
	OutHeight = InPrimitive.Box.Size.Y;
}

void idcoli::Primitive::GetShapeCapsule(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive)
{
	OutPos = InPrimitive.Capsule.Bottom;
	OutVec = InPrimitive.Capsule.Vector;
	bOutVec = true;
	OutRadius = InPrimitive.Capsule.Radius;
	OutHeight = mm::Math::Sqrt(InPrimitive.Capsule.HeightSqr) + (InPrimitive.Capsule.Radius * 2.0f);
}

void idcoli::Primitive::GetShapePoli(mm::Vec3& OutPos, mm::Vec3& OutVec, bool& bOutVec, float& OutRadius, float& OutHeight, const idcoli::Primitive& InPrimitive)
{
	const idcoli::bin::InstanceData& InstanceData = InPrimitive.Poli.Part->InstanceData;

	OutPos = mm::Mat44::GetTranslation(InstanceData.WorldMatrix);
	OutVec = mm::Vec3::Zero;
	bOutVec = false;
	OutRadius = (InstanceData.AABBMax.x - InstanceData.AABBMin.x) * 0.5f;
	OutHeight = OutRadius * 2.0f;
}

bool idcoli::Primitive::TestCheckSphere(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestCheckSphereSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestCheckSphereBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestCheckSphereCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestCheckSphereCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestCheckSphereSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestCheckSphereInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestCheckSphereInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestCheckSphereSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereSphereImpl(true, InResult, InInput.Primitive.Sphere, InPrimitive.Sphere);
}

bool idcoli::Primitive::TestCheckSphereBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereBoxImpl(true, InResult, InInput.Primitive.Sphere, InPrimitive.Box);
}

bool idcoli::Primitive::TestCheckSphereCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereCapsuleImpl(true, InResult, InInput.Primitive.Sphere, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestCheckSphereInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereInvertedBoxImpl(true, InResult, InInput.Primitive.Sphere, InPrimitive.Box);
}

bool idcoli::Primitive::TestCheckSphereInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereInvertedCapsuleImpl(true, InResult, InInput.Primitive.Sphere, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestCheckCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestCheckCapsuleSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestCheckCapsuleBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestCheckCapsuleCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestCheckCapsuleCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestCheckCapsuleSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestCheckCapsuleInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestCheckCapsuleInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestCheckCapsuleSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleSphereImpl(true, InResult, InInput.Primitive.Capsule, InPrimitive.Sphere);
}

bool idcoli::Primitive::TestCheckCapsuleBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleBoxImpl(true, InResult, InInput.Primitive.Capsule, InPrimitive.Box);
}

bool idcoli::Primitive::TestCheckCapsuleCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleCapsuleImpl(true, InResult, InInput.Primitive.Capsule, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestCheckCapsuleInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleInvertedBoxImpl(true, InResult, InInput.Primitive.Capsule, InPrimitive.Box);
}

bool idcoli::Primitive::TestCheckCapsuleInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleInvertedCapsuleImpl(true, InResult, InInput.Primitive.Capsule, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestCheckBox(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestCheckBoxSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestCheckBoxCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestCheckBoxCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestCheckBoxSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestCheckBoxInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestCheckBoxSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereBoxImpl(true, InResult, InPrimitive.Sphere, InInput.Primitive.Box);
}

bool idcoli::Primitive::TestCheckBoxCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleBoxImpl(true, InResult, InPrimitive.Capsule, InInput.Primitive.Box);
}

bool idcoli::Primitive::TestCheckBoxInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleBoxImpl(true, InResult, InPrimitive.Capsule, InInput.Primitive.Box);
}

bool idcoli::Primitive::TestCheckLine(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestCheckLineSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestCheckLineBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestCheckLineCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestCheckLineCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestCheckLineSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestCheckLineInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestCheckLineInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestCheckLineSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineSphereImpl(true, InResult, InInput.Primitive.Line, InPrimitive.Sphere, false, false);
}

bool idcoli::Primitive::TestCheckLineBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(true, InResult, InInput.Primitive.Line, InPrimitive.Box, false, false);
}

bool idcoli::Primitive::TestCheckLineCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(true, InResult, InInput.Primitive.Line, InPrimitive.Capsule, false, false);
}

bool idcoli::Primitive::TestCheckLineInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(true, InResult, InInput.Primitive.Line, InPrimitive.Box, false, true);
}

bool idcoli::Primitive::TestCheckLineInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(true, InResult, InInput.Primitive.Line, InPrimitive.Capsule, false, true);
}

bool idcoli::Primitive::TestCheckRay(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestCheckRaySphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestCheckRayBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestCheckRayCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestCheckRayCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestCheckRaySphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestCheckRayInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestCheckRayInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestCheckRaySphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineSphereImpl(true, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Sphere, false, false) or TestLineSphereImpl(true, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Sphere, true, false);
}

bool idcoli::Primitive::TestCheckRayBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(true, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Box, false, false) or TestLineBoxImpl(true, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Box, true, false);
}

bool idcoli::Primitive::TestCheckRayCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(true, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Capsule, false, false) or TestLineCapsuleImpl(true, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Capsule, true, false);
}

bool idcoli::Primitive::TestCheckRayInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(true, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Box, false, true) or TestLineBoxImpl(true, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Box, true, true);
}

bool idcoli::Primitive::TestCheckRayInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(true, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Capsule, false, true) or TestLineCapsuleImpl(true, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Capsule, true, true);
}

bool idcoli::Primitive::TestResultSphere(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestResultSphereSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestResultSphereBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestResultSphereCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestResultSphereCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestResultSphereSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestResultSphereInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestResultSphereInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestResultSphereSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereSphereImpl(false, InResult, InInput.Primitive.Sphere, InPrimitive.Sphere);
}

bool idcoli::Primitive::TestResultSphereBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereBoxImpl(false, InResult, InInput.Primitive.Sphere, InPrimitive.Box);
}

bool idcoli::Primitive::TestResultSphereCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereCapsuleImpl(false, InResult, InInput.Primitive.Sphere, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestResultSphereInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereInvertedBoxImpl(false, InResult, InInput.Primitive.Sphere, InPrimitive.Box);
}

bool idcoli::Primitive::TestResultSphereInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestSphereInvertedCapsuleImpl(false, InResult, InInput.Primitive.Sphere, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestResultCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestResultCapsuleSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestResultCapsuleBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestResultCapsuleCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestResultCapsuleCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestResultCapsuleSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestResultCapsuleInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestResultCapsuleInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestResultCapsuleSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleSphereImpl(false, InResult, InInput.Primitive.Capsule, InPrimitive.Sphere);
}

bool idcoli::Primitive::TestResultCapsuleBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleBoxImpl(false, InResult, InInput.Primitive.Capsule, InPrimitive.Box);
}

bool idcoli::Primitive::TestResultCapsuleCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleCapsuleImpl(false, InResult, InInput.Primitive.Capsule, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestResultCapsuleInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleInvertedBoxImpl(false, InResult, InInput.Primitive.Capsule, InPrimitive.Box);
}

bool idcoli::Primitive::TestResultCapsuleInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestCapsuleInvertedCapsuleImpl(false, InResult, InInput.Primitive.Capsule, InPrimitive.Capsule);
}

bool idcoli::Primitive::TestResultLine(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestResultLineSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestResultLineBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestResultLineCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestResultLineCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestResultLineSphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestResultLineInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestResultLineInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestResultLineSphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineSphereImpl(false, InResult, InInput.Primitive.Line, InPrimitive.Sphere, false, false);
}

bool idcoli::Primitive::TestResultLineBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(false, InResult, InInput.Primitive.Line, InPrimitive.Box, false, false);
}

bool idcoli::Primitive::TestResultLineCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(false, InResult, InInput.Primitive.Line, InPrimitive.Capsule, false, false);
}

bool idcoli::Primitive::TestResultLineInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(false, InResult, InInput.Primitive.Line, InPrimitive.Box, false, true);
}

bool idcoli::Primitive::TestResultLineInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(false, InResult, InInput.Primitive.Line, InPrimitive.Capsule, false, true);
}

bool idcoli::Primitive::TestResultRay(idcoli::Result& InResult, const idcoli::Input& InInput, idcoli::PrimitiveType InType, const idcoli::Primitive& InPrimitive)
{
	switch (InType)
	{
		case idcoli::PrimitiveType_Sphere:
			return TestResultRaySphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Box:
			return TestResultRayBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_Capsule:
			return TestResultRayCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharCapsule:
			return TestResultRayCapsule(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_CharSphere:
			return TestResultRaySphere(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedBox:
			return TestResultRayInvertedBox(InResult, InInput, InPrimitive);
		case idcoli::PrimitiveType_InvertedCapsule:
			return TestResultRayInvertedCapsule(InResult, InInput, InPrimitive);
	}

	return false;
}

bool idcoli::Primitive::TestResultRaySphere(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineSphereImpl(false, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Sphere, false, false) or TestLineSphereImpl(false, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Sphere, true, false);
}

bool idcoli::Primitive::TestResultRayBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(false, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Box, false, false) or TestLineBoxImpl(false, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Box, true, false);
}

bool idcoli::Primitive::TestResultRayCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(false, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Capsule, false, false) or TestLineCapsuleImpl(false, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Capsule, true, false);
}

bool idcoli::Primitive::TestResultRayInvertedBox(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineBoxImpl(false, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Box, false, true) or TestLineBoxImpl(false, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Box, true, true);
}

bool idcoli::Primitive::TestResultRayInvertedCapsule(idcoli::Result& InResult, const idcoli::Input& InInput, const idcoli::Primitive& InPrimitive)
{
	return TestLineCapsuleImpl(false, InResult, InInput.Primitive.Ray.LineFront, InPrimitive.Capsule, false, true) or TestLineCapsuleImpl(false, InResult, InInput.Primitive.Ray.LineBack, InPrimitive.Capsule, true, true);
}
