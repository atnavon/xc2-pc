#include "SphericalCoordinatesIkSolver.h"

#include "Transform.h"
#include "Util.h"

void anm::SphericalCoordinatesIkSolver::Solve(const anm::SphericalCoordinatesIkSolverLimit& InLimit, const mm::Vec3& InTargetMS, float InWeight, anm::Transform& InOutBoneMS)
{
	MM_ASSERT(not mm::Vec3::IsNearlyZero(InLimit.ForwardLS));
	MM_ASSERT(not mm::Vec3::IsNearlyZero(InLimit.UpAxisMS));

	mm::Vec3 VectorMS = InTargetMS - InOutBoneMS.Position;

	if (mm::Vec3::IsNearlyZero(VectorMS))
	{
		return;
	}

	mm::Vec3 DirectionMS = mm::Vec3::Normalize(VectorMS);
	mm::Vec3 ForwardMS = mm::Quat::Rotate(InOutBoneMS.Rotation, InLimit.ForwardLS);
	mm::Vec3 SideAxisMS = mm::Vec3::Cross(InLimit.UpAxisMS, ForwardMS);

	if (not mm::Vec3::IsNearlyZero(SideAxisMS))
	{
		SideAxisMS = mm::Vec3::Normalize(SideAxisMS);
	}

	mm::Vec3 DirectionLS = mm::Vec3(mm::Vec3::Dot(DirectionMS, SideAxisMS), mm::Vec3::Dot(DirectionMS, InLimit.UpAxisMS), mm::Vec3::Dot(DirectionMS, ForwardMS));
	mm::Vec3 SphericalCoords = anm::Util::CartesianToSpherical(DirectionLS);

	if (InLimit.bEnableAngleLimit)
	{
		SphericalCoords.Y = mm::Math::Clamp(SphericalCoords.Y, -InLimit.AngleDown, InLimit.AngleUp);
		SphericalCoords.Z = mm::Math::Clamp(SphericalCoords.Z, -InLimit.AngleLeft, InLimit.AngleRight);
	}

	InOutBoneMS.Rotation = mm::Quat::Mul(InOutBoneMS.Rotation, mm::Quat::YawPitchRoll(mm::Vec3(-SphericalCoords.Y, SphericalCoords.Z, 0.0f)));
}
