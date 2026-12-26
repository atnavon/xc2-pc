#include "GfFieldObjManager.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_RSC_dropitemParam.h"
#include "GfDataDriver.h"
#include "GfDataEvent.h"
#include "GfFieldObjDropItem.h"
#include "GfGameManager.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjManager.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

void GfFieldObjManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateParams();
	This->UpdateEnhanceEffect();

	if (This->bUpdate)
	{
		for (GfFieldObjDropItem* DropItem : This->DropItems)
		{
			DropItem->Update(InUpdateInfo);
		}
	}

	This->CollectEffect.Update(InUpdateInfo.ElapsedGameTime);
	This->Se.Update(InUpdateInfo.ElapsedGameTime);
}

void GfFieldObjManager::RegisterDropItem(GfFieldObjDropItem* InDropItem)
{
	if (This->PendingAddDropItems.IsFull())
	{
		GfObjHandle RemoveObjHandle = This->PendingAddDropItems.GetHead()->GetObjHandle();

		GfObjUtil::Destroy(RemoveObjHandle);

		LeaveGameField(RemoveObjHandle);
	}

	This->PendingAddDropItems.Add(InDropItem);
}

void GfFieldObjManager::LeaveGameField(GfObjHandle InObjHandle)
{
	for (auto Iter = This->PendingAddDropItems.Iter(); Iter; ++Iter)
	{
		GfFieldObjDropItem* DropItem = *Iter;

		if (DropItem->GetObjHandle() == InObjHandle)
		{
			DropItem->Finalize();

			mm::SafeDelete(GfMem_Program, DropItem);

			Iter.RemoveCurrent();

			return;
		}
	}

	for (auto Iter = This->DropItems.Iter(); Iter; ++Iter)
	{
		GfFieldObjDropItem* DropItem = *Iter;

		if (DropItem->GetObjHandle() == InObjHandle)
		{
			DropItem->Finalize();

			mm::SafeDelete(GfMem_Program, DropItem);

			Iter.RemoveCurrent();

			return;
		}
	}
}

void GfFieldObjManager::DestroyObj()
{
	for (GfFieldObjDropItem* DropItem : This->PendingAddDropItems)
	{
		GfObjUtil::Destroy(DropItem->GetObjHandle());
	}

	for (GfFieldObjDropItem* DropItem : This->DropItems)
	{
		GfObjUtil::Destroy(DropItem->GetObjHandle());
	}
}

void GfFieldObjManager::SetDropItemForceCollect(float InRadius, bool bInHealPotion)
{
	This->DropItemForceCollectRadius = InRadius;
	This->bDropItemForceCollectHealPotion = bInHealPotion;
}

const GfDropItemParam* GfFieldObjManager::GetDropItemParam(uint32 InParamId)
{
	return &This->DropItemParams[InParamId - RSC_dropitemParam->GetFirstRowId()];
}

float GfFieldObjManager::GetDropItemExtraCollectDistance()
{
	return This->DropItemExtraCollectDistance;
}

float GfFieldObjManager::GetDropItemForceCollectRadius(bool bInHealPotion)
{
	if (bInHealPotion and not This->bDropItemForceCollectHealPotion)
	{
		return 0.0f;
	}

	return This->DropItemForceCollectRadius;
}

bool GfFieldObjManager::IsExistObj()
{
	return not This->PendingAddDropItems.IsEmpty() or not This->DropItems.IsEmpty();
}

GfFieldObjCollectEffect& GfFieldObjManager::GetCollectEffect()
{
	return This->CollectEffect;
}

GfFieldObjSe& GfFieldObjManager::GetSe()
{
	return This->Se;
}

GfFieldObjManager::GfFieldObjManager()
{
	GfObjManager::AddListener(this, GfObjEventType_All);

	GfFieldObjCollectEffectParams CollectEffectParams;

	CollectEffectParams.EffectMax = 32;

	CollectEffect.Create(CollectEffectParams);

	GfFieldObjSeParams SeParams;

	SeParams.SoundMax = 8;

	Se.Create(SeParams);
}

GfFieldObjManager::~GfFieldObjManager()
{
	Se.Dispose();
	CollectEffect.Dispose();

	DestroyObj();

	while (not PendingAddDropItems.IsEmpty() or not DropItems.IsEmpty())
	{
		GfSleepTicks();
	}

	DropItemParams.Finalize();

	GfObjManager::RemoveListener(this);
}

void GfFieldObjManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (InObjType != GfObjType_FieldObj)
	{
		return;
	}

	if (InType == GfObjEventType_DestroyBegin)
	{
		LeaveGameField(InObjHandle);
	}
	else if (InType == GfObjEventType_CreateEnd)
	{
		auto Iter = This->PendingAddDropItems.FindWhere([InObjHandle](const GfFieldObjDropItem* IterDropItem)
		{
			return IterDropItem->GetObjHandle() == InObjHandle;
		});

		if (Iter)
		{
			GfFieldObjDropItem* DropItem = *Iter;

			if (This->DropItems.IsFull())
			{
				GfObjHandle RemoveObjHandle = This->DropItems.GetHead()->GetObjHandle();

				GfObjUtil::Destroy(RemoveObjHandle);

				LeaveGameField(RemoveObjHandle);
			}

			This->DropItems.Add(DropItem);
			This->PendingAddDropItems.Remove(Iter);

			DropItem->Initialize();
		}
	}
}

