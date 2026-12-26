#include "GfPcAiTaskFieldCheckWarp.h"

#include "GfComPropertyPc.h"
#include "GfGamePlayerFormation.h"
#include "GfObjPropertyPc.h"
#include "GfObjUtil.h"
#include "GfPcAiCommon.h"

GfPcAiTaskFieldCheckWarp::GfPcAiTaskFieldCheckWarp(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldCheckWarp::~GfPcAiTaskFieldCheckWarp()
{
}

bool GfPcAiTaskFieldCheckWarp::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (InBlackboard.PropertyComponent->IsDead())
	{
		return false;
	}

	if (InBlackboard.PropertyComponent->IsSpecialAction())
	{
		return false;
	}

	if (InBlackboard.Flags.TestAny(GfPcAiBlackboardFieldFlag_WaterWarp, GfPcAiBlackboardFieldFlag_WaterWarpBuddy, GfPcAiBlackboardFieldFlag_WallJump, GfPcAiBlackboardFieldFlag_BigJump))
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldCheckWarp::Update(GfPcAiBlackboardField& InBlackboard)
{
	const GfPcWarpParams* WarpParams = InBlackboard.PropertyComponent->GetWarpParams();

	if (InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_Stuck))
	{
		StuckElapsed += InBlackboard.UpdateInfo->ElapsedGameTime;
	}
	else
	{
		StuckElapsed = 0.0f;
	}

	const fw::Transform& Transform = InBlackboard.PropertyComponent->GetTransform();

	if (InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb))
	{
		if (not InBlackboard.PropertyComponent->IsBuddy())
		{
			const GfPcAiWallParams* AiWallParams = InBlackboard.PropertyComponent->GetAiWallParams();
			fw::Transform FollowTransform;
			mm::Vec3 PushVector;

			if (InBlackboard.GetWallFollowTransform(FollowTransform) and not InBlackboard.PropertyComponent->CalcParentPlayerPush(FollowTransform.Position, AiWallParams->EscapeRange, PushVector))
			{
				if (mm::Math::Abs(FollowTransform.Position.Y - Transform.Position.Y) >= WarpParams->DistanceVertWall or mm::Vec3::DistanceXZ(Transform.Position, FollowTransform.Position) >= WarpParams->DistanceHorzWall)
				{
					InBlackboard.PropertyComponent->SetWarp(GfPcWarpType_Wall, FollowTransform);
				}
			}
		}
	}
	else
	{
		uint32 FormationIndex = InBlackboard.PropertyComponent->GetFormationIndex();

		if (GfObjHandle FollowObjHandle = GfGamePlayerFormation::GetFollowObjHandle(FormationIndex))
		{
			if (GfObjPropertyPc* FollowPropertyPc = GfObjUtil::GetPropertyPc(FollowObjHandle))
			{
				if (not mm::OneOf(FollowPropertyPc->State, GfPropertyPcState_Air, GfPropertyPcState_Slide) and not FollowPropertyPc->bDiving)
				{
					mm::Vec3 TargetPos = GfGamePlayerFormation::GetTargetPos(FormationIndex);

					if (StuckElapsed >= WarpParams->StuckTime
						or mm::Math::Abs(TargetPos.Y - Transform.Position.Y) >= WarpParams->DistanceVert
						or mm::Vec3::DistanceXZ(Transform.Position, TargetPos) >= WarpParams->DistanceHorz)
					{
						mm::Quat TargetRot = GfGamePlayerFormation::GetFollowTransform(FormationIndex).Rotation;

						InBlackboard.PropertyComponent->SetWarp(GfPcWarpType_Normal, fw::Transform(TargetPos, TargetRot));
					}
				}
			}
		}
	}
}

void GfPcAiTaskFieldCheckWarp::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	if (bInActive)
	{
		StuckElapsed = 0.0f;
	}
}
