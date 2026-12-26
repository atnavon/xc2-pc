#include "ObjWarp.h"

#include "Binary.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/ColiQuery.h"
#include "fw/EffectManager.h"

#include "gf/GfBdat_FLD_maplist.h"
#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfGameManager.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjWarp::ObjWarp()
{
}

gmk::ObjWarp::~ObjWarp()
{
	gmk::ObjWarp::Dispose();
}

void gmk::ObjWarp::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();
	uint32 MapId = GfGameManager::GetMapId();

	NameRadius = Sheet->GetUInt16Check("nameRadius", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint8 PopGimmickType = Sheet->GetUInt8Check("gimmickType", InParams.Id);
	uint16 PopGimmickId = Sheet->GetUInt16Check("gimmickID", InParams.Id);
	float PopRadius = FLD_maplist_ene_disp_r(MapId);
	float PopHeight = FLD_maplist_ene_disp_h(MapId);
	float DepopRadius = FLD_maplist_ene_release_r(MapId);
	float DepopHeight = FLD_maplist_ene_release_h(MapId);
	float EffectRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_EffectDistance);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitGimmickCond(PopGimmick, PopGimmickType, PopGimmickId);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, PopRadius + DepopRadius, PopHeight + DepopHeight);
	gmk::Util::InitDistCond(EffectDistance, EffectRadius);
}

void gmk::ObjWarp::Dispose()
{
	for (uint32 i = 0; i < 2; ++i)
	{
		DisposeEffect(i, false);
	}

	for (uint32 i = 0; i < 2; ++i)
	{
		DisposeGameObj(i, false);
	}

	gmk::Obj::Dispose();
}

void gmk::ObjWarp::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (CanPopGameObj(0) or CanPopGameObj(1))
	{
		for (uint32 i = 0; i < 2; ++i)
		{
			CreateGameObj(i);
		}
	}
	else if (CanDepopGameObj(0) and CanDepopGameObj(1))
	{
		for (uint32 i = 0; i < 2; ++i)
		{
			DisposeGameObj(i, true);
		}
	}

	if (not bDisableEffect)
	{
		if (gmk::Util::CheckDistCond(EffectDistance, GetPos(0)) or gmk::Util::CheckDistCond(EffectDistance, GetPos(1)))
		{
			for (uint32 i = 0; i < 2; ++i)
			{
				if (not EffectHandles[i])
				{
					CreateEffect(i);
				}
			}
		}
		else
		{
			for (uint32 i = 0; i < 2; ++i)
			{
				if (EffectHandles[i])
				{
					DisposeEffect(i, true);
				}
			}
		}
	}
}

void gmk::ObjWarp::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		for (uint32 i = 0; i < 2; ++i)
		{
			if (GameObjHandles[i] == InGameObjHandle)
			{
				GameObjHandles[i] = GfObjHandle();
			}
		}
	}
}

void gmk::ObjWarp::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjWarp::ApplyDisp()
{
	for (uint32 i = 0; i < 2; ++i)
	{
		if (GameObjHandles[i])
		{
			gmk::Util::SetGameObjDisp(GameObjHandles[i], bDisp);
		}
	}

	for (uint32 i = 0; i < 2; ++i)
	{
		if (EffectHandles[i])
		{
			fw::EffectManager::Get().SetDisp(EffectHandles[i], bDisp);
		}
	}
}

uint32 gmk::ObjWarp::GetGameObjCount() const
{
	return mm::CountOf(GameObjHandles);
}

GfObjHandle gmk::ObjWarp::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandles[InIndex];
}

void gmk::ObjWarp::CreateGameObj(uint32 InIndex)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(InIndex, false);

	GameObjHandles[InIndex] = GfObjFactory::CreateGmkCollection(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandles[InIndex], this);
	gmk::Util::SetGameObjAccess(GameObjHandles[InIndex], true);
	gmk::Util::SetGameObjDisp(GameObjHandles[InIndex], bDisp);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandles[InIndex]);

	if (InIndex == 0)
	{
		GameObjSetup->Position = GetPos(0);
		GameObjSetup->Rotation = mm::Vec3(0.0f, GetRot(0), 0.0f);
	}
	else
	{
		GameObjSetup->Position = GetPos(1);
		GameObjSetup->Rotation = mm::Vec3(0.0f, GetRot(1), 0.0f);
	}
}

