#include "GfComBehaviorGmk.h"

#include "GfBdat_MSG_fld_salvagepoint.h"
#include "GfComAsm.h"
#include "GfComCollider.h"
#include "GfComTransform.h"
#include "GfDataMenu.h"
#include "GfFieldParts.h"
#include "GfGameObjManager.h"
#include "GfGameUtil.h"
#include "GfMenuCallContext.h"
#include "GfMenuObjTargetInfo.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjSetupGimmick.h"
#include "GfObjSetupMapPart.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"
#include "GfPlayFactory.h"

#include "bdat/Sheet.h"

#include "fw/ColiMoveObj.h"
#include "fw/ColiObj.h"
#include "fw/ReferenceFrame.h"

#include "gmk/IObjList.h"
#include "gmk/Obj.h"
#include "gmk/ObjElevator.h"
#include "gmk/ObjJump.h"
#include "gmk/ObjSalvageLocator.h"
#include "gmk/ObjWarp.h"
#include "gmk/RouteNavi.h"
#include "gmk/Set.h"
#include "gmk/Util.h"

GfComBehaviorGmk::GfComBehaviorGmk()
{
}

GfComBehaviorGmk::~GfComBehaviorGmk()
{
	if (RouteNavi)
	{
		RouteNavi->Dispose();

		mm::SafeDelete(GfMem_Program, RouteNavi);
	}
}

bool GfComBehaviorGmk::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgPcGetLookPoint::MessageId:
			ProcMsgPcGetLookPoint(InSender, InMsg.As<GfMsgPcGetLookPoint>());
			return true;
		case GfMsgPcFieldGetAccessType::MessageId:
			ProcMsgPcFieldGetAccessType(InSender, InMsg.As<GfMsgPcFieldGetAccessType>());
			return true;
		case GfMsgPcFieldNotifyAction::MessageId:
			ProcMsgPcFieldNotifyAction(InSender, InMsg.As<GfMsgPcFieldNotifyAction>());
			return true;
		case GfMsgPcFieldNotifySkillEvent::MessageId:
			ProcMsgPcFieldNotifySkillEvent(InSender, InMsg.As<GfMsgPcFieldNotifySkillEvent>());
			return true;
		case GfMsgPcGetElevatorLift::MessageId:
			ProcMsgPcGetElevatorLift(InSender, InMsg.As<GfMsgPcGetElevatorLift>());
			return true;
	}

	return GfComBehavior::ReceiveMessage(InSender, InMsg);
}

void GfComBehaviorGmk::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (RouteNavi)
	{
		fw::ReferenceFrame* Frame = GetObj()->GetTransformComponent()->GetFrame();
		mm::Vec3 Position = Frame->GetSyncedWorldPosition();

		RouteNavi->Update(Position);

		mm::Vec3 Direction = RouteNavi->GetGoalPosition() - Position;

		if (not mm::Vec3::IsNearlyZero(Direction))
		{
			Direction = mm::Vec3::Normalize(Direction);
		}

		if (fw::ColiMoveObj* ColiObj = GetColiObj())
		{
			ColiObj->SetMoveVector(Direction * 2.0f * InUpdateInfo.ElapsedGameTime);

			Frame->MakeWorldTransform();
		}
	}

	if (bBigObj)
	{
		if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
		{
			float PrevAnimTime = BigObjAnimTime;

			BigObjAnimElapsed += InUpdateInfo.ElapsedGameTime;
			BigObjAnimTime = AsmComponent->GetLocalTime();

			if (BigObjAnimTime < PrevAnimTime and BigObjAnimElapsed >= 120.0f)
			{
				BigObjAnimElapsed = 0.0f;

				AsmComponent->ExecCommand(mm::ThreadRand::Bool() ? "C_uniqueB" : "C_uniqueA");
			}
		}
	}
}

void GfComBehaviorGmk::Cleanup()
{
	DisposeMenuObj();

	mm::SafeRelease(LookPointFrame);
}

