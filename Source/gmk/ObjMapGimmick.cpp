#include "ObjMapGimmick.h"

#include "Manager.h"
#include "ObjMapObj.h"
#include "ObjRoutedMapObj.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfDataFlags.h"
#include "gf/GfFieldParts.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/IGfObjListener.h"

#include "ml/SceneAccSeamParts.h"

gmk::ObjMapGimmick::ObjMapGimmick()
{
}

gmk::ObjMapGimmick::~ObjMapGimmick()
{
	gmk::ObjMapGimmick::Dispose();
}

void gmk::ObjMapGimmick::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	NameRadius = Sheet->GetUInt16Check("nameRadius", InParams.Id);
	MapObjId = Sheet->GetUInt16Check("mapobjID", InParams.Id);
	bNameRaycast = Sheet->GetFlagValue("flag", InParams.Id, "MSG_ray") != 0;

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint8 PopGimmickType = Sheet->GetUInt8Check("gimmickType", InParams.Id);
	uint16 PopGimmickId = Sheet->GetUInt16Check("gimmickID", InParams.Id);
	uint32 PopTimeMask = Sheet->GetUInt32Check("popTime", InParams.Id);
	uint8 PopWeatherMask = Sheet->GetUInt8Check("popWeather", InParams.Id);
	uint16 PopRadius = Sheet->GetUInt16Check("nameRadius", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitGimmickCond(PopGimmick, PopGimmickType, PopGimmickId);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);
	gmk::Util::InitDistCond(PopDistance, PopRadius + 10.0f);

	UpdateFunc = &gmk::ObjMapGimmick::SeqInit;
}

void gmk::ObjMapGimmick::Dispose()
{
	UpdateFunc = nullptr;

	DisposeGameObj();

	gmk::Obj::Dispose();
}

void gmk::ObjMapGimmick::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjMapGimmick::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		GameObjHandle = GfObjHandle();
	}
}

uint32 gmk::ObjMapGimmick::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjMapGimmick::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjMapGimmick::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkMapGimmick(GetSheet(), Params.Id);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();

	gmk::Util::SetGameObjAccess(GameObjHandle, not bTrigger);
	gmk::Util::BindGameObj(GameObjHandle, this);

	if (bTrigger)
	{
		GfPlayFactory::CreateMapGimmick(GameObjHandle);
	}
}

void gmk::ObjMapGimmick::DisposeGameObj()
{
	if (GameObjHandle)
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjMapGimmick::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (IsFinished())
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (bTrigger and not bTriggerPopCondMatched)
	{
		return false;
	}

	if (gmk::Util::IsValidDistCond(PopDistance) and not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjMapGimmick::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (IsFinished())
	{
		return true;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return true;
	}

	if (gmk::Util::IsValidDistCond(PopDistance) and not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return true;
	}

	return false;
}

bool gmk::ObjMapGimmick::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidTimeCond(PopTime) and not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (gmk::Util::IsValidWeatherCond(PopWeather) and not gmk::Util::CheckWeatherCond(PopWeather))
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(PopGimmick) and not gmk::Util::CheckGimmickCond(PopGimmick))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

void gmk::ObjMapGimmick::SetSolved()
{
	GfDataFlags::Set(GfFlag1_MapGimmickSolved_Start, Params.Id, true);
}

void gmk::ObjMapGimmick::SetTriggerPopCondMatched(bool bInMatched)
{
	bTrigger = true;
	bTriggerPopCondMatched = bInMatched;
}

