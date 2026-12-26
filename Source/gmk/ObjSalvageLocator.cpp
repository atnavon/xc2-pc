#include "ObjSalvageLocator.h"

#include "Binary.h"
#include "ObjSalvage.h"
#include "Util.h"

#include "gf/GfBdat_FLD_SalvageEnemySet.h"
#include "gf/GfBdat_FLD_SalvageItemSet.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupEnemy.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjSalvageLocator::ObjSalvageLocator()
{
}

gmk::ObjSalvageLocator::~ObjSalvageLocator()
{
	gmk::ObjSalvageLocator::Dispose();
}

void gmk::ObjSalvageLocator::Dispose()
{
	PopSetId = 0;
	EnemyArrangeId = 0;
	EnemyLevelRev = 0;
	DepopTreasureWaitDuration = 0.0f;
	DepopTreasureWaitElapsed = 0.0f;

	DisposeCollectDropItemEmitter();
	DisposeTreasureGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjSalvageLocator::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjSalvageLocator::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);

		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjSalvageLocator::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	bTreasureOpened = true;
}

uint32 gmk::ObjSalvageLocator::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjSalvageLocator::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjSalvageLocator::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	SyncDepopTreasure();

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

void gmk::ObjSalvageLocator::CreateCollectDropItemEmitter()
{
	GfFieldObjEmitterParams EmitterParams;

	EmitterParams.Position = GetPosition() + mm::Vec3(0.0f, 0.8f, 0.0f);
	EmitterParams.Rotation = GetRotation().Y;
	EmitterParams.ItemSetSheet = FLD_SalvageItemSet;
	EmitterParams.ItemSetId = PopSetId;
	EmitterParams.InitWaitTime = 0.25f;

	CollectDropItemEmitter.Create(EmitterParams);

	bCollectPop = true;
}

void gmk::ObjSalvageLocator::DisposeCollectDropItemEmitter()
{
	bCollectPop = false;

	CollectDropItemEmitter.Dispose();
}

void gmk::ObjSalvageLocator::CreateTreasureGameObj()
{
	DisposeTreasureGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkTreasureBox(FLD_SalvageItemSet, PopSetId);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, true);
	gmk::Util::SetGameObjAccess(GameObjHandle, true);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
	GameObjSetup->AsmState = "S_drop";
}

void gmk::ObjSalvageLocator::DisposeTreasureGameObj(bool bInFadeOut)
{
	bTreasureOpened = false;

	DisposeGameObj(bInFadeOut);
}

void gmk::ObjSalvageLocator::CreateEnemyGameObj()
{
	DisposeEnemyGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkEnemy(EnemyArrangeId, EnemyLevelRev, 2, GetPosition(), GetRotation(), true);

	if (not GameObjHandle)
	{
		return;
	}

	GfObjSetupEnemy* GameObjSetup = GfObjUtil::GetSetupEnemy(GameObjHandle);

	GameObjSetup->SetPopAction((GfEnemyPopAction)FLD_SalvageEnemySet_pop_act_type(PopSetId));

	gmk::Util::BindGameObj(GameObjHandle, this);

	bEnemyDead = false;
	bEnemyHome = false;
}

void gmk::ObjSalvageLocator::DisposeEnemyGameObj(bool bInFadeOut)
{
	DisposeGameObj(bInFadeOut);
}

void gmk::ObjSalvageLocator::Pop(uint32 InSetId, float InWaitDuration)
{
	PopSetId = InSetId;
	PopWaitElapsed = 0.0f;
	PopWaitDuration = InWaitDuration;

	UpdateFunc = &gmk::ObjSalvageLocator::SeqPopWait;
}

void gmk::ObjSalvageLocator::SetEnemyPopInfo(uint32 InArrangeId, uint32 InLevelRev)
{
	EnemyArrangeId = InArrangeId;
	EnemyLevelRev = InLevelRev;
}

void gmk::ObjSalvageLocator::DepopTreasure(float InWaitDuration)
{
	DepopTreasureWaitElapsed = 0.0f;
	DepopTreasureWaitDuration = InWaitDuration;
}

void gmk::ObjSalvageLocator::SyncDepopTreasure()
{
	if (GetLocatorType() == gmk::bin::SalvageLocatorType_Enemy and not bEnemyDead and not bEnemyHome)
	{
		if (Salvage)
		{
			Salvage->ForceDepopTreasure();
		}
	}
}

void gmk::ObjSalvageLocator::OnEnemyDead(GfObjHandle InGameObjHandle)
{
	bEnemyDead = true;
}

void gmk::ObjSalvageLocator::OnEnemyHome()
{
	bEnemyHome = true;
}

void gmk::ObjSalvageLocator::SetTargetable(bool bInEnable)
{
	gmk::Util::SetGameObjAccess(GameObjHandle, bInEnable);
}

void gmk::ObjSalvageLocator::SeqPopWait(float InDeltaTime)
{
	PopWaitElapsed += InDeltaTime;

	if (PopWaitElapsed >= PopWaitDuration)
	{
		UpdateFunc = &gmk::ObjSalvageLocator::SeqPop;
	}
}

void gmk::ObjSalvageLocator::SeqPop(float InDeltaTime)
{
	switch (GetLocatorType())
	{
		case gmk::bin::SalvageLocatorType_Collect:
		{
			if (not bCollectPop)
			{
				CreateCollectDropItemEmitter();
			}

			CollectDropItemEmitter.Update(InDeltaTime);

			break;
		}
		case gmk::bin::SalvageLocatorType_TreasureBox:
		{
			if (not GameObjHandle and DepopTreasureWaitElapsed <= 0.0f)
			{
				CreateTreasureGameObj();
			}
			else if (GameObjHandle and DepopTreasureWaitElapsed > 0.0f)
			{
				DepopTreasureWaitElapsed += InDeltaTime;

				if (DepopTreasureWaitElapsed >= DepopTreasureWaitDuration)
				{
					DisposeTreasureGameObj(true);
				}
			}

			break;
		}
		case gmk::bin::SalvageLocatorType_Enemy:
		{
			if (not GameObjHandle)
			{
				CreateEnemyGameObj();
			}

			break;
		}
	}

	UpdateFunc = nullptr;
}

gmk::bin::SalvageLocatorType gmk::ObjSalvageLocator::GetLocatorType() const
{
	return GetBinData().Type;
}

uint32 gmk::ObjSalvageLocator::GetItemSetId() const
{
	return PopSetId;
}

bool gmk::ObjSalvageLocator::IsTreasure() const
{
	return GetLocatorType() == gmk::bin::SalvageLocatorType_TreasureBox;
}

bool gmk::ObjSalvageLocator::IsTreasureExist() const
{
	return IsTreasure() and GameObjHandle and not bTreasureOpened;
}

bool gmk::ObjSalvageLocator::IsEnemyDead() const
{
	return bEnemyDead;
}