void GfComBehaviorGmk::Setup()
{
	LookPointFrame = GetObj()->GetTransformComponent()->GetFrame();

	CreateMenuObj();

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
	{
		if (mm::OneOf(GmkObj->GetType(), gmk::Type_MapObj, gmk::Type_RoutedMapObj))
		{
			if (GfObjSetupGimmick* GmkObjSetup = GfObjUtil::GetSetupGimmick(GetObjHandle()))
			{
				if (GmkObjSetup->bBigObj)
				{
					bBigObj = true;
					BigObjAnimTime = 0.0f;
					BigObjAnimElapsed = 0.0f;
				}
			}
		}
	}

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
	{
		if (GmkObj->GetType() == gmk::Type_RoutedMapObj)
		{
			gmk::IObjList* ObjList = GmkObj->GetList();
			gmk::RouteNaviParams RouteNaviParams;

			RouteNaviParams.RouteObjSetId = GmkObj->GetSet()->GetId();
			RouteNaviParams.RouteObjType = GmkObj->GetType();

			for (uint32 i = 0; i < ObjList->GetObjCount(); ++i)
			{
				if (ObjList->GetObj(i) == GmkObj)
				{
					RouteNaviParams.RouteObjIndex = i;
				}
			}

			RouteNaviParams.AcceptanceRadius = 0.5f;
			RouteNaviParams.AcceptanceHeight = 1.0f;

			RouteNavi = mm::New<gmk::RouteNavi>(MM_TAG_ALLOC(GfMem_Program));
			RouteNavi->Create(RouteNaviParams);

			fw::ColiCharacterParams ColliderParams;

			ColliderParams.Type = fw::ColiObjType_Movable;
			ColliderParams.Priority = GfColiPrio_StaticGmk;
			ColliderParams.bCollisionGround = false;
			ColliderParams.bCollisionChar = true;
			ColliderParams.Shape.Type = fw::ColiShapeType_Box;
			ColliderParams.Shape.Box.Size = mm::Vec3(5.5f, 0.1f, 5.5f);
			ColliderParams.Shape.Box.bInvert = false;

			GetObj()->GetColliderComponent()->CreateCharacterCollider(0, ColliderParams, nullptr, true);
		}
	}
}

void GfComBehaviorGmk::CreateMenuObj()
{
	DisposeMenuObj();

	GfObjSetupGimmick* ObjSetup = GfObjUtil::GetSetupGimmick(GetObjHandle());

	if (ObjSetup->bTargetInfo)
	{
		GfMenuTargetInfoOpenOtherParams OpenParams;

		OpenParams.ObjHandle = GetObjHandle();
		OpenParams.Name = GfGameUtil::GetGmkName(GetObjHandle());

		if (OpenParams.Name)
		{
			if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
			{
				switch (GmkObj->GetType())
				{
					case gmk::Type_Collection:
					{
						OpenParams.bSymbol = true;
						OpenParams.ShopId = 2;

						break;
					}
					case gmk::Type_Salvage:
					{
						OpenParams.bSymbol = true;
						OpenParams.PointName = ui::Str(fld_salvagepoint, GmkObj->GetSheet()->GetUInt16Check("SalvagePointName", GmkObj->GetId()));

						break;
					}
					case gmk::Type_KizunaTalk:
					{
						OpenParams.bSymbol = true;
						OpenParams.ShopId = 1;

						break;
					}
				}

				OpenParams.Offset = GfDataMenu::GetMenuOffset(GfGameUtil::GetUIOffsetId(GetObjHandle()));

				MenuCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

				GfMenuObjTargetInfo::OpenOther(MenuCallContext, OpenParams);
			}
		}
	}
}

void GfComBehaviorGmk::DisposeMenuObj()
{
	if (MenuCallContext)
	{
		GfMenuObjTargetInfo::Close(MenuCallContext);

		mm::SafeRelease(MenuCallContext);
	}
}

void GfComBehaviorGmk::SetActivateCollision(bool bInActivate)
{
	if (fw::ColiObj* ColiObj = GetColiObj())
	{
		ColiObj->SetActivate(bInActivate);
	}
}

void GfComBehaviorGmk::ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg)
{
	if (LookPointFrame)
	{
		InMsg.Point = LookPointFrame->GetSyncedWorldPosition();
		InMsg.bValid = true;
	}
}

void GfComBehaviorGmk::ProcMsgPcFieldGetAccessType(fw::MessageObj* InSender, GfMsgPcFieldGetAccessType& InMsg)
{
	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
	{
		switch (GmkObj->GetType())
		{
			case gmk::Type_TreasureBox:
			case gmk::Type_Collection:
			case gmk::Type_BattleChallengeReward:
			{
				InMsg.Type = GfPcAccessType_Open;

				break;
			}
			case gmk::Type_Salvage:
			{
				InMsg.Type = GfPcAccessType_Use;
				InMsg.bSalvage = true;

				break;
			}
			case gmk::Type_SalvageLocator:
			{
				if (GmkObj->As<gmk::ObjSalvageLocator>()->IsTreasure())
				{
					InMsg.Type = GfPcAccessType_Open;
				}
				else
				{
					InMsg.Type = GfPcAccessType_Use;
				}

				break;
			}
			case gmk::Type_Jump:
			{
				InMsg.Type = GfPcAccessType_Jump;

				break;
			}
			case gmk::Type_Warp:
			{
				InMsg.Type = GfPcAccessType_Warp;

				break;
			}

			default:
			{
				InMsg.Type = GfPcAccessType_Use;

				break;
			}
		}
	}
}

