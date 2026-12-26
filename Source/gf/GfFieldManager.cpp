#include "GfFieldManager.h"

#include "GfBdat_FLD_maplist.h"
#include "GfBdat_MSG_fld_landmark.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfEventManager.h"
#include "GfFieldCollect.h"
#include "GfFieldDamageManager.h"
#include "GfFieldGimmick.h"
#include "GfFieldGimmickTutorial.h"
#include "GfFieldGrave.h"
#include "GfFieldJump.h"
#include "GfFieldMapGimmick.h"
#include "GfFieldObjManager.h"
#include "GfFieldParts.h"
#include "GfFieldSound.h"
#include "GfFieldTime.h"
#include "GfFieldTreasureBox.h"
#include "GfFieldWarp.h"
#include "GfFieldWeather.h"
#include "GfGameManager.h"
#include "GfMapManager.h"
#include "GfPauseManager.h"
#include "GfSaveData.h"
#include "GfScriptManager.h"
#include "GfSmallComScript.h"

#include "fw/RenderParam.h"
#include "fw/WindManager.h"

#include "ui/Str.h"

void GfFieldManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	GfFieldTime::Update(InUpdateInfo);
	GfFieldSound::Update(InUpdateInfo);
	GfFieldWeather::Update(InUpdateInfo);

	if (not GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		GfFieldObjManager::Update(InUpdateInfo);
		GfFieldGimmick::Update(InUpdateInfo);

		if (GfFieldCollect* Collect = GfFieldCollect::GetPtr())
		{
			Collect->Update(InUpdateInfo.ElapsedGameTime);
		}

		if (GfFieldTreasureBox* TreasureBox = GfFieldTreasureBox::GetPtr())
		{
			TreasureBox->Update(InUpdateInfo.ElapsedGameTime);
		}

		if (GfFieldMapGimmick* MapGimmick = GfFieldMapGimmick::GetPtr())
		{
			MapGimmick->Update(InUpdateInfo.ElapsedGameTime);
		}

		if (GfFieldGrave* Grave = GfFieldGrave::GetPtr())
		{
			Grave->Update(InUpdateInfo.ElapsedGameTime);
		}

		if (GfFieldJump* Jump = GfFieldJump::GetPtr())
		{
			Jump->Update(InUpdateInfo.ElapsedGameTime);
		}

		if (GfFieldWarp* Warp = GfFieldWarp::GetPtr())
		{
			Warp->Update(InUpdateInfo.ElapsedGameTime);
		}

		GfFieldParts::Update(InUpdateInfo);
	}

	GfMapManager::SetEnvTime(GfFieldTime::GetHour(), GfFieldTime::GetMinute());

	if (fw::WindManager* WindManager = fw::WindManager::GetPtr())
	{
		fw::RenderParam::SetGlobalWindPower(WindManager->GetGlobalWindPower(), 0);
	}
}

void GfFieldManager::Clear()
{
	GfFieldTime::Clear();
	GfFieldWeather::Clear();
	GfFieldSound::Clear();
	GfFieldParts::ApplyInitialState();
}

void GfFieldManager::SetupGame()
{
	GfFieldTime::SetupGame();
	GfFieldWeather::SetupGame();
	GfSmallComScript::Create(GfScriptSlot_Field, "field", false);
}

void GfFieldManager::DestroyObj()
{
	GfFieldObjManager::DestroyObj();
}

bool GfFieldManager::ExecMapScript()
{
	const char* MapResourceName = GfDataMap::GetMapResourceName(GfGameManager::GetMapJumpId());

	if (mm::String::IsNullOrEmpty(MapResourceName))
	{
		return false;
	}

	GfSmallComScript::Create(GfScriptSlot_Zone, mm::Str64::Format("fld_%s", MapResourceName), false);

	return true;
}

void GfFieldManager::DestroyMapScript()
{
	GfSmallComScript::Create(GfScriptSlot_Zone, nullptr, false);
}

void GfFieldManager::SetLandmarkPoint(uint32 InMapJumpId, const mm::Vec3& InPosition, float InRotation)
{
	if (GfDataMap::GetMapId(InMapJumpId) != GfMapId_LandOfChallenge)
	{
		GfGameData& GameData = GfDataManager::GetGameData();

		GameData.LandmarkMapJumpId = InMapJumpId;
		GameData.LandmarkPosition = InPosition;
		GameData.LandmarkRotation = InRotation;
	}
}

fw::EffectPack* GfFieldManager::GetEffectPack()
{
	return GfMapManager::GetEffectPack();
}

ui::Str GfFieldManager::GetMapName()
{
	if (uint32 MapId = GfGameManager::GetMapId())
	{
		return GfDataMap::GetName(MapId);
	}

	return ui::Str();
}

ui::Str GfFieldManager::GetLandmarkName()
{
	if (gmk::ObjLandmark* GmkLandmarkObj = gmk::LandmarkManager::GetLandmark())
	{
		return ui::Str(fld_landmark, GmkLandmarkObj->GetNameTextId());
	}

	return ui::Str();
}

