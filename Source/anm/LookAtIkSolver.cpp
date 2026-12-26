#include "LookAtIkSolver.h"

#include "Transform.h"
#include "Util.h"

void anm::LookAtIkSolver::Solve(const anm::LookAtIkSolverLimit& InLimit, const mm::Vec3& InTargetMS, float InWeight, anm::Transform& InOutBoneMS, const anm::LookAtIkSolverRangeLimit* InRangeLimit)
{
	MM_ASSERT(not mm::Vec3::IsNearlyZero(InLimit.ForwardLS));
	MM_ASSERT(not mm::Vec3::IsNearlyZero(InLimit.LimitAxisMS));
	MM_ASSERT(mm::Math::IsWithin(InLimit.LimitAngle, 0.0f, MM_PI));

	float LimitAngle = InLimit.LimitAngle;

	if (InRangeLimit)
	{
		MM_ASSERT(not mm::Vec3::IsNearlyZero(InRangeLimit->UpAxisMS));
		MM_ASSERT(mm::Math::IsWithin(InRangeLimit->AngleUp, -MM_HALF_PI, MM_HALF_PI));
		MM_ASSERT(mm::Math::IsWithin(InRangeLimit->AngleDown, -MM_HALF_PI, MM_HALF_PI));
		MM_ASSERT(mm::Math::IsWithin(InRangeLimit->AngleLeft, -MM_PI, MM_PI));
		MM_ASSERT(mm::Math::IsWithin(InRangeLimit->AngleRight, -MM_PI, MM_PI));

		LimitAngle = mm::Math::Max(mm::Math::Max(mm::Math::Max(InRangeLimit->AngleLeft, InRangeLimit->AngleRight), InRangeLimit->AngleDown), InRangeLimit->AngleUp);
	}

	mm::Vec3 VectorMS = InTargetMS - InOutBoneMS.Position;
	float Distance = mm::Vec3::Length(VectorMS);
	mm::Vec3 DirectionMS = VectorMS / Distance;

	if (mm::Vec3::Dot(DirectionMS, InLimit.LimitAxisMS) < mm::Math::Cos(LimitAngle))
	{
		mm::Vec3 LimitNormalMS = mm::Vec3::Cross(InLimit.LimitAxisMS, DirectionMS);
		mm::Quat LimitRotationMS = mm::Quat::AxisAngle(LimitNormalMS, LimitAngle);

		DirectionMS = mm::Quat::Rotate(LimitRotationMS, InLimit.LimitAxisMS);
	}

	if (InRangeLimit)
	{
		mm::Vec3 SideAxisMS = mm::Vec3::Cross(InRangeLimit->UpAxisMS, InLimit.LimitAxisMS);
		mm::Mat44 CoordinateMatrix = mm::Mat44(SideAxisMS, InRangeLimit->UpAxisMS, InLimit.LimitAxisMS);
		mm::Vec3 SphericalCoords = anm::Util::CartesianToSpherical(mm::Mat44::TransformDir(mm::Mat44::Transpose(CoordinateMatrix), DirectionMS));

		SphericalCoords.Y = mm::Math::Clamp(SphericalCoords.Y, -InRangeLimit->AngleDown, InRangeLimit->AngleUp);
		SphericalCoords.Z = mm::Math::Clamp(SphericalCoords.Z, -InRangeLimit->AngleRight, InRangeLimit->AngleLeft);

		DirectionMS = mm::Mat44::TransformDir(CoordinateMatrix, anm::Util::SphericalToCartesian(SphericalCoords));
	}

	mm::Vec3 ForwardMS = mm::Quat::Rotate(InOutBoneMS.Rotation, InLimit.ForwardLS);
	float Angle = mm::Vec3::Angle(DirectionMS, ForwardMS) * InWeight;
	mm::Quat RotationMS = mm::Quat::Identity;

	if (Angle > 0.01f)
	{
		mm::Vec3 RotationAxisMS = mm::Vec3::Cross(ForwardMS, DirectionMS);

		if (not mm::Vec3::IsNearlyZero(RotationAxisMS))
		{
			RotationMS = mm::Quat::AxisAngle(RotationAxisMS, Angle);
		}
	}

	InOutBoneMS.Rotation = mm::Quat::Mul(InOutBoneMS.Rotation, RotationMS);
}