void GfComBehaviorGmk::ProcMsgPcFieldNotifyAction(fw::MessageObj* InSender, GfMsgPcFieldNotifyAction& InMsg)
{
	if (InMsg.Type == GfPcFieldActionType_Stop)
	{
		return;
	}

	if (not GetObj()->TestAttributeFlag(GfObjAttributeFlag_Access))
	{
		return;
	}

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
	{
		bool bAccess = false;

		switch (GmkObj->GetType())
		{
			case gmk::Type_Event:
			case gmk::Type_KizunaTalk:
			case gmk::Type_EnemyWave:
			case gmk::Type_Door:
			case gmk::Type_Elevator:
				bAccess = true;
				break;
			case gmk::Type_TreasureBox:
			case gmk::Type_SalvageLocator:
			case gmk::Type_BattleChallengeReward:
				bAccess = GfPlayFactory::CreateTreasureBox(GetObjHandle());
				break;
			case gmk::Type_Collection:
				bAccess = GfPlayFactory::CreateCollect(GetObjHandle());
				break;
			case gmk::Type_Salvage:
				bAccess = GfPlayFactory::CreateSalvage(GetObjHandle());
				break;
			case gmk::Type_MapGimmick:
				bAccess = GfPlayFactory::CreateMapGimmick(GetObjHandle());
				break;
			case gmk::Type_Grave:
				bAccess = GfPlayFactory::CreateGrave(GetObjHandle());
				break;
			case gmk::Type_Jump:
				bAccess = GfPlayFactory::CreateJump(GetObjHandle());
				break;
			case gmk::Type_Warp:
				bAccess = GfPlayFactory::CreateWarp(GetObjHandle());
				break;
		}

		if (bAccess)
		{
			GmkObj->OnPlayerAccessed(GetObjHandle());
		}
	}
}

void GfComBehaviorGmk::ProcMsgPcFieldNotifySkillEvent(fw::MessageObj* InSender, GfMsgPcFieldNotifySkillEvent& InMsg)
{
	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
	{
		if (gmk::ObjJump* GmkJumpObj = GmkObj->TryAs<gmk::ObjJump>())
		{
			if (InMsg.Type == GfPcSkillEventType_Start)
			{
				GmkJumpObj->DisableEffect();
			}
			else
			{
				GmkJumpObj->EnableEffect();

				CreateMenuObj();
			}
		}
		else if (gmk::ObjWarp* GmkWarpObj = GmkObj->TryAs<gmk::ObjWarp>())
		{
			if (InMsg.Type == GfPcSkillEventType_Start)
			{
				GmkWarpObj->DisableEffect();
			}
			else
			{
				GmkWarpObj->EnableEffect();

				CreateMenuObj();
			}
		}
	}
}

void GfComBehaviorGmk::ProcMsgPcGetElevatorLift(fw::MessageObj* InSender, GfMsgPcGetElevatorLift& InMsg)
{
	InMsg.LiftObjHandles.Clear();

	if (gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(GetObjHandle()))
	{
		if (gmk::ObjElevator* GmkElevatorObj = GmkObj->TryAs<gmk::ObjElevator>())
		{
			if (const GfFieldPartInfo* LiftPartInfo = GfFieldParts::FindPartInfo(GmkElevatorObj->GetLiftPartId()))
			{
				for (GfObjHandle GameObjHandle : *GfGameObjManager::GetObjList(GfObjType_MapPart))
				{
					if (GfObjSetupMapPart* GameObjSetup = GfObjUtil::GetSetupMapPart(GameObjHandle))
					{
						if (GameObjSetup->LodId == LiftPartInfo->LodId and not InMsg.LiftObjHandles.IsFull())
						{
							InMsg.LiftObjHandles.Add(GameObjHandle);
						}
					}
				}
			}

			InMsg.bLiftSwitch = GmkElevatorObj->IsLiftSwitch(GetObjHandle());
		}
	}
}

fw::ColiMoveObj* GfComBehaviorGmk::GetColiObj() const
{
	if (GfComCollider* ColliderComponent = GetObj()->GetColliderComponent())
	{
		return mm::RTTI::Cast<fw::ColiMoveObj>(ColliderComponent->GetColiObj(0));
	}

	return nullptr;
}