uint32 GfFieldManager::GetLandmarkMapJumpId()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	if (GameData.LandmarkMapJumpId)
	{
		return GameData.LandmarkMapJumpId;
	}

	return GfGameManager::GetMapJumpId();
}

const mm::Vec3& GfFieldManager::GetLandmarkPosition()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	if (GameData.LandmarkMapJumpId)
	{
		return GameData.LandmarkPosition;
	}

	return mm::Vec3::Zero;
}

float GfFieldManager::GetLandmarkRotation()
{
	const GfGameData& GameData = GfDataManager::GetGameData();

	if (GameData.LandmarkMapJumpId)
	{
		return GameData.LandmarkRotation;
	}

	return 0.0f;
}

float GfFieldManager::GetEnemyBalloonRadius()
{
	return This->EnemyBalloonRadius;
}

bool GfFieldManager::IsExecMapScriptBusy()
{
	return not GfScriptManager::IsScriptLoadError(GfScriptSlot_Zone) and not GfScriptManager::IsScriptActive(GfScriptSlot_Zone);
}

bool GfFieldManager::IsDestroyMapScriptBusy()
{
	return not GfScriptManager::IsScriptLoadError(GfScriptSlot_Zone) and GfScriptManager::IsScriptActive(GfScriptSlot_Zone);
}

bool GfFieldManager::IsExistDestroyObj()
{
	return GfFieldObjManager::IsExistObj();
}

GfFieldManager::GfFieldManager()
{
	GfFieldTime::Build();
	GfFieldWeather::Build();
	GfFieldSound::Build();
	GfFieldGimmick::Build();
	GfFieldCollect::Build();
	GfFieldTreasureBox::Build();
	GfFieldMapGimmick::Build();
	GfFieldGrave::Build();
	GfFieldJump::Build();
	GfFieldWarp::Build();
	GfFieldGimmickTutorial::Build();
	GfFieldParts::Build();
	GfFieldObjManager::Build();
	GfFieldDamageManager::Build();

	GfEventManager::AddListener(this);
}

GfFieldManager::~GfFieldManager()
{
	if (not GfGameManager::IsGameObjEmpty())
	{
		GfSleepTicks();
	}

	GfFieldDamageManager::Destroy();
	GfFieldObjManager::Destroy();
	GfFieldParts::Destroy();
	GfFieldGimmickTutorial::Destroy();
	GfFieldWarp::Destroy();
	GfFieldJump::Destroy();
	GfFieldGrave::Destroy();
	GfFieldMapGimmick::Destroy();
	GfFieldTreasureBox::Destroy();
	GfFieldCollect::Destroy();
	GfFieldGimmick::Destroy();
	GfFieldSound::Destroy();
	GfFieldWeather::Destroy();
	GfFieldTime::Destroy();

	GfEventManager::RemoveListener(this);
}

void GfFieldManager::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	GfFieldSound::Event_PlayEvent(InType, InEventId);
	GfFieldParts::Event_PlayEvent(InType, InEventId);
}

void GfFieldManager::IGfEvent_Pause(GfPauseFlags InRemovedFlags, GfPauseFlags InAddedFlags)
{
	GfFieldWeather::Event_Pause(InRemovedFlags, InAddedFlags);
	GfFieldSound::Event_Pause(InRemovedFlags, InAddedFlags);
}

void GfFieldManager::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	switch (InType)
	{
		case GfEventType_MapJumpFadeOut:
		{
			DestroyMapScript();

			break;
		}
		case GfEventType_MapJumpAfterCreate:
		{
			if (InParams.MapId)
			{
				EnemyBalloonRadius = FLD_maplist_e_balloondisp_r(InParams.MapId);
			}

			break;
		}
	}

	GfFieldParts::Event_MapJump(InType, InParams);
	GfFieldMapGimmick::Get().Event_MapJump(InType, InParams);
	GfFieldGrave::Get().Event_MapJump(InType, InParams);
	GfFieldJump::Get().Event_MapJump(InType, InParams);
	GfFieldWarp::Get().Event_MapJump(InType, InParams);
	GfFieldTreasureBox::Get().Event_MapJump(InType, InParams);
	GfFieldCollect::Get().Event_MapJump(InType, InParams);
	GfFieldGimmickTutorial::Event_MapJump(InType, InParams);
	GfFieldWeather::Event_MapJump(InType, InParams);
	GfFieldSound::Event_MapJump(InType, InParams);
}

void GfFieldManager::IGfEvent_BattleEnd()
{
	GfFieldSound::Event_BattleEnd();
}

void GfFieldManager::IGfEvent_GameMapModel(GfObjHandle InObjHandle, bool bInCreate)
{
	GfFieldSound::Event_GameMapModel(InObjHandle, bInCreate);

	GfFieldParts::Event_GameMapModel(InObjHandle, bInCreate);
}
