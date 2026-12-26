#include "GfPcAiTaskFieldSensor.h"

#include "GfComPropertyPc.h"
#include "GfEnvSensor.h"
#include "GfGamePlayerFormation.h"
#include "GfMessage.h"
#include "GfObj.h"

GfPcAiTaskFieldSensor::GfPcAiTaskFieldSensor(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldSensor::~GfPcAiTaskFieldSensor()
{
}

void GfPcAiTaskFieldSensor::Update(GfPcAiBlackboardField& InBlackboard)
{
	GfComPropertyPc* PropertyComponent = InBlackboard.PropertyComponent;
	const GfPcAiSensorParams* Params = PropertyComponent->GetAiSensorParams();

	uint32 FormationIndex = PropertyComponent->GetFormationIndex();

	InBlackboard.FollowPos = GfGamePlayerFormation::GetFollowTransform(FormationIndex).Position;
	InBlackboard.GoalPos = GfGamePlayerFormation::GetNaviGoalPos(FormationIndex);

	if (PropertyComponent->IsStuck(InBlackboard.UpdateInfo->ElapsedGameTime, Params->StuckThreshold))
	{
		InBlackboard.Flags.Set(GfPcAiBlackboardFieldFlag_Stuck);
	}
	else
	{
		InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_Stuck);
	}

	GfEnvSensor& EnvSensor = PropertyComponent->GetEnvSensor();

	InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_Obstacle);

	if (EnvSensor.IsObstacle())
	{
		float Angle = mm::Math::ACos(mm::Plane::Dot(EnvSensor.GetObstacleInfo()->Plane, mm::Vec3::UnitY));

		if (mm::Math::RadToDeg(Angle) > Params->ObstacleAngle)
		{
			InBlackboard.Flags.Set(GfPcAiBlackboardFieldFlag_Obstacle);
		}
	}

	if (InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_Obstacle))
	{
		InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_Jump);

		if (not EnvSensor.IsObstacleJump())
		{
			if (not EnvSensor.IsDamage() or (EnvSensor.GetDamageInfo()->Height - PropertyComponent->GetTransform().Position.Y) > Params->EnableJumpCeil)
			{
				if (-mm::Plane::Distance(EnvSensor.GetObstacleInfo()->Plane, InBlackboard.GoalPos) >= Params->EnableJumpOffset)
				{
					InBlackboard.Flags.Set(GfPcAiBlackboardFieldFlag_Jump);
				}
			}
		}
	}

	if (InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_BigJump))
	{
		InBlackboard.WaitTime -= InBlackboard.UpdateInfo->ElapsedGameTime;

		if (InBlackboard.WaitTime <= 0.0f)
		{
			GfMsgPcFieldBigJump BigJumpMsg;

			InBlackboard.PropertyComponent->GetObj()->ReceiveMessage(BigJumpMsg);

			if (BigJumpMsg.bSuccess or InBlackboard.WaitTime <= -5.0f)
			{
				InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_BigJump);
			}
		}
	}
	else if (InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WaterWarp))
	{
		InBlackboard.WaitTime -= InBlackboard.UpdateInfo->ElapsedGameTime;

		if (InBlackboard.WaitTime <= 0.0f)
		{
			GfMsgPcFieldWaterWarp WaterWarpMsg;

			InBlackboard.PropertyComponent->GetObj()->ReceiveMessage(WaterWarpMsg);

			if (WaterWarpMsg.bSuccess or InBlackboard.WaitTime <= -5.0f)
			{
				InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WaterWarp);
			}
		}
	}
	else if (InBlackboard.Flags.Test(GfPcAiBlackboardFieldFlag_WaterWarpBuddy))
	{
		InBlackboard.WaitTime -= InBlackboard.UpdateInfo->ElapsedGameTime;

		if (InBlackboard.WaitTime <= 0.0f)
		{
			GfMsgPcFieldWaterWarpBuddy WaterWarpBuddyMsg;

			InBlackboard.PropertyComponent->GetObj()->ReceiveMessage(WaterWarpBuddyMsg);

			if (WaterWarpBuddyMsg.bSuccess or InBlackboard.WaitTime <= -5.0f)
			{
				InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WaterWarpBuddy);
			}
		}
	}

	if (not PropertyComponent->IsWall())
	{
		InBlackboard.Flags.Clear(GfPcAiBlackboardFieldFlag_WallJump);
	}
}

void GfPcAiTaskFieldSensor::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	InBlackboard.PropertyComponent->SetEnvSensorCheck(GfEnvSensorFlag_ObstacleJump, bInActive);
}
