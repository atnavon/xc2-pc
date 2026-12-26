#include "GfPcAiBlackboardField.h"

#include "GfComPropertyPc.h"
#include "GfFieldLocalSteer.h"
#include "GfPcAiCommon.h"

bool GfPcAiBlackboardField::GetWallFollowTransform(fw::Transform& OutTransform)
{
	if (not Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb))
	{
		return false;
	}

	const GfPcAiWallParams* AiWallParams = PropertyComponent->GetAiWallParams();

	uint32 FollowTransformIndex = (PropertyComponent->GetFormationIndex() / 2) * AiWallParams->Delay;

	if (FollowTransformIndex >= WallFollowTransforms.GetSize())
	{
		return false;
	}

	OutTransform = WallFollowTransforms[FollowTransformIndex];

	return true;
}

bool GfPcAiBlackboardField::IsWallEndMove()
{
	if (Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb))
	{
		return false;
	}

	const GfPcAiWallParams* AiWallParams = PropertyComponent->GetAiWallParams();

	return not PropertyComponent->IsNearPlayer(WallLeavePos, AiWallParams->ClimbEndSafeRange);
}

void GfPcAiBlackboardField::ResetLocalSteer()
{
	if (not LocalSteer)
	{
		return;
	}

	LocalSteer->ClearCollision();
	LocalSteer->Reset();
}

void GfPcAiBlackboardField::UpdateLocalSteer()
{
	if (not LocalSteer or not LocalSteer->IsValid())
	{
		return;
	}

	mm::Vec3 InputVector = PropertyComponent->GetInputVector();

	bool bSteer = not Flags.Test(GfPcAiBlackboardFieldFlag_WallClimb) and not PropertyComponent->IsWall() and PropertyComponent->HasInputXY();

	if (bSteer)
	{
		LocalSteer->UpdateCollision(PropertyComponent->GetTransform().Position + mm::Vec3::NormalizeXZ(InputVector) * GfFieldLocalSteerParams().DistanceHorz);
	}
	else
	{
		LocalSteer->ClearCollision();
	}

	LocalSteer->Update(UpdateInfo->ElapsedGameTime);

	if (bSteer and LocalSteer->GetAngle() != 0.0f)
	{
		PropertyComponent->SetInputDirPow(LocalSteer->Apply(InputVector), mm::Vec2::Length(PropertyComponent->GetInputXY()));
	}
}
