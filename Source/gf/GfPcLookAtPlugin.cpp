#include "GfPcLookAtPlugin.h"

#include "GfComBehavior.h"
#include "GfComIk.h"
#include "GfComPropertyPc.h"
#include "GfComTransform.h"
#include "GfGameLookAt.h"
#include "GfGameVisible.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"

#include "fw/LookIkSolver.h"
#include "fw/ParamList.h"

GfPcLookAtPlugin::GfPcLookAtPlugin()
{
	TargetMap.Initialize(GfMem_Program);
}

GfPcLookAtPlugin::~GfPcLookAtPlugin()
{
}

void GfPcLookAtPlugin::OnActivate()
{
	LookTargetInfo = nullptr;
	TargetMap.Clear();

	for (uint32 i = 0; i < GF_LOOK_CHARA_TYPE_COUNT; ++i)
	{
		IntervalRemaining[i] = 0.0f;
	}

	LookRemaining = 0.0f;
	LookSide = 0;
}

void GfPcLookAtPlugin::OnDeactivate()
{
	if (LookTargetInfo)
	{
		LookIkSolver->FadeOut(Params->FadeOutTime);
	}
}

bool GfPcLookAtPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	LookIkSolver = InBehaviorComponent->GetObj()->GetIkComponent()->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look);

	if (not LookIkSolver)
	{
		return false;
	}

	Params = GfManager::GetParamList(GfParamList_Access)->GetParam<GfPcLookParams>(GfParamAccess_Look);

	GfGameObjSearchParams ObjSearchParams;

	mm::Bit::Set(ObjSearchParams.ObjTypeBitmap, GfObjType_Driver);
	mm::Bit::Set(ObjSearchParams.ObjTypeBitmap, GfObjType_Blade);
	mm::Bit::Set(ObjSearchParams.ObjTypeBitmap, GfObjType_Enemy);
	mm::Bit::Set(ObjSearchParams.ObjTypeBitmap, GfObjType_Npc);
	mm::Bit::Set(ObjSearchParams.ObjTypeBitmap, GfObjType_Gimmick);

	ObjSearchParams.CondFlags.Set(GfGameObjSearchCondFlag_Radius);
	ObjSearchParams.CondFlags.Set(GfGameObjSearchCondFlag_Height);
	ObjSearchParams.CondFlags.Set(GfGameObjSearchCondFlag_Angle);
	ObjSearchParams.MaxRadius = GfGameLookAt::GetMaxRadius();
	ObjSearchParams.MaxUpper = GfGameLookAt::GetMaxUpper();
	ObjSearchParams.MaxLower = GfGameLookAt::GetMaxLower();
	ObjSearchParams.MaxAngle = Params->LookAngle;
	ObjSearchParams.ExcludeObjHandle = InBehaviorComponent->GetObjHandle();
	ObjSearchParams.Frame = InBehaviorComponent->GetObj()->GetTransformComponent()->GetFrame();

	SearchHandle = GfGameObjSearch::CreateSearch(ObjSearchParams);

	return true;
}

void GfPcLookAtPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	if (SearchHandle)
	{
		GfGameObjSearch::DestroySearch(SearchHandle);

		SearchHandle = GfObjSearchHandle();
	}

	mm::SafeRelease(LookIkSolver);
}

void GfPcLookAtPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateTargets(InBehaviorComponent);

	for (uint32 i = 0; i < GF_LOOK_CHARA_TYPE_COUNT; ++i)
	{
		if (IntervalRemaining[i] > 0.0f)
		{
			IntervalRemaining[i] -= InUpdateInfo.ElapsedGameTime;
		}
	}

	if (LookRemaining > 0.0f)
	{
		LookRemaining -= InUpdateInfo.ElapsedGameTime;
	}

	if (LookRemaining <= 0.0f and ChangeTarget())
	{
		LookRemaining = LookTargetInfo->LookInfo->LookDuration;
	}

	if (LookTargetInfo)
	{
		if (GfObj* TargetObj = GfObjUtil::GetObj(LookTargetInfo->ObjHandle))
		{
			GfMsgPcGetLookPoint GetLookPointMsg;

			if (TargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetLookPointMsg) and GetLookPointMsg.bValid)
			{
				LookIkSolver->SetTarget(GetLookPointMsg.Point);
			}
		}
	}
	else
	{
		LookSide = 0;
	}
}

