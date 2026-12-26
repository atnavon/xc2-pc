#include "ObjTrigger.h"

#include "Binary.h"
#include "IObjList.h"
#include "ObjEnemy.h"
#include "ObjMapGimmick.h"
#include "ObjRoutedEnemy.h"
#include "Set.h"

gmk::ObjTrigger::ObjTrigger()
{
}

gmk::ObjTrigger::~ObjTrigger()
{
	gmk::ObjTrigger::Dispose();
}

void gmk::ObjTrigger::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	CreatePhantom();
	ApplyPopCondMatched(false);

	UpdateFunc = &gmk::ObjTrigger::SeqWaitCreateLists;
}

void gmk::ObjTrigger::Dispose()
{
	UpdateFunc = nullptr;

	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjTrigger::Update(float InDeltaTime)
{
	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjTrigger::CreatePhantom()
{
	if (CanCreateGameObj())
	{
		Phantom.Create(this, nullptr, false);
	}
}

void gmk::ObjTrigger::DisposePhantom()
{
	Phantom.Dispose();
}

void gmk::ObjTrigger::ApplyPopCondMatched(bool bInMatched)
{
	const gmk::bin::ObjTrigger& BinTrigger = GetBinData();

	if (BinTrigger.MapGimmickIndexEnd > BinTrigger.MapGimmickIndexStart)
	{
		gmk::IObjList* MapGimmickList = GetSet()->GetList(gmk::Type_MapGimmick);

		for (uint32 i = BinTrigger.MapGimmickIndexStart; i < BinTrigger.MapGimmickIndexEnd; ++i)
		{
			if (i < MapGimmickList->GetObjCount())
			{
				if (gmk::ObjMapGimmick* MapGimmickObj = MapGimmickList->GetObj(i)->TryAs<gmk::ObjMapGimmick>())
				{
					MapGimmickObj->SetTriggerPopCondMatched(bInMatched);
				}
			}
		}
	}

	if (BinTrigger.EnemyIndexEndIndex > BinTrigger.EnemyIndexStart)
	{
		gmk::IObjList* EnemyList = GetSet()->GetList(gmk::Type_Enemy);

		for (uint32 i = BinTrigger.EnemyIndexStart; i < BinTrigger.EnemyIndexEndIndex; ++i)
		{
			if (i < EnemyList->GetObjCount())
			{
				if (gmk::ObjEnemy* EnemyObj = EnemyList->GetObj(i)->TryAs<gmk::ObjEnemy>())
				{
					EnemyObj->SetTriggerPopCondMatched(bInMatched);
				}
			}
		}
	}

	if (BinTrigger.RoutedEnemyIndexEnd > BinTrigger.RoutedEnemyIndexStart)
	{
		gmk::IObjList* RoutedEnemyList = GetSet()->GetList(gmk::Type_RoutedEnemy);

		for (uint32 i = BinTrigger.RoutedEnemyIndexStart; i < BinTrigger.RoutedEnemyIndexEnd; ++i)
		{
			if (i < RoutedEnemyList->GetObjCount())
			{
				if (gmk::ObjRoutedEnemy* RoutedEnemyObj = RoutedEnemyList->GetObj(i)->TryAs<gmk::ObjRoutedEnemy>())
				{
					RoutedEnemyObj->SetTriggerPopCondMatched(bInMatched);
				}
			}
		}
	}
}

void gmk::ObjTrigger::SeqWaitCreateLists(float InDeltaTime)
{
	gmk::Set* Set = GetSet();

	if (gmk::IObjList* MapGimmickList = Set->GetList(gmk::Type_MapGimmick))
	{
		if (not MapGimmickList->IsEmpty())
		{
			if (not MapGimmickList->IsValid())
			{
				return;
			}
		}
	}

	if (gmk::IObjList* EnemyList = Set->GetList(gmk::Type_Enemy))
	{
		if (not EnemyList->IsEmpty())
		{
			if (not EnemyList->IsValid())
			{
				return;
			}
		}
	}

	if (gmk::IObjList* RoutedEnemyList = Set->GetList(gmk::Type_RoutedEnemy))
	{
		if (not RoutedEnemyList->IsEmpty())
		{
			if (not RoutedEnemyList->IsValid())
			{
				return;
			}
		}
	}

	ApplyPopCondMatched(false);

	UpdateFunc = &gmk::ObjTrigger::SeqUpdate;
}

void gmk::ObjTrigger::SeqUpdate(float InDeltaTime)
{
	ApplyPopCondMatched(Phantom.IsEnter());
}
