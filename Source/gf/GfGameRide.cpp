#include "GfGameRide.h"

#include "GfComBehaviorPc.h"
#include "GfComTransform.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGamePlayerFormation.h"
#include "GfGameScene.h"
#include "GfGameTarget.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjPropertyPc.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"

#include "fw/ReferenceFrame.h"

void GfGameRide::SetRideOn(bool bInEnable)
{
	if (bInEnable)
	{
		This->RideOn();
	}
	else
	{
		This->GetDown(GfGameManager::GetPartyLeader());
	}
}

bool GfGameRide::TestRideOn()
{
	return This->VehicleObjHandle and This->RiderObjHandle;
}

bool GfGameRide::IsRideOnPair()
{
	if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(GfGameManager::GetPartyLeader()))
	{
		return GfGameScene::IsRideParty(ObjSetup->PartyIndex);
	}

	return false;
}

bool GfGameRide::IsVehicle(GfObjHandle InObjHandle)
{
	return InObjHandle and This->VehicleObjHandle == InObjHandle;
}

bool GfGameRide::IsRider(GfObjHandle InObjHandle)
{
	return InObjHandle and This->RiderObjHandle == InObjHandle;
}

GfObjHandle GfGameRide::GetVehicle()
{
	return This->VehicleObjHandle;
}

GfObjHandle GfGameRide::GetRider()
{
	return This->RiderObjHandle;
}

GfGameRide::GfGameRide()
{
	GfEventManager::AddListener(this);
}

GfGameRide::~GfGameRide()
{
	GfEventManager::RemoveListener(this);
}

bool GfGameRide::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgGameRideEvent::MessageId:
			ProcMsgGameRideEvent(InSender, InMsg.As<GfMsgGameRideEvent>());
			return true;
	}

	return false;
}

void GfGameRide::IGfEvent_PartyReturnFieldState(uint32 InPartyIndex)
{
	if (InPartyIndex == 0 and IsRideOnPair() and (not VehicleObjHandle or not RiderObjHandle))
	{
		RideOn();
	}
}

void GfGameRide::RideOn()
{
	if (TestRideOn())
	{
		GetDown(GfGameManager::GetPartyLeader());
	}

	GfObjHandle LeaderObjHandle = GfGamePlayerFormation::GetObjHandle(0);
	uint32 PartyIndex = GfGameParty::GetPartyIndex(LeaderObjHandle);

	if (PartyIndex == NO_INDEX)
	{
		return;
	}

	RiderObjHandle = GfGameParty::GetHandleDriver(PartyIndex);
	VehicleObjHandle = GfGameParty::GetHandleBlade(PartyIndex);

	if (not TestRideOn())
	{
		RiderObjHandle = GfObjHandle();
		VehicleObjHandle = GfObjHandle();

		return;
	}

	if (LeaderObjHandle == RiderObjHandle)
	{
		if (GfObj* VehicleObj = GfObjUtil::GetObj(VehicleObjHandle))
		{
			if (GfObjPropertyPc* RiderPropertyPc = GfObjUtil::GetPropertyPc(RiderObjHandle))
			{
				GfMsgPcFieldWarp WarpMsg;

				WarpMsg.Transform = RiderPropertyPc->Transform;
				WarpMsg.bImmediate = true;

				VehicleObj->ReceiveMessage(this, WarpMsg);
			}

			GfMsgPcFieldChangeControlMode ChangeControlModeMsg;

			ChangeControlModeMsg.Mode = GfPcControlMode_Pad;

			VehicleObj->ReceiveMessage(this, ChangeControlModeMsg);
		}

		GfGamePlayerFormation::SwapFormation(RiderObjHandle, VehicleObjHandle);
	}

	if (GfObj* RiderObj = GfObjUtil::GetObj(RiderObjHandle))
	{
		GfMsgPcFieldGetFallMaxHeight GetFallMaxHeightMsg;

		RiderObj->ReceiveMessage(this, GetFallMaxHeightMsg);

		GfObjUtil::ChangeLayer(RiderObjHandle, GfObjLayer_Game2);

		if (GfComBehaviorPc* RiderBehaviorComponent = RiderObj->GetBehaviorPcComponent())
		{
			RiderBehaviorComponent->SetEnableAttach(false);
		}

		GfObjUtil::MountToBone(RiderObjHandle, VehicleObjHandle, "EX_ride");

		GfComTransform* RiderTransformComponent = RiderObj->GetTransformComponent();

		RiderTransformComponent->GetRootFrame()->SetLocalTransform(fw::Transform::Identity);
		RiderTransformComponent->GetRootFrame()->SyncWorldTransform();

		GfMsgPcFieldChangeControlMode ChangeControlModeMsg;

		ChangeControlModeMsg.Mode = GfPcControlMode_Ride;

		RiderObj->ReceiveMessage(this, ChangeControlModeMsg);

		if (GetFallMaxHeightMsg.bValid)
		{
			if (GfObj* VehicleObj = GfObjUtil::GetObj(VehicleObjHandle))
			{
				GfMsgPcFieldSetFallMaxHeight SetFallMaxHeightMsg;

				SetFallMaxHeightMsg.MaxHeight = GetFallMaxHeightMsg.MaxHeight;

				VehicleObj->ReceiveMessage(this, SetFallMaxHeightMsg);
			}
		}
	}
}