void GfPcLookAtPlugin::UpdateTargets(GfComBehavior* InBehaviorComponent)
{
	GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InBehaviorComponent->GetObjHandle());

	for (auto& Pair : TargetMap)
	{
		Pair.Value.SearchResult = nullptr;
		Pair.Value.LookInfo = nullptr;
	}

	if (SearchHandle)
	{
		for (const GfGameObjSearchResult* SearchResult : *GfGameObjSearch::GetResults(SearchHandle))
		{
			if (GfObj* SearchObj = GfObjUtil::GetObj(SearchResult->ObjHandle))
			{
				if (SearchObj->TestAttributeFlag(GfObjAttributeFlag_LookAt) and GfGameVisible::IsVisible(SearchResult->ObjHandle))
				{
					GfMsgPcGetLookPoint GetLookPointMsg;

					if (SearchObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetLookPointMsg) and GetLookPointMsg.bValid)
					{
						if (GfObjSetup* SearchObjSetup = GfObjUtil::GetSetup(SearchResult->ObjHandle))
						{
							const GfLookAtLookInfo* LookInfo = GfGameLookAt::GetLookInfo(ObjSetup->Type, ObjSetup->Id, SearchObjSetup->Type, SearchObjSetup->Id);

							if (LookInfo->Priority != INT8_MIN
								and SearchResult->Distance <= LookInfo->Radius
								and mm::Math::IsWithin(SearchResult->Vector.Y, -LookInfo->LowerHeight, LookInfo->UpperHeight))
							{
								bool bFound;
								GfLookAtTargetInfo& TargetInfo = TargetMap.FindOrAdd(SearchResult->ObjHandle, &bFound);

								if (not bFound)
								{
									TargetInfo.ObjHandle = SearchResult->ObjHandle;
									TargetInfo.CharaType = GfGameLookAt::GetCharaInfo(SearchObjSetup->Type, SearchObjSetup->Id)->CharaType;
								}

								TargetInfo.SearchResult = SearchResult;
								TargetInfo.LookInfo = LookInfo;
							}
						}
					}
				}
			}
		}
	}

	for (auto Iter = TargetMap.Iter(); Iter; ++Iter)
	{
		if (not (*Iter).Value.SearchResult)
		{
			if (LookTargetInfo and LookTargetInfo->ObjHandle == (*Iter).Key)
			{
				LookRemaining = 0.0f;
			}

			Iter.RemoveCurrent();
		}
	}

	if (not LookTargetInfo)
	{
		return;
	}

	if (const GfLookAtTargetInfo* NewTargetInfo = TargetMap.Find(LookTargetInfo->ObjHandle))
	{
		*LookTargetInfo = *NewTargetInfo;
		LookSide = NewTargetInfo->SearchResult->Angle < 0.0f ? 2 : 1;
	}
	else
	{
		LookTargetInfo = nullptr;

		LookIkSolver->FadeOut(Params->FadeOutTime);
	}
}

bool GfPcLookAtPlugin::ChangeTarget()
{
	GfLookAtTargetInfo* BestTargetInfo = nullptr;

	for (auto& Pair : TargetMap)
	{
		GfLookAtTargetInfo* TargetInfo = &Pair.Value;

		if (not TargetInfo->bLookedAt and IntervalRemaining[TargetInfo->CharaType] <= 0.0f)
		{
			uint8 Side = TargetInfo->SearchResult->Angle < 0.0f ? 2 : 1;

			if (LookSide != Side)
			{
				if (not BestTargetInfo
					or (TargetInfo->LookInfo->Priority >= BestTargetInfo->LookInfo->Priority and TargetInfo->SearchResult->Distance < BestTargetInfo->SearchResult->Distance))
				{
					BestTargetInfo = TargetInfo;
				}
			}
		}
	}

	if (BestTargetInfo)
	{
		if (LookIkSolver->IsEnable())
		{
			LookIkSolver->StartTargetFade(Params->ChangeTargetTime);
		}

		if (not LookTargetInfo)
		{
			LookIkSolver->FadeIn(Params->FadeInTime);
		}

		BestTargetInfo->bLookedAt = true;

		IntervalRemaining[BestTargetInfo->CharaType] = BestTargetInfo->LookInfo->Interval;

		LookTargetInfo = &TargetInfoBuffer;
		*LookTargetInfo = *BestTargetInfo;

		return true;
	}
	else
	{
		if (LookTargetInfo)
		{
			LookIkSolver->FadeOut(Params->FadeOutTime);
		}

		LookTargetInfo = nullptr;

		return false;
	}
}
