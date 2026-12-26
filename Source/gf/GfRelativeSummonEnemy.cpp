#include "GfRelativeSummonEnemy.h"

#include "GfBdat_BTL_Summon.h"
#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_CHR_EnParam.h"
#include "GfBdat_RSC_En.h"
#include "GfComBehaviorEnemy.h"
#include "GfDataObjAcc.h"
#include "GfGameObjManager.h"
#include "GfGameUtil.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjFactory.h"
#include "GfObjManager.h"
#include "GfObjSetupEnemy.h"
#include "GfObjUtil.h"
#include "GfSmallComDestroyGameObj.h"

#include "fw/ColiQuery.h"
#include "fw/Transform.h"

#include "gmk/ObjEnemy.h"
#include "gmk/ObjRoutedEnemy.h"
#include "gmk/Util.h"

#include "mm/InlineVector.h"
#include "mm/Rand.h"

GfRelativeSummonEnemy::GfRelativeSummonEnemy(const GfRelativeSummonEnemyParams& InParams)
{
	GfObjManager::AddListener(this, GfObjEventType_All);

	Create(InParams);
}

GfRelativeSummonEnemy::~GfRelativeSummonEnemy()
{
	Dispose();

	GfObjManager::RemoveListener(this);
}

void GfRelativeSummonEnemy::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (InType == GfObjEventType_DestroyBegin)
	{
		RemoveEnemy(InObjHandle);

		if (IsValid())
		{
			for (const GfRelativeSummonEnemyPopInfo& PopInfo : PopInfos)
			{
				if (not PopInfo.bRequested)
				{
					return;
				}
			}

			if (WaitEnemies.IsEmpty() and ObjHandles.IsEmpty())
			{
				Dispose();
			}
		}
	}
}

void GfRelativeSummonEnemy::Create(const GfRelativeSummonEnemyParams& InParams)
{
	Dispose();

	Params = InParams;

	mm::InlineVector<uint8, 3> EnemyIndices;

	for (uint32 i = 0; i < 3; ++i)
	{
		if (BTL_Summon_EnemyID(Params.SummonId, i))
		{
			EnemyIndices.Add(i);
		}
	}

	if (EnemyIndices.IsEmpty())
	{
		Dispose();

		return;
	}

	GfObjAcc OwnerObjAcc(Params.OwnerObjHandle);
	GfDataObjAcc OwnerDataAcc(Params.OwnerObjHandle);
	float OwnerScale = OwnerObjAcc.GetModelScale();

	Radius = RSC_En_EnRadius(OwnerDataAcc.GetEnemyResourceId()) * OwnerScale;
	LimitRadius = mm::Math::Max(BTL_Summon_LimitRad(Params.SummonId) * OwnerScale, Radius);

	DepopCond.RadiusSqr = mm::Math::Sqr(120.0f);
	DepopCond.HeightSqr = mm::Math::Sqr(140.0f);

	if (gmk::Obj* OwnerGmkObj = gmk::Util::GetBoundGameObj(Params.OwnerObjHandle))
	{
		switch (OwnerGmkObj->GetType())
		{
			case gmk::Type_Enemy:
			{
				DepopCond = OwnerGmkObj->As<gmk::ObjEnemy>()->GetDepopDistance();

				break;
			}
			case gmk::Type_RoutedEnemy:
			{
				DepopCond = OwnerGmkObj->As<gmk::ObjRoutedEnemy>()->GetDepopDistance();

				break;
			}
			default:
			{
				Dispose();

				return;
			}
		}
	}

	uint32 SummonType = BTL_Summon_SummonType(Params.SummonId);
	uint32 Count = BTL_Summon_Num(Params.SummonId);

	PopInfos.Initialize(GfMem_Program, Count);
	WaitEnemies.Initialize(GfMem_Program, Count);
	ObjHandles.Initialize(GfMem_Program, Count);

	if (SummonType == 1)
	{
		Count = mm::Math::Min(Count, 3);
	}

	uint32 Rate = BTL_Summon_Rate(Params.SummonId);

	for (uint32 i = 0; i < Count; ++i)
	{
		if (Rate <= mm::ThreadRand::Float(100.0f))
		{
			continue;
		}

		if (SummonType == 1 and i >= EnemyIndices.GetSize())
		{
			continue;
		}

		uint32 EnemyIndex;

		if (SummonType == 1)
		{
			EnemyIndex = EnemyIndices[i];
		}
		else
		{
			EnemyIndex = EnemyIndices[mm::ThreadRand::IntExc(EnemyIndices.GetSize())];
		}

		uint32 ArrangeId = BTL_Summon_EnemyID(Params.SummonId, EnemyIndex);
		uint32 ParamId = CHR_EnArrange_ParamID(ArrangeId);
		uint32 ResourceId = CHR_EnParam_ResourceID(ParamId);

		GfRelativeSummonEnemyPopInfo& PopInfo = PopInfos.Add();

		PopInfo.Index = EnemyIndex;
		PopInfo.ArrangeId = ArrangeId;
		PopInfo.ActType = (GfEnemyActType)RSC_En_ActType(ResourceId);
		PopInfo.ChestHeight = RSC_En_ChestHeight(ResourceId) / 100.0f;

		if (SummonType == 1)
		{
			switch (EnemyIndex)
			{
				case 0:
				{
					PopInfo.Position = mm::Vec3(BTL_Summon_PosA(Params.SummonId, 0), BTL_Summon_PosA(Params.SummonId, 1), BTL_Summon_PosA(Params.SummonId, 2)) / 100.0f;

					break;
				}
				case 1:
				{
					PopInfo.Position = mm::Vec3(BTL_Summon_PosB(Params.SummonId, 0), BTL_Summon_PosB(Params.SummonId, 1), BTL_Summon_PosB(Params.SummonId, 2)) / 100.0f;

					break;
				}
				case 2:
				{
					PopInfo.Position = mm::Vec3(BTL_Summon_PosC(Params.SummonId, 0), BTL_Summon_PosC(Params.SummonId, 1), BTL_Summon_PosC(Params.SummonId, 2)) / 100.0f;

					break;
				}
			}
		}
	}
}

