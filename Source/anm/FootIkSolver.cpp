#include "FootIkSolver.h"

#include "IRaycastInterface.h"
#include "Pose.h"
#include "TwoJointIkSolver.h"
#include "Util.h"

anm::FootIkSolver* anm::FootIkSolver::Create(const anm::FootIkSolverDesc& InDesc, mm::MemHandle InMemHandle)
{
	return mm::New<anm::FootIkSolver>(MM_TAG_ALLOC(InMemHandle), InDesc, InMemHandle);
}

anm::FootIkSolver::FootIkSolver(const anm::FootIkSolverDesc& InDesc, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Desc = InDesc;
	PrevGroundNormal = InDesc.WorldUp;
}

anm::FootIkSolver::~FootIkSolver()
{
}

void anm::FootIkSolver::Solve(const anm::FootIkSolverInput& InInput, anm::FootIkSolverOutput& OutOutput, anm::Pose* InPose)
{
	MM_ASSERT(InPose);
	MM_ASSERT(InInput.RaycastInterface);
	MM_ASSERT(mm::Math::IsWithin(InInput.OnOffGain, 0.0f, 1.0f));
	MM_ASSERT(mm::Math::IsWithin(InInput.GroundAscendGain, 0.0f, 1.0f));
	MM_ASSERT(mm::Math::IsWithin(InInput.GroundDescendGain, 0.0f, 1.0f));
	MM_ASSERT(mm::Math::IsWithin(InInput.FootPlantedGain, 0.0f, 1.0f));
	MM_ASSERT(mm::Math::IsWithin(InInput.FootRaisedGain, 0.0f, 1.0f));

	mm::Vec3 GroundPos = mm::Vec3::Zero;
	mm::Vec3 GroundNormal = mm::Vec3::Zero;
	anm::Transform InvWorldTransform = anm::Transform::Invert(InInput.WorldTransform);
	mm::Vec3 WorldUpMS = mm::Quat::Rotate(InvWorldTransform.Rotation, Desc.WorldUp);
	anm::Transform TransformMS = InPose->GetBoneMS(Desc.AnkleBoneIndex);
	float HeightMS = mm::Vec3::Dot(Desc.ModelUpMS, TransformMS.Position);
	mm::Vec3 CurPos = anm::Transform::TransformPos(InInput.WorldTransform, TransformMS.Position);
	mm::Vec3 TargetPosMS;
	float TargetHeight;
	bool bFadeIn = true;

	if (InInput.bEnablePlacement)
	{
		mm::Vec3 ForwardPosWS = anm::Transform::TransformPos(InInput.WorldTransform, anm::Transform::TransformPos(TransformMS, Desc.ForwardOffsetLS));

		if (CastFoot(InInput, CurPos, ForwardPosWS, GroundPos, GroundNormal))
		{
			TargetHeight = mm::Vec3::Dot(GroundPos, Desc.WorldUp);

			OutOutput.bGround = true;
			OutOutput.Offset = TargetHeight - mm::Vec3::Dot(Desc.WorldUp, InInput.WorldTransform.Position);

			float TargetHeightNoBlend = TargetHeight;

			if (FadeAlpha > FLT_EPSILON)
			{
				float RaisedAlpha = mm::Math::Alpha(HeightMS, Desc.PlantedAnkleHeightMS, Desc.RaisedAnkleHeightMS);
				float HeightAlpha = mm::Math::LerpStable(InInput.FootPlantedGain, InInput.FootRaisedGain, RaisedAlpha);

				if (TargetHeight >= PrevTargetHeight)
				{
					HeightAlpha *= InInput.GroundAscendGain;
				}
				else
				{
					HeightAlpha *= InInput.GroundDescendGain;
				}

				TargetHeight = mm::Math::Lerp(PrevTargetHeight, TargetHeight, HeightAlpha);
			}

			TargetPosMS = anm::Transform::TransformPos(InvWorldTransform, GroundPos + (Desc.WorldUp * (TargetHeight - TargetHeightNoBlend))) + (WorldUpMS * (HeightMS - InInput.DownOffset));

			float TargetHeightMS = mm::Vec3::Dot(TargetPosMS, Desc.ModelUpMS);
			float MaxHeightMS = mm::Math::Max(Desc.MaxAnkleHeightMS, TransformMS.Position.Y);
			float MinHeightMS = mm::Math::Min(Desc.MinAnkleHeightMS + InInput.DownOffset, TransformMS.Position.Y);

			if (TargetHeightMS > MaxHeightMS)
			{
				TargetPosMS += Desc.ModelUpMS * (MaxHeightMS - TargetHeightMS);
			}
			else if (TargetHeightMS < MinHeightMS)
			{
				OutOutput.bGround = false;
				OutOutput.Offset = 0.0f;

				GroundNormal = Desc.WorldUp;
				TargetPosMS = TransformMS.Position;
				TargetHeight = mm::Vec3::Dot(CurPos, Desc.WorldUp);
				bFadeIn = false;
			}

			HeightOffsetMS = mm::Vec3::Dot(TargetPosMS - TransformMS.Position, Desc.ModelUpMS);
		}
		else
		{
			OutOutput.bGround = false;
			OutOutput.Offset = 0.0f;

			GroundNormal = PrevGroundNormal;
			TargetPosMS = TransformMS.Position + (WorldUpMS * HeightOffsetMS);
			TargetHeight = mm::Vec3::Dot(CurPos, Desc.WorldUp) + HeightOffsetMS - HeightMS;
			bFadeIn = false;
		}
	}
	else
	{
		OutOutput.bGround = false;
		OutOutput.Offset = 0.0f;

		GroundNormal = PrevGroundNormal;
		TargetPosMS = TransformMS.Position + (WorldUpMS * HeightOffsetMS);
		TargetHeight = mm::Vec3::Dot(CurPos, Desc.WorldUp) + HeightOffsetMS - HeightMS;
		bFadeIn = false;
	}

	FadeAlpha = mm::Math::Sat(mm::Math::Lerp(FadeAlpha, bFadeIn ? 1.0f : 0.0f, InInput.OnOffGain));

	if (FadeAlpha > FLT_EPSILON)
	{
		anm::TwoJointIkSolverDesc TwoJointSolverDesc;

		TwoJointSolverDesc.Bone0Index = Desc.HipBoneIndex;
		TwoJointSolverDesc.Bone1Index = Desc.KneeBoneIndex;
		TwoJointSolverDesc.Bone2Index = Desc.AnkleBoneIndex;
		TwoJointSolverDesc.AxisLS = Desc.KneeAxisLS;
		TwoJointSolverDesc.CosMaxAngle = Desc.CosMaxKneeAngle;
		TwoJointSolverDesc.CosMinAngle = Desc.CosMinKneeAngle;

		anm::TwoJointIkSolverInput TwoJointSolverInput;

		TwoJointSolverInput.TargetPos = TargetPosMS;
		TwoJointSolverInput.TargetRot = TransformMS.Rotation;
		TwoJointSolverInput.Alpha0 = FadeAlpha;
		TwoJointSolverInput.Alpha1 = FadeAlpha;
		TwoJointSolverInput.Alpha2 = FadeAlpha;

		anm::TwoJointIkSolver::Solve(TwoJointSolverDesc, TwoJointSolverInput, InPose);

		mm::Vec3 GroundNormalMS = mm::Vec3::Normalize(anm::Transform::TransformDir(InvWorldTransform, GroundNormal));

		mm::Quat CurRot = InPose->GetRotationMS(Desc.AnkleBoneIndex);
		mm::Quat TargetAddRot = anm::Util::CalcShortestRotationLimit(mm::Vec3::Normalize(InInput.SlopeNormalMS), GroundNormalMS, Desc.RotationLimit);
		mm::Quat NewRot = mm::Quat::NlerpShortest(CurRot, mm::Quat::Mul(CurRot, TargetAddRot), FadeAlpha);

		InPose->SetRotationMS(Desc.AnkleBoneIndex, NewRot, true);
	}
	else
	{
		OutOutput.Offset = 0.0f;
	}

	PrevGroundNormal = GroundNormal;
	PrevTargetHeight = TargetHeight;

	OutOutput.GroundPos = GroundPos;
	OutOutput.GroundNormal = GroundNormal;
}

