#include "ObjMapGimmick.h"

#include "Manager.h"
#include "ObjMapObj.h"
#include "ObjRoutedMapObj.h"
#include "Util.h"

#include "gf/GfBdat_FLD_MapGimmick.h"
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

	NameRadius = FLD_MapGimmick_nameRadius(InParams.Id);
	MapObjId = FLD_MapGimmick_mapobjID(InParams.Id);
	bNameRaycast = FLD_MapGimmick_MSG_ray(InParams.Id) != 0;

	uint16 PopConditionId = FLD_MapGimmick_Condition(InParams.Id);
	uint8 PopGimmickType = FLD_MapGimmick_gimmickType(InParams.Id);
	uint16 PopGimmickId = FLD_MapGimmick_gimmickID(InParams.Id);
	uint32 PopTimeMask = FLD_MapGimmick_popTime(InParams.Id);
	uint8 PopWeatherMask = FLD_MapGimmick_popWeather(InParams.Id);
	uint16 PopRadius = FLD_MapGimmick_nameRadius(InParams.Id);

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
	for (uint32 i = 0; i < FLD_MapGimmick_G_LODmodel_COUNT; ++i)
	{
		if (uint16 MapPartId = FLD_MapGimmick_G_LODmodel(Params.Id, i))
		{
			uint32 AnimType = FLD_MapGimmick_G_LODanime_play(Params.Id, i);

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
						SwitchId = FLD_MapGimmick_G_LOD_switchtype(Params.Id, i);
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