void GfRelativeSummonEnemy::Dispose()
{
	DisposeEnemies(false);

	PopInfos.Finalize();
	Params = GfRelativeSummonEnemyParams();
}

void GfRelativeSummonEnemy::DisposeEnemies(bool bInFadeOut)
{
	DisposeWaitEnemies();

	for (GfObjHandle ObjHandle : ObjHandles)
	{
		if (ObjHandle)
		{
			if (bInFadeOut)
			{
				GfSmallComDestroyGameObj::Create(ObjHandle, GfAttribute_None, 0.5f);
			}
			else
			{
				GfObjUtil::Destroy(ObjHandle);
			}
		}
	}

	ObjHandles.Clear();
}

void GfRelativeSummonEnemy::DisposeWaitEnemies()
{
	for (const GfRelativeSummonEnemyWaitInfo& WaitInfo : WaitEnemies)
	{
		if (WaitInfo.ObjHandle)
		{
			GfObjUtil::Destroy(WaitInfo.ObjHandle);
		}
	}

	WaitEnemies.Clear();
}

void GfRelativeSummonEnemy::Update()
{
	if (IsValid())
	{
		if (IsOwnerValid())
		{
			UpdatePopEnemy();
			UpdateDepopEnemy();
			UpdatePopPosition();
		}
		else
		{
			DisposeWaitEnemies();
		}
	}
}

bool GfRelativeSummonEnemy::IsOwnerValid() const
{
	GfObjAcc OwnerObjAcc(Params.OwnerObjHandle);

	if (OwnerObjAcc.IsDestroy() or OwnerObjAcc.TestFlag(GfObjFlag_Out))
	{
		return false;
	}

	return OwnerObjAcc.GetObj() != nullptr;
}

void GfRelativeSummonEnemy::UpdatePopEnemy()
{
	GfObjAcc OwnerObjAcc(Params.OwnerObjHandle);

	for (GfRelativeSummonEnemyPopInfo& PopInfo : PopInfos)
	{
		mm::Vec3 Position;

		if (PopInfo.bRequested or not GetPopPosition(Position, PopInfo))
		{
			continue;
		}

		mm::Vec3 Rotation = mm::Quat::ToYawPitchRoll(OwnerObjAcc.GetWorldTransform().Rotation);
		GfEnemyPopAction PopAction = (GfEnemyPopAction)BTL_Summon_Unique(Params.SummonId, PopInfo.Index);
		GfObjHandle ObjHandle = GfObjFactory::CreateSummonEnemy(PopInfo.ArrangeId, Position, Rotation, PopAction == GfEnemyPopAction_Default);

		if (ObjHandle)
		{
			GfGameUtil::SetGameObjWait(ObjHandle, true);
			GfObjUtil::GetSetupEnemy(ObjHandle)->SetPopAction(PopAction);

			GfRelativeSummonEnemyWaitInfo& WaitInfo = WaitEnemies.Add();

			WaitInfo.PopInfo = &PopInfo;
			WaitInfo.ObjHandle = ObjHandle;
			PopInfo.bRequested = true;

			return;
		}
	}
}

