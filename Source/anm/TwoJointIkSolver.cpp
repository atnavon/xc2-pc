#include "TwoJointIkSolver.h"

#include "Pose.h"
#include "Transform.h"
#include "Util.h"

void anm::TwoJointIkSolver::Solve(const anm::TwoJointIkSolverDesc& InDesc, const anm::TwoJointIkSolverInput& InInput, anm::Pose* InPose)
{
	if (InInput.bTranslate or InInput.bRotate)
	{
		if (InInput.bTranslate)
		{
			mm::Vec3 Bone0Pos = InPose->GetPositionMS(InDesc.Bone0Index);
			mm::Vec3 Bone1Pos = InPose->GetPositionMS(InDesc.Bone1Index);
			mm::Vec3 Bone2Pos;
			mm::Vec3 TargetPos;

			if (InInput.bRotate)
			{
				TargetPos = InInput.TargetPos - mm::Quat::Rotate(InInput.TargetRot, mm::Quat::InverseRotate(InDesc.OffsetRot, InDesc.OffsetPos));
				Bone2Pos = InPose->GetPositionMS(InDesc.Bone2Index);
			}
			else
			{
				TargetPos = InInput.TargetPos;
				Bone2Pos = anm::Transform::TransformPos(InPose->GetBoneMS(InDesc.Bone2Index), InDesc.OffsetPos);
			}

			mm::Vec3 AxisMS = mm::Vec3::Normalize(mm::Quat::Rotate(InPose->GetRotationMS(InDesc.Bone1Index), InDesc.AxisLS));

			mm::Vec3 Vec01 = Bone1Pos - Bone0Pos;
			mm::Vec3 Vec01ProjAxis = mm::Vec3::Project(Vec01, AxisMS);
			mm::Vec3 Vec01ProjPlane = Vec01 - Vec01ProjAxis;
			mm::Vec3 Vec12 = Bone2Pos - Bone1Pos;
			mm::Vec3 Vec12ProjAxis = mm::Vec3::Project(Vec12, AxisMS);
			mm::Vec3 Vec12ProjPlane = Vec12 - Vec12ProjAxis;
			mm::Vec3 Vec0T = TargetPos - Bone0Pos;

			float Len0T = mm::Vec3::LengthSqr(Vec0T);
			float LenProjPlane01 = mm::Vec3::LengthSqr(Vec01ProjPlane);
			float LenProjPlane12 = mm::Vec3::LengthSqr(Vec12ProjPlane);
			float LenProjAxis0102 = mm::Vec3::LengthSqr(Vec01ProjAxis - Vec12ProjAxis);

			float CurAngle1 = mm::Math::ACos(-mm::Vec3::Dot(mm::Vec3::Normalize(Vec01ProjPlane), mm::Vec3::Normalize(Vec12ProjPlane)));
			float TargetAngle1 = mm::Math::ACos(mm::Math::Clamp((Len0T - LenProjAxis0102 - LenProjPlane01 - LenProjPlane12) / (-2.0f * mm::Math::Sqrt(LenProjPlane01) * sqrtf(LenProjPlane12)), InDesc.CosMaxAngle, InDesc.CosMinAngle));

			mm::Quat AddRot1 = mm::Quat::NormalAngle(AxisMS, (CurAngle1 - TargetAngle1) * InInput.Alpha1);
			mm::Quat NewRot1 = mm::Quat::Normalize(mm::Quat::Mul(InPose->GetRotationMS(InDesc.Bone1Index), AddRot1));

			InPose->SetRotationMS(InDesc.Bone1Index, NewRot1, true);

			if (InInput.bRotate)
			{
				Bone2Pos = InPose->GetPositionMS(InDesc.Bone2Index);
			}
			else
			{
				Bone2Pos = anm::Transform::TransformPos(InPose->GetBoneMS(InDesc.Bone2Index), InDesc.OffsetPos);
			}

			mm::Quat TargetAddRot0 = anm::Util::CalcShortestRotation(mm::Vec3::Normalize(Bone2Pos - Bone0Pos), mm::Vec3::Normalize(Vec0T));
			mm::Quat AddRot0 = mm::Quat::NlerpShortest(mm::Quat::Identity, TargetAddRot0, InInput.Alpha0);
			mm::Quat NewRot0 = mm::Quat::Normalize(mm::Quat::Mul(InPose->GetRotationMS(InDesc.Bone0Index), AddRot0));

			InPose->SetRotationMS(InDesc.Bone0Index, NewRot0, true);
		}

		if (InInput.bRotate)
		{
			mm::Quat TargetRot2 = mm::Quat::Normalize(mm::Quat::Mul(InInput.TargetRot, mm::Quat::Invert(InDesc.OffsetRot)));
			mm::Quat NewRot2 = mm::Quat::NlerpShortest(InPose->GetRotationMS(InDesc.Bone2Index), TargetRot2, InInput.Alpha2);

			InPose->SetRotationMS(InDesc.Bone2Index, NewRot2, true);
		}
	}
}
