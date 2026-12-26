#include "GfGmkLocator.h"

#include "GfDataShop.h"
#include "GfObjAcc.h"

#include "bdat/Sheet.h"

#include "fw/Transform.h"

#include "gmk/ObjCollection.h"
#include "gmk/ObjEnemy.h"
#include "gmk/ObjEnemyWave.h"
#include "gmk/ObjGrave.h"
#include "gmk/ObjJump.h"
#include "gmk/ObjKizunaTalk.h"
#include "gmk/ObjLandmark.h"
#include "gmk/ObjMapGimmick.h"
#include "gmk/ObjMapJump.h"
#include "gmk/ObjNpc.h"
#include "gmk/ObjRoutedEnemy.h"
#include "gmk/ObjRoutedNpc.h"
#include "gmk/ObjSalvage.h"
#include "gmk/ObjTreasureBox.h"
#include "gmk/ObjWarp.h"

bool GfGmkLocator::IsShop(gmk::Obj* InGmkObj)
{
	if (mm::OneOf(InGmkObj->GetType(), gmk::Type_Npc, gmk::Type_RoutedNpc))
	{
		if (uint32 ShopId = InGmkObj->GetSheet()->GetUInt16Check("ShopID", InGmkObj->GetId()))
		{
			uint32 ShopIconId = GfDataShop::GetIcon(ShopId);

			return not mm::OneOf(ShopIconId, GfIconId_ShopMercenaries, GfIconId_ShopExchangeQuest);
		}
	}

	return false;
}

bool GfGmkLocator::IsShopMinstrel(gmk::Obj* InGmkObj)
{
	if (mm::OneOf(InGmkObj->GetType(), gmk::Type_Npc, gmk::Type_RoutedNpc))
	{
		uint32 ShopId = InGmkObj->GetSheet()->GetUInt16Check("ShopID", InGmkObj->GetId());

		return ShopId == GfShopId_Minstrel;
	}

	return false;
}

GfGmkLocator::GfGmkLocator()
{
}

GfGmkLocator::~GfGmkLocator()
{
}

void GfGmkLocator::Create(const GfGmkLocatorParams& InParams)
{
	Dispose();

	Params = InParams;

	GmkAcc.Create(InParams.GmkObj);
}

void GfGmkLocator::Dispose()
{
	GmkAcc.Dispose();

	Params = GfGmkLocatorParams();
}

gmk::Obj* GfGmkLocator::GetGmkObj() const
{
	if (Params.bCurMap)
	{
		return GmkAcc.GetObj();
	}
	else
	{
		return Params.GmkObj;
	}
}

uint32 GfGmkLocator::GetPositionCount() const
{
	gmk::Obj* GmkObj = GetGmkObj();

	if (not GmkObj or not GmkObj->IsValid())
	{
		return 0;
	}

	switch (GmkObj->GetType())
	{
		case gmk::Type_Enemy:
		{
			gmk::ObjEnemy* EnemyObj = GmkObj->As<gmk::ObjEnemy>();

			if (EnemyObj->IsPopCondMatchedExceptDist())
			{
				return mm::Math::Max(EnemyObj->GetGameObjCount(), 1);
			}

			break;
		}
		case gmk::Type_RoutedEnemy:
		{
			gmk::ObjRoutedEnemy* RoutedEnemyObj = GmkObj->As<gmk::ObjRoutedEnemy>();

			if (RoutedEnemyObj->IsPopCondMatchedExceptDist())
			{
				return mm::Math::Max(RoutedEnemyObj->GetGameObjCount(), 1);
			}

			break;
		}
		case gmk::Type_Npc:
		{
			gmk::ObjNpc* NpcObj = GmkObj->As<gmk::ObjNpc>();

			if (NpcObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_RoutedNpc:
		{
			gmk::ObjRoutedNpc* RoutedNpcObj = GmkObj->As<gmk::ObjRoutedNpc>();

			if (RoutedNpcObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_TreasureBox:
		{
			gmk::ObjTreasureBox* TreasureBoxObj = GmkObj->As<gmk::ObjTreasureBox>();

			if (TreasureBoxObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_Landmark:
		{
			gmk::ObjLandmark* LandmarkObj = GmkObj->As<gmk::ObjLandmark>();

			if (LandmarkObj->IsPopCondMatched())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_Collection:
		{
			gmk::ObjCollection* CollectionObj = GmkObj->As<gmk::ObjCollection>();

			if (CollectionObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_Salvage:
		{
			gmk::ObjSalvage* SalvageObj = GmkObj->As<gmk::ObjSalvage>();

			if (SalvageObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_MapGimmick:
		{
			gmk::ObjMapGimmick* MapGimmickObj = GmkObj->As<gmk::ObjMapGimmick>();

			if (not MapGimmickObj->IsFinished() and MapGimmickObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_Grave:
		{
			gmk::ObjGrave* GraveObj = GmkObj->As<gmk::ObjGrave>();

			if (GraveObj->IsEnemyDefeated())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_KizunaTalk:
		{
			gmk::ObjKizunaTalk* KizunaTalkObj = GmkObj->As<gmk::ObjKizunaTalk>();

			if (KizunaTalkObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_Jump:
		{
			gmk::ObjJump* JumpObj = GmkObj->As<gmk::ObjJump>();

			if (JumpObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_Warp:
		{
			gmk::ObjWarp* WarpObj = GmkObj->As<gmk::ObjWarp>();

			if (WarpObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_MapJump:
		{
			gmk::ObjMapJump* MapJumpObj = GmkObj->As<gmk::ObjMapJump>();

			if (MapJumpObj->IsActive())
			{
				return 1;
			}

			break;
		}
		case gmk::Type_EnemyWave:
		{
			gmk::ObjEnemyWave* EnemyWaveObj = GmkObj->As<gmk::ObjEnemyWave>();

			if (EnemyWaveObj->IsPopCondMatchedExceptDist())
			{
				return 1;
			}

			break;
		}
	}

	return 0;
}

mm::Vec3 GfGmkLocator::GetPosition(uint32 InIndex) const
{
	gmk::Obj* GmkObj = GetGmkObj();
	GfObjHandle ObjHandle;

	switch (GmkObj->GetType())
	{
		case gmk::Type_Enemy:
		case gmk::Type_RoutedEnemy:
		case gmk::Type_Npc:
		case gmk::Type_RoutedNpc:
		case gmk::Type_TreasureBox:
		case gmk::Type_Collection:
		case gmk::Type_Salvage:
		case gmk::Type_MapGimmick:
		case gmk::Type_Grave:
		case gmk::Type_KizunaTalk:
		case gmk::Type_EnemyWave:
			ObjHandle = GmkObj->GetGameObjHandle(InIndex);
			break;
		case gmk::Type_Landmark:
		case gmk::Type_MapJump:
			return GmkObj->GetPosition();
		case gmk::Type_Jump:
			return GmkObj->As<gmk::ObjJump>()->GetStartPos();
		case gmk::Type_Warp:
			return GmkObj->As<gmk::ObjWarp>()->GetPos(0);
		default:
			return mm::Vec3::Zero;
	}

	GfObjAcc ObjAcc(ObjHandle);

	if (ObjAcc.IsValidTransform())
	{
		return ObjAcc.GetWorldTransformNoSync().Position;
	}
	else
	{
		return GmkObj->GetPosition();
	}
}