bool anm::FootIkSolver::CastFoot(const anm::FootIkSolverInput& InInput, const mm::Vec3& InPos1, const mm::Vec3& InPos2, mm::Vec3& OutPosition, mm::Vec3& OutNormal)
{
	mm::Vec3 RaycastDownVec = Desc.WorldUp * InInput.RaycastDown;
	mm::Vec3 RaycastUpVec = Desc.WorldUp * InInput.RaycastUp;
	mm::Vec3 HitPos1 = mm::Vec3::Zero;
	mm::Vec3 HitNormal1 = mm::Vec3::Zero;
	bool bHit1 = false;

	if (InInput.RaycastInterface and InInput.RaycastInterface->CastRay(InPos1 + RaycastUpVec, InPos1 - RaycastDownVec, HitPos1, HitNormal1))
	{
		bHit1 = true;
	}

	mm::Vec3 HitPos2 = mm::Vec3::Zero;
	mm::Vec3 HitNormal2 = mm::Vec3::Zero;
	bool bHit2 = false;

	if (not mm::Vec3::IsNearlyEqual(InPos1, InPos2))
	{
		if (InInput.RaycastInterface and InInput.RaycastInterface->CastRay(InPos2 + RaycastUpVec, InPos2 - RaycastDownVec, HitPos2, HitNormal2))
		{
			float Slope = mm::Vec3::Dot(HitNormal2, Desc.WorldUp);

			if (Slope > 0.0f)
			{
				bHit2 = true;

				float RaycastLength = InInput.RaycastDown + InInput.RaycastUp;
				float Offset = (RaycastLength * ((mm::Vec3::Dot(HitNormal2, InPos1 + RaycastUpVec) - mm::Vec3::Dot(HitNormal2, HitPos2)) / (RaycastLength * Slope))) - InInput.RaycastUp;

				HitPos2 = InPos1 - (Desc.WorldUp * Offset);
			}
		}
	}

	if (bHit1 and bHit2)
	{
		if (mm::Vec3::DistanceSqr(HitPos1, InPos1) <= mm::Vec3::DistanceSqr(HitPos2, InPos1))
		{
			OutPosition = HitPos1;
			OutNormal = HitNormal1;
		}
		else
		{
			OutPosition = HitPos2;
			OutNormal = HitNormal2;
		}

		return true;
	}
	else if (bHit1)
	{
		OutPosition = HitPos1;
		OutNormal = HitNormal1;

		return true;
	}
	else if (bHit2)
	{
		OutPosition = HitPos2;
		OutNormal = HitNormal2;

		return true;
	}

	return false;
}

const anm::FootIkSolverDesc& anm::FootIkSolver::GetDesc() const
{
	return Desc;
}