void gmk::ObjWarp::DisposeGameObj(uint32 InIndex, bool bInFadeOut)
{
	if (not GameObjHandles[InIndex])
	{
		return;
	}

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandles[InIndex], 1.0f);
	}
	else
	{
		gmk::Util::DestroyGameObj(GameObjHandles[InIndex]);

		GameObjHandles[InIndex] = GfObjHandle();
	}
}

bool gmk::ObjWarp::CanPopGameObj(uint32 InIndex) const
{
	if (GameObjHandles[InIndex])
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPos(InIndex)))
	{
		return false;
	}

	return true;
}

bool gmk::ObjWarp::CanDepopGameObj(uint32 InIndex) const
{
	if (not GameObjHandles[InIndex])
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return true;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, GetPos(InIndex)))
	{
		return true;
	}

	return false;
}

bool gmk::ObjWarp::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(PopGimmick) and not gmk::Util::CheckGimmickCond(PopGimmick))
	{
		return false;
	}

	return true;
}

void gmk::ObjWarp::CreateEffect(uint32 InIndex)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect(InIndex, false);

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (void* BinEffectData = EffectManager.SearchBinData("cmn_100_100", nullptr))
	{
		fw::ColiQueryParams QueryParams;

		QueryParams.Type = fw::ColiQueryType_ResultOne;
		QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
		QueryParams.MaterialFlags = fw::ColiMaterialFlag_Slide | fw::ColiMaterialFlag_Solid | fw::ColiMaterialFlag_Water;

		fw::EffectParams EffectParams;
		mm::Vec3 Pos = GetPos(InIndex);
		float Rot = GetRot(InIndex);

		gmk::Util::GetPositionYSnap(Pos, Pos + mm::Vec3(0.0f, 3.0f, 0.0f), 6.0f, QueryParams);

		EffectParams.Matrix = mm::Mat44::YawPitchRollTranslation(mm::Vec3(0.0f, Rot, 0.0f), Pos);
		EffectParams.bDisp = bDisp;
		EffectParams.Category = fw::EffectCategory_Field;

		EffectHandles[InIndex] = EffectManager.CreateEfb(BinEffectData, EffectParams);
	}
}

void gmk::ObjWarp::DisposeEffect(uint32 InIndex, bool bInFadeOut)
{
	if (EffectHandles[InIndex])
	{
		if (bInFadeOut)
		{
			fw::EffectManager::Get().FadeOut(EffectHandles[InIndex], 5);
		}
		else
		{
			fw::EffectManager::Get().Remove(EffectHandles[InIndex]);
		}

		EffectHandles[InIndex] = fw::EffectHandle();
	}
}

void gmk::ObjWarp::EnableEffect()
{
	if (bDisableEffect)
	{
		bDisableEffect = false;

		for (uint32 i = 0; i < 2; ++i)
		{
			if (not EffectHandles[i])
			{
				CreateEffect(i);
			}
		}
	}
}

void gmk::ObjWarp::DisableEffect()
{
	if (not bDisableEffect)
	{
		bDisableEffect = true;

		for (uint32 i = 0; i < 2; ++i)
		{
			if (EffectHandles[i])
			{
				fw::EffectManager::Get().Dead(EffectHandles[i]);

				EffectHandles[i] = fw::EffectHandle();
			}
		}
	}
}

mm::Vec3 gmk::ObjWarp::GetPos(uint32 InIndex) const
{
	return InIndex ? GetBinData().Position1 : GetBinData().Position0;
}

float gmk::ObjWarp::GetRot(uint32 InIndex) const
{
	return InIndex ? GetBinData().Rotation1 : GetBinData().Rotation0;
}

float gmk::ObjWarp::GetNameRadius() const
{
	return NameRadius;
}
