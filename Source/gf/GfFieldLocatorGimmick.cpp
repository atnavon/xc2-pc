#include "GfFieldLocatorGimmick.h"

#include "GfBdat_FLD_QuestGimmick.h"
#include "GfGameUtil.h"
#include "GfQuestUtil.h"

#include "gmk/Manager.h"
#include "gmk/ObjCollection.h"
#include "gmk/ObjDoor.h"
#include "gmk/ObjElevator.h"
#include "gmk/ObjEnemyWave.h"
#include "gmk/ObjJump.h"
#include "gmk/ObjMapGimmick.h"
#include "gmk/ObjSalvage.h"
#include "gmk/ObjTreasureBox.h"
#include "gmk/ObjWarp.h"

GfFieldLocatorGimmick* GfFieldLocatorGimmick::Create(GfQuestHandle InQuestHandle, uint32 InTaskId)
{
	return mm::New<GfFieldLocatorGimmick>(MM_TAG_ALLOC(GfMem_Program), InQuestHandle, InTaskId);
}

GfFieldLocatorGimmick::GfFieldLocatorGimmick(GfQuestHandle InQuestHandle, uint32 InTaskId)
{
	QuestHandle = InQuestHandle;
	MapId = FLD_QuestGimmick_MapID(InTaskId);

	if (uint32 DoorId = FLD_QuestGimmick_DoorGimmickID(InTaskId))
	{
		GmkType = gmk::Type_Door;
		GmkId = DoorId;
	}
	else if (uint32 ElevatorId = FLD_QuestGimmick_ElevatorGimmickID(InTaskId))
	{
		GmkType = gmk::Type_Elevator;
		GmkId = ElevatorId;
	}
	else if (uint32 JumpId = FLD_QuestGimmick_JumpGimmickID(InTaskId))
	{
		GmkType = gmk::Type_Jump;
		GmkId = JumpId;
	}
	else if (uint32 MapGimmickId = FLD_QuestGimmick_MapGimmickID(InTaskId))
	{
		GmkType = gmk::Type_MapGimmick;
		GmkId = MapGimmickId;
	}
	else if (uint32 WarpId = FLD_QuestGimmick_WarpGimmickID(InTaskId))
	{
		GmkType = gmk::Type_Warp;
		GmkId = WarpId;
	}
	else if (uint32 SalvageId = FLD_QuestGimmick_SalvagePointID(InTaskId))
	{
		GmkType = gmk::Type_Salvage;
		GmkId = SalvageId;
	}
	else if (uint32 TreasureBoxId = FLD_QuestGimmick_TboxPopID(InTaskId))
	{
		GmkType = gmk::Type_TreasureBox;
		GmkId = TreasureBoxId;
	}
	else if (uint32 EnemyWaveId = FLD_QuestGimmick_EnemyWaveID(InTaskId))
	{
		GmkType = gmk::Type_EnemyWave;
		GmkId = EnemyWaveId;
	}
	else if (uint32 CollectionId = FLD_QuestGimmick_CollectionPopID(InTaskId))
	{
		GmkType = gmk::Type_Collection;
		GmkId = CollectionId;
	}

	IconId = GfGameUtil::GetQuestIconId(GfQuestUtil::IsScenario(QuestHandle) ? GfQuestIconType_Scenario : GfQuestIconType_Objective);

	if (IconId == NO_INDEX)
	{
		IconId = GfIconId_Scenario;
	}
}

GfFieldLocatorGimmick::~GfFieldLocatorGimmick()
{
}

void GfFieldLocatorGimmick::Update()
{
	PositionCount = 0;

	if (GmkType == gmk::Type_COUNT or not GmkId)
	{
		return;
	}

	gmk::Obj* GmkObj = gmk::Manager::Get().FindObjById(GmkType, GmkId);

	if (not GmkObj or not GmkObj->IsValid())
	{
		return;
	}

	switch (GmkType)
	{
		case gmk::Type_TreasureBox:
		{
			gmk::ObjTreasureBox* TreasureBoxObj = GmkObj->As<gmk::ObjTreasureBox>();

			if (TreasureBoxObj->IsPopCondMatchedExceptDist() and TreasureBoxObj->GetProgress() != gmk::TreasureBoxProgress_Open)
			{
				Position = GmkObj->GetPosition();
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_Collection:
		{
			if (GmkObj->As<gmk::ObjCollection>()->IsPopCondMatchedExceptDist())
			{
				Position = GmkObj->GetPosition();
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_Salvage:
		{
			if (GmkObj->As<gmk::ObjSalvage>()->IsPopCondMatchedExceptDist())
			{
				Position = GmkObj->GetPosition();
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_MapGimmick:
		{
			gmk::ObjMapGimmick* MapGimmickObj = GmkObj->As<gmk::ObjMapGimmick>();

			if (not MapGimmickObj->IsFinished() and MapGimmickObj->IsPopCondMatchedExceptDist())
			{
				Position = GmkObj->GetPosition();
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_Jump:
		{
			gmk::ObjJump* JumpObj = GmkObj->As<gmk::ObjJump>();

			if (JumpObj->IsPopCondMatchedExceptDist())
			{
				Position = JumpObj->GetStartPos();
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_Warp:
		{
			gmk::ObjWarp* WarpObj = GmkObj->As<gmk::ObjWarp>();

			if (WarpObj->IsPopCondMatchedExceptDist())
			{
				Position = WarpObj->GetPos(0);
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_Door:
		{
			if (GmkObj->As<gmk::ObjDoor>()->IsPopCondMatched())
			{
				Position = GmkObj->GetPosition();
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_Elevator:
		{
			if (GmkObj->As<gmk::ObjElevator>()->GetCompassPosition(Position))
			{
				PositionCount = 1;
			}

			break;
		}
		case gmk::Type_EnemyWave:
		{
			if (GmkObj->As<gmk::ObjEnemyWave>()->IsPopCondMatchedExceptDist())
			{
				Position = GmkObj->GetPosition();
				PositionCount = 1;
			}

			break;
		}
		default:
		{
			Position = mm::Vec3::Zero;
			PositionCount = 1;

			break;
		}
	}
}

uint32 GfFieldLocatorGimmick::GetPositionCount() const
{
	return PositionCount;
}

mm::Vec3 GfFieldLocatorGimmick::GetPosition(uint32 InIndex) const
{
	return Position;
}
