#include "GfMapManager.h"

#include "GfComModel.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfInfo.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"
#include "GfObjSetupMap.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"
#include "GfSmallCom.h"

#include "fw/ColiObj.h"
#include "fw/EffectManager.h"
#include "fw/RenderParam.h"
#include "fw/WindManager.h"
#include "fw/WindResource.h"

#include "ml/SceneAccSystem.h"
#include "ml/Timer.h"

#include "mm/Threading.h"

void GfMapManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	GfObjAcc MapObjAcc(This->MapObjHandle);

	MapObjAcc.SetModelSpeed(GfGameManager::GetFieldSpeed(InUpdateInfo));
}

void GfMapManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	fw::UpdateInfo EffectUpdateInfo(InUpdateInfo.ElapsedRealTime, GfGameManager::GetFieldSpeed(InUpdateInfo));

	This->Effect.Update(EffectUpdateInfo);
}

void GfMapManager::SetEnvTime(uint32 InHour, uint32 InMinute)
{
	fw::RenderParam::SetTime(InHour, InMinute, 0);
}

void GfMapManager::SetEnvWeather(GfWeatherType InWeatherType, float InFadeDuration)
{
	if (InWeatherType == GfWeatherType_COUNT)
	{
		InWeatherType = GfWeatherType_None;
	}

	fw::RenderParam::SetWeather(InWeatherType, InFadeDuration, 0);
}

void GfMapManager::DestroyObj()
{
	if (This->MapObjHandle)
	{
		GfObjUtil::Destroy(This->MapObjHandle);
	}
}

void GfMapManager::BuildMapData(GfObjHandle InObjHandle)
{
	GfObjSetupMap* ObjSetup = GfObjUtil::GetSetupMap(InObjHandle);

	if (not ObjSetup->bGameMap)
	{
		return;
	}

	This->MapAssetHandle = GfObjUtil::GetAssetHandle(InObjHandle);

	This->Collision.Initialize(This->MapAssetHandle);

	if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
	{
		EffectManager->SetDisableCollision(false);
	}

	This->Navi.Initialize(This->MapAssetHandle);

	fw::ModelObj* ModelObj = nullptr;

	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (GfComModel* ModelComponent = Obj->GetModelComponent())
		{
			ModelObj = ModelComponent->GetModelObj();
		}
	}

	This->Effect.Initialize(This->MapAssetHandle, ModelObj);

	CreateWind();
}

void GfMapManager::DestroyMapData(GfObjHandle InObjHandle)
{
	GfObjSetupMap* ObjSetup = GfObjUtil::GetSetupMap(InObjHandle);

	if (not ObjSetup->bGameMap)
	{
		return;
	}

	GfEventManager::CallGameMapModel(InObjHandle, false);

	This->MapJumpId = 0;
	This->MapId = 0;
	This->MapAssetHandle = GfAssetHandle();

	DestroyWind();

	This->Effect.Finalize();
	This->Navi.Finalize();

	if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
	{
		EffectManager->SetDisableCollision(true);

		ml::Timer Timer;

		Timer.Start();

		while (Timer.GetElapsedSec() < ml::FrameToTime(1.0f))
		{
			mm::Threading::Yield();
		}
	}

	This->Collision.Finalize();
}

void GfMapManager::CreateWind()
{
	fw::WindManager& WindManager = fw::WindManager::Get();

	mm::Vec3 BoundsMin = mm::Vec3(-10000.0f);
	mm::Vec3 BoundsMax = mm::Vec3(10000.0f);

	if (fw::ColiObj* MapColiObj = This->Collision.GetCollider())
	{
		MapColiObj->GetAABB(BoundsMin, BoundsMax);
	}

	This->WindResource <<= WindManager.CreateWindResource(BoundsMin, BoundsMax);

	WindManager.BuildWorld(This->WindResource->GetResWind());
	WindManager.SetGlobalWind(0);
}

void GfMapManager::DestroyWind()
{
	fw::WindManager::Get().DestroyWorld();

	mm::SafeRelease(This->WindResource);
}

bool GfMapManager::IsMapReady()
{
	if (GfReqSmallComManager::IsExistCommand(GfSmallComType_CreateMapObj))
	{
		return false;
	}

	if (not This->MapObjHandle)
	{
		return not This->MapJumpId or This->MapJumpId == NO_INDEX;
	}

	if (not This->Collision.IsReady())
	{
		return false;
	}

	if (not This->Effect.IsReady())
	{
		return false;
	}

	return true;
}

bool GfMapManager::IsExistDestroyObj()
{
	if (not This->MapObjHandle)
	{
		return false;
	}

	ml::SceneAccSystem SystemAcc;

	return SystemAcc.IsSeamActive();
}

uint32 GfMapManager::GetMapId()
{
	return This->MapId;
}

uint32 GfMapManager::GetMapJumpId()
{
	return This->MapJumpId;
}

GfObjHandle GfMapManager::GetObjHandle()
{
	return This->MapObjHandle;
}

fw::ModelObj* GfMapManager::GetModelObj()
{
	GfObj* Obj = GfObjUtil::GetObj(This->MapObjHandle);

	if (not Obj)
	{
		return nullptr;
	}

	GfComModel* ModelComponent = Obj->GetModelComponent();

	if (not ModelComponent)
	{
		return nullptr;
	}

	return ModelComponent->GetModelObj();
}

fw::ColiObj* GfMapManager::GetColiObj()
{
	return This->Collision.GetCollider();
}

fw::EffectPack* GfMapManager::GetEffectPack()
{
	return This->Effect.GetEffectPack();
}

GfMapManager::GfMapManager()
{
	GfObjManager::AddListener(this, GfObjEventType_All);
	GfEventManager::AddListener(this);
}

GfMapManager::~GfMapManager()
{
	GfObjUtil::Destroy(MapObjHandle);

	while (MapObjHandle)
	{
		GfSleepTicks();
	}

	GfEventManager::RemoveListener(this);
	GfObjManager::RemoveListener(this);
}

void GfMapManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpFadeOut:
		{
			if (MapId != InParams.MapId)
			{
				Effect.DestroyEffect();
			}

			break;
		}
		case GfEventType_MapJumpBeforeCreate:
		{
			MapId = InParams.MapId;
			MapJumpId = InParams.MapJumpId;

			break;
		}
	}
}

void GfMapManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (InObjType != GfObjType_Map)
	{
		return;
	}

	switch (InType)
	{
		case GfObjEventType_CreateBegin:
		{
			GfObjSetupMap* Setup = mm::RTTI::Cast<GfObjSetupMap>(GfObjManager::GetObjInfo(InObjHandle)->Setup);

			if (Setup->bGameMap)
			{
				MapObjHandle = InObjHandle;
			}

			break;
		}
		case GfObjEventType_CreateEnd:
		{
			BuildMapData(InObjHandle);

			break;
		}
		case GfObjEventType_DestroyBegin:
		{
			DestroyMapData(InObjHandle);

			break;
		}
		case GfObjEventType_DestroyEnd:
		{
			GfObjSetupMap* Setup = mm::RTTI::Cast<GfObjSetupMap>(GfObjManager::GetObjInfo(InObjHandle)->Setup);

			if (Setup->bGameMap)
			{
				MapObjHandle = GfObjHandle();
			}

			break;
		}
	};
}