void gmk::ObjMapGimmick::ApplyFieldPartState()
{
	const bdat::Sheet* Sheet = GetSheet();

	for (uint32 i = 0; i < 5; ++i)
	{
		if (uint16 MapPartId = Sheet->GetUInt16Check(mm::Str32::Format("G%d_LODmodel", i + 1), Params.Id))
		{
			uint32 AnimType = Sheet->GetUInt8Check(mm::Str32::Format("G%d_LODanime_play", i + 1), Params.Id);

			switch (AnimType)
			{
				case gmk::MapGimmickAnimType_Disp:
				{
					GfFieldParts::SetDisp(MapPartId, not IsFinished(), true);

					break;
				}
				case gmk::MapGimmickAnimType_Anim:
				case gmk::MapGimmickAnimType_AnimReverse:
				case gmk::MapGimmickAnimType_AnimReset:
				{
					bool bReverse = not IsFinished();

					if (AnimType == gmk::MapGimmickAnimType_AnimReverse)
					{
						bReverse = not bReverse;
					}

					if (GfFieldParts::SetAnim(MapPartId, bReverse, true))
					{
						if (not IsFinished())
						{
							gmk::Util::ApplyMapPartFade(MapPartId, true);
						}
					}
					else
					{
						if (not IsFinished())
						{
							ApplyStandaloneEffect(MapPartId, true);
						}
					}

					break;
				}
				case gmk::MapGimmickAnimType_Switch1:
				case gmk::MapGimmickAnimType_Switch2:
				case gmk::MapGimmickAnimType_Switch3:
				{
					uint8 SwitchId;

					if (IsFinished())
					{
						SwitchId = AnimType - gmk::MapGimmickAnimType_Switch1 + 1;
					}
					else
					{
						SwitchId = Sheet->GetUInt8Check(mm::Str32::Format("G%d_LOD_switchtype", i + 1), Params.Id);
					}

					GfFieldParts::SetSwitch(MapPartId, mm::Math::Clamp(SwitchId, 1, 3));

					break;
				}
			}
		}
	}
}

void gmk::ObjMapGimmick::ApplyStandaloneEffect(uint32 InMapPartId, bool bInLoop)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Effect.Create(InMapPartId);

	if (not Effect.IsCreated())
	{
		return;
	}

	if (not Effect.IsAssetValid(GfFieldPartEffectState_Anim))
	{
		return;
	}

	if (bInLoop)
	{
		if (not Effect.IsAssetLoop(GfFieldPartEffectState_Anim))
		{
			return;
		}
	}

	uint32 LodId = GfFieldParts::GetLodId(InMapPartId);
	ml::SceneAccSeamParts PartsAcc(GfFieldParts::GetMapSceneObj());
	uint32 PartCount = PartsAcc.GetPartCount();

	for (uint32 i = 0; i < PartCount; ++i)
	{
		ml::SceneAccSeamPart PartAcc = PartsAcc.GetPart(i);

		if (PartAcc.GetId() == LodId)
		{
			Effect.Play(GfFieldPartEffectState_Anim, PartAcc, false);

			if (Effect.IsPlay())
			{
				break;
			}
		}
	}
}

void gmk::ObjMapGimmick::SeqInit(float InDeltaTime)
{
	if (MapObjId)
	{
		if (gmk::Obj* MapObj = gmk::Manager::Get().FindObjById(gmk::Type_MapObj, MapObjId))
		{
			MapObj->As<gmk::ObjMapObj>()->SetGimmickPopControl(not IsFinished());
		}
		else if (gmk::Obj* RoutedMapObj = gmk::Manager::Get().FindObjById(gmk::Type_RoutedMapObj, MapObjId))
		{
			RoutedMapObj->As<gmk::ObjRoutedMapObj>()->SetGimmickPopControl(not IsFinished());
		}
		else
		{
			return;
		}
	}

	if (CanCreateGameObj())
	{
		ApplyFieldPartState();
	}

	UpdateFunc = &gmk::ObjMapGimmick::SeqUpdate;
}

void gmk::ObjMapGimmick::SeqUpdate(float InDeltaTime)
{
	if (gmk::Util::IsInterestPosExist())
	{
		if (CanPopGameObj())
		{
			CreateGameObj();
		}
		else if (CanDepopGameObj())
		{
			DisposeGameObj();
		}
	}

	if (GameObjHandle and bNameRaycast)
	{
		bNameDisplay = not gmk::Util::IsPointObstructed(GetPosition() + mm::Vec3(0.0f, 0.1f, 0.0f));
	}
}

bool gmk::ObjMapGimmick::IsFinished() const
{
	return GfDataFlags::Get(GfFlag1_MapGimmickSolved_Start, Params.Id);
}

bool gmk::ObjMapGimmick::IsNameDisplay() const
{
	return bNameDisplay;
}

float gmk::ObjMapGimmick::GetNameRadius() const
{
	return NameRadius;
}
