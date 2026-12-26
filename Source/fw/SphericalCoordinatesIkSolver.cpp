#include "SphericalCoordinatesIkSolver.h"

#include "anm/Pose.h"
#include "anm/Transform.h"

fw::SphericalCoordinatesIkSolver* fw::SphericalCoordinatesIkSolver::Create(const fw::SphericalCoordinatesIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	fw::SphericalCoordinatesIkSolver* Solver = mm::New<fw::SphericalCoordinatesIkSolver>(MM_TAG_ALLOC(fw::Mem_Proc));

	if (not Solver->Setup(InParams, InBoneIndex, InFrame, InPose))
	{
		mm::SafeRelease(Solver);
	}

	return Solver;
}

fw::SphericalCoordinatesIkSolver::SphericalCoordinatesIkSolver()
{
}

fw::SphericalCoordinatesIkSolver::~SphericalCoordinatesIkSolver()
{
}

void fw::SphericalCoordinatesIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	if (not bEnable)
	{
		return;
	}

	mm::Vec3 TargetMS = fw::Transform::InverseTransformPos(Frame->GetWorldTransform(), Target);
	anm::Transform BoneMS = Pose->GetBoneMS(BoneIndex);

	anm::SphericalCoordinatesIkSolver::Solve(Limit, TargetMS, 0.0f, BoneMS);

	Pose->SetBoneMS(BoneIndex, BoneMS, true);
}

bool fw::SphericalCoordinatesIkSolver::Setup(const fw::SphericalCoordinatesIkParams* InParams, uint16 InBoneIndex, fw::ReferenceFrame* InFrame, anm::Pose* InPose)
{
	Bind(InFrame, InPose);

	if (InBoneIndex == NO_INDEX)
	{
		return false;
	}

	BoneIndex = InBoneIndex;
	Params = InParams;

	Limit.ForwardLS = mm::Quat::InverseRotate(Pose->GetRotationMS(BoneIndex), mm::Vec3::UnitZ);
	Limit.UpAxisMS = mm::Vec3::UnitY;
	Limit.bEnableAngleLimit = true;
	Limit.AngleUp = mm::Math::DegToRad(Params->LimitAngleUp);
	Limit.AngleDown = mm::Math::DegToRad(Params->LimitAngleDown);
	Limit.AngleLeft = mm::Math::DegToRad(Params->LimitAngleLeft);
	Limit.AngleRight = mm::Math::DegToRad(Params->LimitAngleRight);

	return true;
}

void fw::SphericalCoordinatesIkSolver::SetEnable(bool bInEnable)
{
	bEnable = bInEnable;
}