void GfFieldObjManager::IGfEvent_GameObjLeave(GfObjHandle InObjHandle)
{
	LeaveGameField(InObjHandle);
}

void GfFieldObjManager::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (GfDataEvent::GetEventType(InEventId) == GfDataEventType_Talk)
	{
		if (mm::Math::IsWithin(InEventId, 21363, 21364))
		{
			This->bUpdate = true;

			for (GfFieldObjDropItem* DropItem : This->PendingAddDropItems)
			{
				DropItem->SetEventDisp(This->bUpdate);
			}

			for (GfFieldObjDropItem* DropItem : This->DropItems)
			{
				DropItem->SetEventDisp(This->bUpdate);
			}
		}
	}
	else
	{
		if (InType == GfEventType_EventPlayEnd)
		{
			This->bUpdate = true;
		}
		else if (InType == GfEventType_EventPlayStart)
		{
			This->bUpdate = false;
		}

		for (GfFieldObjDropItem* DropItem : This->PendingAddDropItems)
		{
			DropItem->SetEventDisp(This->bUpdate);
		}

		for (GfFieldObjDropItem* DropItem : This->DropItems)
		{
			DropItem->SetEventDisp(This->bUpdate);
		}
	}
}

void GfFieldObjManager::UpdateParams()
{
	if (not DropItemParams.IsEmpty())
	{
		return;
	}

	if (not RSC_dropitemParam)
	{
		return;
	}

	DropItemParams.Initialize(GfMem_Program, RSC_dropitemParam->GetRowCount());

	for (uint32 IterParamId : RSC_dropitemParam)
	{
		GfDropItemParam& Param = DropItemParams.Add();

		Param.Height = RSC_dropitemParam_height(IterParamId);
		Param.HeightRand = RSC_dropitemParam_heightRand(IterParamId);
		Param.Distance = RSC_dropitemParam_distance(IterParamId);
		Param.DistanceRand = RSC_dropitemParam_distanceRand(IterParamId);
		Param.Time = RSC_dropitemParam_time(IterParamId);
		Param.SpeedAtten = RSC_dropitemParam_speedAtte(IterParamId);
		Param.YawRand = mm::Math::DegToRad(RSC_dropitemParam_rotYRand(IterParamId));
		Param.LifeTime = RSC_dropitemParam_lifeTime(IterParamId);
		Param.FlashTime = RSC_dropitemParam_flashTime(IterParamId);
		Param.FlashInterval1 = RSC_dropitemParam_flashInterval1(IterParamId);
		Param.FlashInterval2 = RSC_dropitemParam_flashInterval2(IterParamId);
		Param.VanishTime1 = RSC_dropitemParam_vanishTime1(IterParamId);
		Param.VanishTime2 = RSC_dropitemParam_vanishTime2(IterParamId);
		Param.Radius = RSC_dropitemParam_radius(IterParamId);
		Param.InitHeight = RSC_dropitemParam_initHeight(IterParamId);
		Param.StartScale = RSC_dropitemParam_startScale(IterParamId);
		Param.EndScale = RSC_dropitemParam_endScale(IterParamId);
		Param.ScaleTime = RSC_dropitemParam_scaleTime(IterParamId);
		Param.bSpin = RSC_dropitemParam_isSpin(IterParamId) != 0;
		Param.SpinSpeed = mm::Math::DegToRad(RSC_dropitemParam_spinSpeed(IterParamId));
		Param.SpinBounceStart = RSC_dropitemParam_startSpinBound(IterParamId);
		Param.SpinStartTime = RSC_dropitemParam_startSpinTime(IterParamId);
		Param.BounceMax = RSC_dropitemParam_boundNum(IterParamId);
	}
}

void GfFieldObjManager::UpdateEnhanceEffect()
{
	This->DropItemExtraCollectDistance = 0.0f;

	GfObjAcc DriverObjAcc(GfGameManager::GetPartyLeader());
	uint32 DriverId = DriverObjAcc.GetId();

	if (not DriverId)
	{
		return;
	}

	if (DriverId == GfDriverId_Shin_Challenge)
	{
		This->DropItemExtraCollectDistance = FLD_wildcardData_valueF4(GfFieldWildcardId_ShinChallengeDropItemCollectDistance);
	}
	else
	{
		mm::InlineVector<uint16, 64> EnhanceIds;

		if (GfDataDriver::GetAccessoryEnhance(EnhanceIds, DriverId))
		{
			for (uint16 EnhanceId : EnhanceIds)
			{
				if (BTL_Enhance_EnhanceEffect(EnhanceId) == GfEnhanceEffectId_ItemCollectRangeUp)
				{
					This->DropItemExtraCollectDistance += BTL_Enhance_Param1(EnhanceId);
				}
			}
		}

		This->DropItemExtraCollectDistance /= 100.0f;
	}
}
