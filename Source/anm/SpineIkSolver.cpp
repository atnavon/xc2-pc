#include "SpineIkSolver.h"

#include "Transform.h"

void anm::SpineIkSolver::Solve(const anm::SpineIkSolverDesc& InDesc, const anm::SpineIkSolverInput& InInput, anm::Transform& InOutBone0MS, anm::Transform& InOutBone1MS, anm::SpineIkSolverOutput& OutOutput)
{
	mm::Vec3 Target2DMS = mm::Vec3::NormalizeXZ(InInput.TargetMS);
	float Angle = mm::Math::Abs(mm::Vec3::Angle(Target2DMS, InInput.LimitAxisMS));
	mm::Vec3 NormalMS = mm::Vec3::Cross(mm::Vec3::UnitZ, Target2DMS);
	float Direction;

	if (mm::Vec3::Dot(NormalMS, mm::Vec3::UnitY) < 0.0f)
	{
		Direction = -1.0f;
	}
	else
	{
		Direction = 1.0f;
	}

	float Angle0 = 0.0f;
	float Angle1 = 0.0f;

	if (InInput.Weight0 > 0.0f)
	{
		Angle0 = InInput.Weight0 * mm::Math::Min((Angle - InDesc.ThresholdAngle0) * InDesc.Response0, InDesc.LimitAngle0);
	}

	if (InInput.Weight1 > 0.0f)
	{
		Angle1 = InInput.Weight1 * mm::Math::Min((Angle - InDesc.ThresholdAngle1) * InDesc.Response1, InDesc.LimitAngle1);
	}

	if (Angle0 > 0.0f)
	{
		OutOutput.bChanged0 = true;
		OutOutput.Angle0 = Angle0;

		InOutBone0MS.Rotation = mm::Quat::Mul(InOutBone0MS.Rotation, mm::Quat::NormalAngle(mm::Vec3::UnitY, Direction * Angle0));
	}
	else
	{
		OutOutput.bChanged0 = false;
		OutOutput.Angle0 = 0.0f;
	}

	if (Angle1 > 0.0f)
	{
		OutOutput.bChanged1 = true;
		OutOutput.Angle1 = Angle1;

		InOutBone1MS.Rotation = mm::Quat::Mul(InOutBone1MS.Rotation, mm::Quat::NormalAngle(mm::Vec3::UnitY, Direction * Angle1));
	}
	else
	{
		OutOutput.bChanged1 = false;
		OutOutput.Angle1 = 0.0f;
	}
}