void GfGameRide::GetDown(GfObjHandle InPartyLeaderObjHandle)
{
	if (not TestRideOn())
	{
		return;
	}

	if (GfObj* RiderObj = GfObjUtil::GetObj(RiderObjHandle))
	{
		GfMsgPcFieldChangeControlMode ChangeControlModeMsg;

		if (RiderObjHandle == InPartyLeaderObjHandle)
		{
			ChangeControlModeMsg.Mode = GfPcControlMode_Pad;
		}
		else
		{
			ChangeControlModeMsg.Mode = GfPcControlMode_Ai;
		}

		RiderObj->ReceiveMessage(this, ChangeControlModeMsg);
	}

	GfObjUtil::ChangeLayer(RiderObjHandle, GfObjLayer_Game1);
	GfObjUtil::UnmountFromBone(RiderObjHandle);

	float WaterHeight = 0.0f;
	float WaterDepth = 0.0f;
	bool bWater = false;

	if (RiderObjHandle == InPartyLeaderObjHandle)
	{
		GfObjPropertyPc* VehciclePropertyPc = GfObjUtil::GetPropertyPc(VehicleObjHandle);

		WaterHeight = VehciclePropertyPc->WaterHeight;
		WaterDepth = VehciclePropertyPc->WaterDepth;
		bWater = VehciclePropertyPc->State == GfPropertyPcState_Water;

		GfGamePlayerFormation::SwapFormation(RiderObjHandle, VehicleObjHandle);

		if (GfObj* VehicleObj = GfObjUtil::GetObj(VehicleObjHandle))
		{
			GfMsgPcFieldChangeControlMode ChangeControlModeMsg;

			ChangeControlModeMsg.Mode = GfPcControlMode_Ai;

			VehicleObj->ReceiveMessage(this, ChangeControlModeMsg);

			uint32 FormationIndex = GfGamePlayerFormation::FindMember(VehicleObjHandle);

			GfMsgPcFieldWarp WarpMsg;

			WarpMsg.Transform.Rotation = GfGamePlayerFormation::GetTransform(0).Rotation;
			WarpMsg.Transform.Position = GfGamePlayerFormation::GetNaviGoalPos(FormationIndex);
			WarpMsg.bImmediate = true;

			VehicleObj->ReceiveMessage(this, WarpMsg);
		}
	}

	if (GfObj* RiderObj = GfObjUtil::GetObj(RiderObjHandle))
	{
		uint32 FormationIndex = GfGamePlayerFormation::FindMember(RiderObjHandle);

		GfMsgPcFieldWarp WarpMsg;

		WarpMsg.Transform.Rotation = GfGamePlayerFormation::GetTransform(FormationIndex).Rotation;
		WarpMsg.Transform.Position = GfGamePlayerFormation::GetNaviGoalPos(FormationIndex);

		if (bWater)
		{
			float ChestHeight = GfObjUtil::GetPropertyPc(RiderObjHandle)->ChestHeight;

			WarpMsg.Transform.Position.Y = WaterHeight - mm::Math::Min(WaterDepth, ChestHeight);
		}

		WarpMsg.bImmediate = true;

		RiderObj->ReceiveMessage(this, WarpMsg);
	}

	VehicleObjHandle = GfObjHandle();
	RiderObjHandle = GfObjHandle();
}

void GfGameRide::ProcMsgGameRideEvent(fw::MessageObj* InSender, GfMsgGameRideEvent& InMsg)
{
	switch (InMsg.Type)
	{
		case GfGameRideEventType_RideOn:
		{
			RideOn();

			break;
		}
		case GfGameRideEventType_Battle:
		{
			GetDown(GfGameManager::GetPartyLeader());

			if (not TestRideOn())
			{
				GfGameTarget::DisableAccessTarget();

				if (GfObj* PartyLeaderObj = GfObjUtil::GetObj(GfGameManager::GetPartyLeader()))
				{
					GfMsgPcBattleStart BattleStartMsg;

					BattleStartMsg.Condition = GfPcBattleStartCondition_DrawWeapon;

					PartyLeaderObj->ReceiveMessage(this, BattleStartMsg);
				}
			}

			break;
		}
		case GfGameRideEventType_GetDown:
		{
			GetDown(GfGameManager::GetPartyLeader());

			break;
		}
	}
}