void GfRelativeSummonEnemy::UpdateDepopEnemy()
{
	for (uint32 i = 0; i < ObjHandles.GetSize(); ++i)
	{
		GfObjHandle ObjHandle = ObjHandles[i];
		GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(ObjHandle);

		if (gmk::Util::IsValidDistCond(DepopCond) and not gmk::Util::CheckDistCond(DepopCond, ObjSetup->Position))
		{
			ObjHandles.RemoveAt(i);

			if (i < ObjHandles.GetSize())
			{
				ObjHandle = ObjHandles[i];
			}

			GfSmallComDestroyGameObj::Create(ObjHandle, GfAttribute_None, 0.5f);

			break;
		}
	}
}

void GfRelativeSummonEnemy::UpdatePopPosition()
{
	for (GfObjHandle ObjHandle : ObjHandles)
	{
		if (not GfGameObjManager::IsValidGameObj(ObjHandle, true) or GfGameUtil::IsGameObjWait(ObjHandle))
		{
			return;
		}
	}

	if (WaitEnemies.IsEmpty())
	{
		return;
	}

	uint32 Index = mm::ThreadRand::IntExc(WaitEnemies.GetSize());
	GfRelativeSummonEnemyWaitInfo& WaitInfo = WaitEnemies[Index];
	GfObj* Obj = GfObjUtil::GetObj(WaitInfo.ObjHandle);

	if (not Obj)
	{
		return;
	}

	GfComBehaviorEnemy* BehaviorComponent = Obj->GetBehaviorEnemyComponent();

	if (not BehaviorComponent)
	{
		return;
	}

	GfObjSetupEnemy* ObjSetup = GfObjUtil::GetSetupEnemy(WaitInfo.ObjHandle);
	bool bCheckCollision = mm::Vec3::IsNearlyZero(WaitInfo.PopInfo->Position);

	if (BehaviorComponent->UpdatePopPosRot(ObjSetup->Position, ObjSetup->Rotation, false, bCheckCollision))
	{
		GfObjHandle ObjHandle = WaitInfo.ObjHandle;

		WaitEnemies.RemoveAt(Index);
		ObjHandles.Add(ObjHandle);

		BehaviorComponent->OnPopped();

		GfGameUtil::SetGameObjWait(ObjHandle, false);
	}
	else
	{
		mm::Vec3 Position;

		if (GetPopPosition(Position, *WaitInfo.PopInfo))
		{
			ObjSetup->Position = Position;
		}
	}
}

bool GfRelativeSummonEnemy::GetPopPosition(mm::Vec3& OutPosition, const GfRelativeSummonEnemyPopInfo& InPopInfo) const
{
	mm::Vec3 Offset = InPopInfo.Position;

	if (mm::Vec3::IsNearlyZero(Offset))
	{
		float Angle = mm::ThreadRand::Float(-MM_PI, MM_PI);
		float Distance = mm::ThreadRand::Float(Radius, LimitRadius);

		Offset = mm::Quat::Rotate(mm::Quat::Yaw(Angle), mm::Vec3::UnitZ * Distance);
	}

	fw::Transform OwnerTransform;

	if (Params.bAbsolute)
	{
		OwnerTransform.Position = Params.Position;
	}
	else
	{
		GfObjAcc OwnerObjAcc(Params.OwnerObjHandle);

		if (not OwnerObjAcc.IsValidTransform())
		{
			return false;
		}

		OwnerTransform = OwnerObjAcc.GetWorldTransform();
	}

	mm::Vec3 Position = fw::Transform::TransformPos(OwnerTransform, Offset);

	Position += mm::Vec3(0.0f, 0.5f, 0.0f);

	if (not gmk::Util::CheckPopPositionSafe(OutPosition, InPopInfo.ActType, Position, InPopInfo.ChestHeight))
	{
		return false;
	}

	mm::Vec3 ChestOffset(0.0f, InPopInfo.ChestHeight, 0.0f);
	fw::ColiQueryResult QueryResult;
	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Move | fw::ColiMaterialFlag_Solid;

	return not fw::ColiQuery::TestLineChar(QueryResult, OwnerTransform.Position + ChestOffset, OutPosition + ChestOffset, QueryParams);
}

void GfRelativeSummonEnemy::RemoveEnemy(GfObjHandle InObjHandle)
{
	for (uint32 i = 0; i < WaitEnemies.GetSize(); ++i)
	{
		if (WaitEnemies[i].ObjHandle == InObjHandle)
		{
			WaitEnemies.RemoveAt(i);

			return;
		}
	}

	ObjHandles.Remove(InObjHandle);
}

uint32 GfRelativeSummonEnemy::GetEnemyCount() const
{
	if (not IsValid())
	{
		return 0;
	}

	return ObjHandles.GetSize();
}

GfObjHandle GfRelativeSummonEnemy::GetEnemy(uint32 InIndex) const
{
	if (not IsValid())
	{
		return GfObjHandle();
	}

	return ObjHandles[InIndex];
}

bool GfRelativeSummonEnemy::IsValid() const
{
	return Params.OwnerObjHandle and Params.SummonId != 0;
}
