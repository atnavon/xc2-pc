#include "GfPcAiTaskFieldCheckWarpWaterDead.h"

#include "GfComEnvSensor.h"
#include "GfComPropertyPc.h"
#include "GfEnvSensor.h"
#include "GfGameManager.h"
#include "GfGamePlayerFormation.h"
#include "GfManager.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"

#include "fw/ParamList.h"

GfPcAiTaskFieldCheckWarpWaterDead::GfPcAiTaskFieldCheckWarpWaterDead(const char* InName)
	: GfPcAiTaskField(InName)
{
}

GfPcAiTaskFieldCheckWarpWaterDead::~GfPcAiTaskFieldCheckWarpWaterDead()
{
}

bool GfPcAiTaskFieldCheckWarpWaterDead::TestCondition(const GfPcAiBlackboardField& InBlackboard)
{
	if (not InBlackboard.PropertyComponent->IsWater())
	{
		return false;
	}

	if (not InBlackboard.PropertyComponent->IsDead())
	{
		return false;
	}

	return true;
}

void GfPcAiTaskFieldCheckWarpWaterDead::Update(GfPcAiBlackboardField& InBlackboard)
{
	Elapsed += InBlackboard.UpdateInfo->ElapsedGameTime;

	if (GfGameManager::IsBattle())
	{
		const GfPcBattleCommonParams* BattleCommonParams = GfManager::GetParamList(GfParamList_Battle)->GetParam<GfPcBattleCommonParams>(0);

		if (Elapsed >= BattleCommonParams->WaterWarpTime)
		{
			uint32 FormationIndex = InBlackboard.PropertyComponent->GetFormationIndex();

			if (GfObj* FollowObj = GfObjUtil::GetObj(GfGamePlayerFormation::GetFollowObjHandle(FormationIndex)))
			{
				GfComPropertyPc* FollowPropertyComponent = FollowObj->GetPropertyPcComponent();

				if (FollowPropertyComponent->IsBattle() and FollowPropertyComponent->GetWaterState() == GfPcWaterState_None)
				{
					mm::Vec3 TargetPos = GfGamePlayerFormation::GetNaviGoalPos(FormationIndex);
					mm::Quat TargetRot = GfGamePlayerFormation::GetFollowTransform(FormationIndex).Rotation;

					const GfEnvSensorParams* EnvSensorParams = InBlackboard.PropertyComponent->GetObj()->GetEnvSensorComponent()->GetParams();
					GfEnvSensorVertInfo VerticalInfo;
					GfEnvSensorVertPacket VerticalSearchPacket;

					VerticalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Ground);
					VerticalSearchPacket.CheckFlags.Set(GfEnvSensorFlag_Water);
					VerticalSearchPacket.DownDir = -mm::Vec3::UnitY;
					VerticalSearchPacket.StartDistance = -EnvSensorParams->SearchVertUp;
					VerticalSearchPacket.EndDistance = EnvSensorParams->SearchVertDown;
					VerticalSearchPacket.Data = &VerticalInfo;

					GfEnvSensor::SearchVertical(TargetPos, VerticalSearchPacket);

					if (not VerticalSearchPacket.ResultFlags.Test(GfEnvSensorFlag_Water) or (VerticalInfo.Water.Height - VerticalInfo.Ground.Position.Y) < 0.0f)
					{
						InBlackboard.PropertyComponent->SetWarp(GfPcWarpType_Normal, fw::Transform(TargetPos, TargetRot));
					}
				}
			}
		}
	}
}

void GfPcAiTaskFieldCheckWarpWaterDead::OnChangeActive(GfPcAiBlackboardField& InBlackboard, bool bInActive)
{
	if (bInActive)
	{
		Elapsed = 0.0f;
	}
}
