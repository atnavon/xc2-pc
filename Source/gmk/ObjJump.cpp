#include "ObjJump.h"

#include "Binary.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/EffectManager.h"

#include "gf/GfBdat_FLD_maplist.h"
#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfGameManager.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjJump::ObjJump()
{
}

gmk::ObjJump::~ObjJump()
{
	gmk::ObjJump::Dispose();
}

void gmk::ObjJump::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();
	uint32 MapId = GfGameManager::GetMapId();

	JumpType = (gmk::JumpType)Sheet->GetUInt8Check("jumpType", InParams.Id);
	NameRadius = Sheet->GetUInt16Check("nameRadius", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	float PopRadius = FLD_maplist_ene_disp_r(MapId);
	float PopHeight = FLD_maplist_ene_disp_h(MapId);
	float DepopRadius = FLD_maplist_ene_release_r(MapId);
	float DepopHeight = FLD_maplist_ene_release_h(MapId);
	float EffectRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_EffectDistance);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, PopRadius + DepopRadius, PopHeight + DepopHeight);
	gmk::Util::InitDistCond(EffectDistance, EffectRadius);
}

void gmk::ObjJump::Dispose()
{
	DisposeEffect(false);
	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjJump::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bPopCond = IsPopCondMatchedExceptDist();

	if (CanPopGameObj())
	{
		CreateGameObj();
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObj(true);
	}

	if (not bDisableEffect)
	{
		if (gmk::Util::CheckDistCond(EffectDistance, GetStartPos()))
		{
			if (not EffectHandle)
			{
				CreateEffect();
			}
		}
		else
		{
			if (EffectHandle)
			{
				DisposeEffect(true);
			}
		}
	}
}

void gmk::ObjJump::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);
	}
}

void gmk::ObjJump::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjJump::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, bDisp);
	}
}

uint32 gmk::ObjJump::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjJump::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjJump::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkCollection(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjAccess(GameObjHandle, true);
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetStartPos();
}

void gmk::ObjJump::DisposeGameObj(bool bInFadeOut)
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

bool gmk::ObjJump::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not bPopCond)
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetStartPos()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjJump::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not bPopCond)
	{
		return true;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, GetStartPos()))
	{
		return true;
	}

	return false;
}

bool gmk::ObjJump::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

void gmk::ObjJump::CreateEffect()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect(false);

	const char* EffectName;

	if (JumpType == 1)
	{
		EffectName = "cmn_100_106";
	}
	else
	{
		EffectName = "cmn_100_103";
	}

	fw::EffectManager& EffectManager = fw::EffectManager::Get();

	if (void* BinEffectData = EffectManager.SearchBinData(EffectName, nullptr))
	{
		fw::EffectParams EffectParams;
		mm::Vec3 Pos;
		float Rot;

		if (JumpType == 1)
		{
			Pos = GetStartPos();
			Rot = 0.0f;

			gmk::Util::GetPositionYSnap(Pos, Pos + mm::Vec3(0.0f, 3.0f, 0.0f), 6.0f);
		}
		else
		{
			Pos = GetStartPos();
			Rot = GetStartRot();

			Pos.Y += FLD_wildcardData_valueF4(GfFieldWildcardId_JumpWallOffsetId);
		}

		EffectParams.Matrix = mm::Mat44::YawPitchRollTranslation(mm::Vec3(0.0f, Rot, 0.0f), Pos);
		EffectParams.bDisp = bDisp;
		EffectParams.Category = fw::EffectCategory_Field;

		EffectHandle = EffectManager.CreateEfb(BinEffectData, EffectParams);
	}
}

void gmk::ObjJump::DisposeEffect(bool bInFadeOut)
{
	if (EffectHandle)
	{
		if (bInFadeOut)
		{
			fw::EffectManager::Get().FadeOut(EffectHandle, 5);
		}
		else
		{
			fw::EffectManager::Get().Remove(EffectHandle);
		}

		EffectHandle = fw::EffectHandle();
	}
}

void gmk::ObjJump::EnableEffect()
{
	if (bDisableEffect)
	{
		bDisableEffect = false;

		if (not EffectHandle)
		{
			CreateEffect();
		}
	}
}

void gmk::ObjJump::DisableEffect()
{
	if (not bDisableEffect)
	{
		bDisableEffect = true;

		if (EffectHandle)
		{
			fw::EffectManager::Get().Dead(EffectHandle);

			EffectHandle = fw::EffectHandle();
		}
	}
}

gmk::JumpType gmk::ObjJump::GetJumpType() const
{
	return JumpType;
}

mm::Vec3 gmk::ObjJump::GetStartPos() const
{
	return GetBinData().StartPosition;
}

mm::Vec3 gmk::ObjJump::GetEndPos() const
{
	return GetBinData().EndPosition;
}

float gmk::ObjJump::GetStartRot() const
{
	return GetBinData().StartRotation;
}

float gmk::ObjJump::GetEndRot() const
{
	return GetBinData().EndRotation;
}

float gmk::ObjJump::GetHeight() const
{
	return GetBinData().Height;
}

float gmk::ObjJump::GetDuration() const
{
	return GetBinData().Duration;
}

float gmk::ObjJump::GetNameRadius() const
{
	return NameRadius;
}
