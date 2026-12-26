#include "ObjGrave.h"

#include "Binary.h"
#include "IObjList.h"
#include "Manager.h"
#include "ObjEnemy.h"
#include "ObjRoutedEnemy.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_maplist.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfGameManager.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjGrave::ObjGrave()
{
}

gmk::ObjGrave::~ObjGrave()
{
	gmk::ObjGrave::Dispose();
}

void gmk::ObjGrave::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();
	uint32 MapId = GfGameManager::GetMapId();

	PopId = Sheet->GetUInt16Check("en_popID", InParams.Id);

	float PopRadius = FLD_maplist_ene_disp_r(MapId);
	float PopHeight = FLD_maplist_ene_disp_h(MapId);
	float DepopRadius = FLD_maplist_ene_release_r(MapId);
	float DepopHeight = FLD_maplist_ene_release_h(MapId);

	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, PopRadius + DepopRadius, PopHeight + DepopHeight);

	if (gmk::Set* Set = GetSet())
	{
		gmk::IObjList* EnemyList = Set->GetList(gmk::Type_Enemy);
		gmk::IObjList* RoutedEnemyList = Set->GetList(gmk::Type_RoutedEnemy);

		if (const bdat::Sheet* EnemySheet = EnemyList->GetSheet())
		{
			EnemyId = EnemySheet->GetUInt16Check("ene1ID", PopId);
		}
		else if (const bdat::Sheet* RoutedEnemySheet = RoutedEnemyList->GetSheet())
		{
			EnemyId = RoutedEnemySheet->GetUInt16Check("ene1ID", PopId);
		}
	}
}

void gmk::ObjGrave::Dispose()
{
	DisposeGameObj(false);

	PopId = 0;
	EnemyId = 0;

	gmk::Obj::Dispose();
}

void gmk::ObjGrave::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (not PopId or not EnemyId)
	{
		return;
	}

	bEnemyDefeated = GfDataEnemy::GetDefeatCount(EnemyId) != 0;

	UpdateTargetable();

	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	if (CanPopGameObj())
	{
		CreateGameObj();
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObj(true);
	}
}

void gmk::ObjGrave::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);
	}
}

uint32 gmk::ObjGrave::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjGrave::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjGrave::UpdateTargetable()
{
	if (not GameObjHandle or not bWaitPop)
	{
		return;
	}

	if (gmk::Obj* EnemyObj = EnemyAcc.GetObj())
	{
		if (gmk::ObjEnemy* GmkEnemyObj = EnemyObj->TryAs<gmk::ObjEnemy>())
		{
			if (GmkEnemyObj->IsForcePopRequested() or GmkEnemyObj->GetGameObjCount() != 0)
			{
				return;
			}
		}
		else if (gmk::ObjRoutedEnemy* GmkRoutedEnemyObj = EnemyObj->TryAs<gmk::ObjRoutedEnemy>())
		{
			if (GmkRoutedEnemyObj->IsForcePopRequested() or GmkRoutedEnemyObj->GetGameObjCount() != 0)
			{
				return;
			}
		}
	}

	bWaitPop = false;

	gmk::Util::SetGameObjAccess(GameObjHandle, true);
}

void gmk::ObjGrave::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkMapObj(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjAccess(GameObjHandle, true);
	gmk::Util::SetGameObjDisp(GameObjHandle, true);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
	GameObjSetup->Scale = mm::Vec3(GetBinData().Scale * 0.1f);
}

void gmk::ObjGrave::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
	}
	else
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjGrave::RequestPopEnemy()
{
	if (RequestPopEnemy(gmk::Type_Enemy))
	{
		return true;
	}

	if (RequestPopEnemy(gmk::Type_RoutedEnemy))
	{
		return true;
	}

	return false;
}

bool gmk::ObjGrave::RequestPopEnemy(gmk::Type InType)
{
	if (not PopId or not EnemyId)
	{
		return false;
	}

	gmk::Obj* EnemyObj = gmk::Manager::Get().FindObjById(InType, PopId);

	if (not EnemyObj)
	{
		return false;
	}

	EnemyAcc.Create(EnemyObj);

	gmk::EnemyForcePopParams ForcePopParams;

	ForcePopParams.BattleDelay = 2.0f;
	ForcePopParams.bPopAll = Params.Id == 67;

	if (InType == gmk::Type_Enemy)
	{
		if (not EnemyObj->As<gmk::ObjEnemy>()->RequestForcePop(ForcePopParams))
		{
			return false;
		}
	}
	else if (InType == gmk::Type_RoutedEnemy)
	{
		if (not EnemyObj->As<gmk::ObjRoutedEnemy>()->RequestForcePop(ForcePopParams))
		{
			return false;
		}
	}
	else
	{
		return false;
	}

	bWaitPop = true;

	gmk::Util::SetGameObjAccess(GameObjHandle, false);

	return true;
}

bool gmk::ObjGrave::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not bEnemyDefeated)
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjGrave::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not bEnemyDefeated)
	{
		return true;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, GetPosition()))
	{
		return true;
	}

	return false;
}

uint32 gmk::ObjGrave::GetEnemyId() const
{
	return EnemyId;
}

bool gmk::ObjGrave::IsEnemyDefeated() const
{
	return bEnemyDefeated;
}
