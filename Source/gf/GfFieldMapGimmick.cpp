#include "GfFieldMapGimmick.h"

#include "GfComCollider.h"
#include "GfFieldManager.h"
#include "GfFieldParts.h"
#include "GfFieldSound.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfSmallComQuestGimmick.h"

#include "bdat/Sheet.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gmk/Manager.h"
#include "gmk/Obj.h"
#include "gmk/ObjMapGimmick.h"
#include "gmk/ObjMapObj.h"
#include "gmk/Se.h"
#include "gmk/Util.h"

GfFieldMapGimmick::GfFieldMapGimmick()
{
}

GfFieldMapGimmick::~GfFieldMapGimmick()
{
}

void GfFieldMapGimmick::Start(GfObjHandle InObjHandle)
{
	GfFieldSkillChallenge::Start(InObjHandle);

	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(InObjHandle);

	if (not GmkObj)
	{
		End();

		bEnd = true;

		return;
	}

	const bdat::Sheet* GmkSheet = GmkObj->GetSheet();
	uint32 GmkId = GmkObj->GetId();

	bCameraLocal = GmkSheet->GetFlagValue("flag", GmkId, "gmkCamPos");
	bCameraNoWait = GmkSheet->GetFlagValue("flag", GmkId, "nowaitGmkCam");
	CameraPartyDisp = GmkSheet->GetUInt8Check("camGim_ATR", GmkId);

	uint16 ConditionId = GmkSheet->GetUInt16Check("OP_Condition", GmkId);
	uint8 GimmickType = GmkSheet->GetUInt8Check("OP_gimmickType", GmkId);
	uint16 GimmickId = GmkSheet->GetUInt16Check("OP_gimmickID", GmkId);
	uint16 ScenarioMin = GmkSheet->GetUInt16Check("OP_ScenarioFlagMin", GmkId);
	uint16 ScenarioMax = GmkSheet->GetUInt16Check("OP_ScenarioFlagMax", GmkId);
	uint16 QuestId = GmkSheet->GetUInt16Check("OP_QuestFlag", GmkId);
	uint8 QuestMin = GmkSheet->GetUInt8Check("OP_QuestFlagMin", GmkId);
	uint8 QuestMax = GmkSheet->GetUInt8Check("OP_QuestFlagMax", GmkId);
	uint32 TimeMask = GmkSheet->GetUInt16Check("OP_Time", GmkId);
	uint8 WeatherMask = GmkSheet->GetUInt8Check("OP_Weather", GmkId);

	gmk::Util::InitGameCond(UseCondition, ConditionId);
	gmk::Util::InitGimmickCond(UseGimmick, GimmickType, GimmickId);
	gmk::Util::InitScenarioCond(UseScenario, ScenarioMin, ScenarioMax);
	gmk::Util::InitQuestCond(UseQuest, QuestId, QuestMin, QuestMax);
	gmk::Util::InitTimeCond(UseTime, TimeMask);
	gmk::Util::InitWeatherCond(UseWeather, WeatherMask);

	if (GfObj* Obj = GfObjUtil::GetObj(InObjHandle))
	{
		if (Obj->TestAttributeFlag(GfObjAttributeFlag_Target) and not IsUseCondMatched())
		{
			gmk::Util::ReqDrawHelpMessage(GmkSheet->GetUInt16Check("missMSG_ID", GmkId));

			End();

			bEnd = true;

			return;
		}
	}

	GmkAcc.Create(GmkObj);

	if (const char* CameraName = mm::String::NullIfEmpty(GmkSheet->GetStringCheck("gmkCamName", GmkId)))
	{
		gmk::CameraParams CameraParams;

		CameraParams.Name = CameraName;
		CameraParams.PartyDisp = (gmk::CameraPartyDisp)CameraPartyDisp;
		CameraParams.bAutoPlay = false;

		if (bCameraLocal)
		{
			if (MapPartId)
			{
				mm::Mat44 Matrix;

				if (GfFieldParts::FindTransform(Matrix, MapPartId))
				{
					CameraParams.Position = mm::Mat44::GetTranslation(Matrix);
					CameraParams.Rotation = mm::Math::ATan2(Matrix.F.X, Matrix.F.Z);
					CameraParams.bLocal = true;
				}
			}
			else
			{
				GfObjAcc ObjAcc(ObjHandle);

				if (ObjAcc.IsValidTransform())
				{
					const fw::Transform& Transform = ObjAcc.GetWorldTransformNoSync();

					CameraParams.Position = Transform.Position;
					CameraParams.Rotation = mm::Quat::ToYaw(Transform.Rotation);
					CameraParams.bLocal = true;
				}
			}
		}

		GmkCamera.Create(CameraParams);

		CameraUpdateFunc = &GfFieldMapGimmick::SeqCameraWaitLoad;
	}
}

void GfFieldMapGimmick::End()
{
	for (uint32 i = 0; i < 5; ++i)
	{
		MapPartSe[i].Dispose();
	}

	CameraUpdateFunc = nullptr;
	MapPartUpdateFunc = nullptr;
	MapObjUpdateFunc = nullptr;
	MapGimmickPartIndex = 0;
	MapPartId = 0;

	GmkCamera.Dispose();

	GfFieldSkillChallenge::End();
}

bool GfFieldMapGimmick::IsEnd()
{
	if (not GfFieldSkillChallenge::IsEnd())
	{
		return false;
	}

	if (CameraUpdateFunc)
	{
		return false;
	}

	if (MapPartUpdateFunc)
	{
		return false;
	}

	if (MapObjUpdateFunc)
	{
		return false;
	}

	return true;
}

void GfFieldMapGimmick::OnFieldSkillSuccess()
{
	if (GmkCamera.IsValid())
	{
		GmkCamera.Play();
	}

	MapGimmickPartIndex = 1;
	MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartInit;
	MapObjUpdateFunc = &GfFieldMapGimmick::SeqMapObjInit;
}

void GfFieldMapGimmick::OnFieldSkillFail()
{
	CameraUpdateFunc = nullptr;
}

void GfFieldMapGimmick::Update(float InDeltaTime)
{
	if (not ObjHandle)
	{
		return;
	}

	bool bWasEnd = IsEnd();

	if (GmkCamera.IsValid())
	{
		GmkCamera.Update(InDeltaTime);

		CameraUpdateFunc.TryInvoke(this, InDeltaTime);

		if (CameraUpdateFunc == &GfFieldMapGimmick::SeqCameraWaitLoad)
		{
			return;
		}
	}

	GfFieldSkillChallenge::Update(InDeltaTime);

	MapPartUpdateFunc.TryInvoke(this, InDeltaTime);
	MapObjUpdateFunc.TryInvoke(this, InDeltaTime);

	if (not bWasEnd and IsEnd())
	{
		SetSolved();
	}
}

void GfFieldMapGimmick::SeqCameraWaitLoad(float InDeltaTime)
{
	if (not GmkCamera.IsLoaded())
	{
		return;
	}

	CameraUpdateFunc = &GfFieldMapGimmick::SeqCameraWaitEnd;
}

void GfFieldMapGimmick::SeqCameraWaitEnd(float InDeltaTime)
{
	if (not GmkCamera.IsEnd())
	{
		return;
	}

	CameraUpdateFunc = nullptr;
}

void GfFieldMapGimmick::SeqMapPartInit(float InDeltaTime)
{
	gmk::ObjMapGimmick* MapGimmickObj = GmkAcc.GetObj<gmk::ObjMapGimmick>();
	const bdat::Sheet* GmkSheet = MapGimmickObj->GetSheet();
	uint32 GmkId = MapGimmickObj->GetId();

	MapPartId = GmkSheet->GetUInt16Check(mm::Str32::Format("G%d_LODmodel", MapGimmickPartIndex), GmkId);

	if (MapPartId)
	{
		uint32 AnimType = GmkSheet->GetUInt8Check(mm::Str32::Format("G%d_LODanime_play", MapGimmickPartIndex), GmkId);

		switch (AnimType)
		{
			case gmk::MapGimmickAnimType_Disp:
			{
				GfFieldParts::SetDisp(MapPartId, false, false);

				MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartWaitDelay;

				break;
			}
			case gmk::MapGimmickAnimType_Anim:
			case gmk::MapGimmickAnimType_AnimReverse:
			case gmk::MapGimmickAnimType_AnimReset:
			{
				bool bReverse = AnimType == gmk::MapGimmickAnimType_AnimReverse;
				bool bReset = AnimType == gmk::MapGimmickAnimType_AnimReset;

				if (GfFieldParts::SetAnim(MapPartId, bReverse, bReset))
				{
					gmk::Util::ApplyMapPartFade(MapPartId, bReset);

					MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartWaitAnim;
				}
				else
				{
					MapGimmickObj->ApplyStandaloneEffect(MapPartId, false);

					MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartWaitDelay;
				}

				break;
			}
			case gmk::MapGimmickAnimType_Switch1:
			case gmk::MapGimmickAnimType_Switch2:
			case gmk::MapGimmickAnimType_Switch3:
			{
				GfFieldParts::SetSwitch(MapPartId, mm::Math::Clamp(AnimType - gmk::MapGimmickAnimType_Switch1 + 1, 1, 3));

				MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartWaitDelay;

				break;
			}
		}

		DelayElapsed = 0.0f;
		DelayDuration = GmkSheet->GetInt16Check(mm::Str32::Format("nextwait%d", MapGimmickPartIndex), GmkId);

		if (uint16 SoundId = GmkSheet->GetUInt16Check(mm::Str32::Format("G%d_LOD_SE", MapGimmickPartIndex), GmkId))
		{
			gmk::SeParams SeParams;

			if (GmkSheet->GetFlagValue("flag", GmkId, mm::Str32::Format("G%d_LOD_SE_type", MapGimmickPartIndex)))
			{
				SeParams.SoundPack = GfFieldSound::GetMapPack();
			}
			else
			{
				SeParams.SoundPack = GfFieldSound::GetCommonPack();
			}

			SeParams.SoundId = SoundId;
			SeParams.DistanceFar = GmkSheet->GetUInt8Check(mm::Str32::Format("G%d_LOD_size", MapGimmickPartIndex), GmkId);
			SeParams.DistanceNear = SeParams.DistanceFar;
			SeParams.Position = MapGimmickObj->GetPosition();

			MapPartSe[MapGimmickPartIndex - 1].Create(SeParams);
		}
	}
	else
	{
		MapPartUpdateFunc = nullptr;

		if (bCameraNoWait)
		{
			SetSolved();
		}
	}
}

void GfFieldMapGimmick::SeqMapPartWaitAnim(float InDeltaTime)
{
	if (GfFieldParts::IsPlayEnd(MapPartId))
	{
		MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartWaitDelay;
	}
}

void GfFieldMapGimmick::SeqMapPartWaitDelay(float InDeltaTime)
{
	DelayElapsed += InDeltaTime;

	if (DelayElapsed < DelayDuration)
	{
		return;
	}

	if (MapGimmickPartIndex < 5)
	{
		MapGimmickPartIndex++;
		MapPartUpdateFunc = &GfFieldMapGimmick::SeqMapPartInit;
	}
	else
	{
		MapPartUpdateFunc = nullptr;

		if (bCameraNoWait)
		{
			SetSolved();
		}
	}
}

void GfFieldMapGimmick::SeqMapObjInit(float InDeltaTime)
{
	const bdat::Sheet* GmkSheet = GmkAcc.GetObj()->GetSheet();
	uint32 GmkId = GmkAcc.GetObj()->GetId();
	uint32 MapObjId = GmkSheet->GetUInt16Check("mapobjID", GmkId);

	if (not MapObjId)
	{
		MapObjUpdateFunc = nullptr;

		return;
	}

	gmk::ObjMapObj* MapObj = gmk::Manager::Get().FindObjById(gmk::Type_MapObj, MapObjId)->As<gmk::ObjMapObj>();

	if (not MapObj)
	{
		End();

		return;
	}

	GfObjAcc ObjAcc(MapObj->GetGameObjHandle(0));

	if (not ObjAcc)
	{
		return;
	}

	MapObj->SetGimmickPopControl(false);

	if (not GmkSheet->GetFlagValue("flag", GmkId, "mapobj_fadeOUT_collision"))
	{
		if (GfComCollider* ColliderComponent = ObjAcc.GetObj()->GetColliderComponent())
		{
			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(0))
			{
				ColiObj->SetActivate(false);
			}

			if (fw::ColiObj* ColiObj = ColliderComponent->GetColiObj(1))
			{
				ColiObj->SetActivate(false);
			}
		}
	}

	MapObj->SetFadeOutEffect(GmkSheet->GetFloatCheck("mapobj_fadeOUT_TIME", GmkId), GfAttribute_Fire);

	if (fw::EffectPack* EffectPack = GfFieldManager::GetEffectPack())
	{
		if (const char* EffectName = mm::String::NullIfEmpty(GmkSheet->GetStringCheck("mapobjeffect", GmkId)))
		{
			fw::EffectManager& EffectManager = fw::EffectManager::Get();

			if (void* EffectBinData = EffectManager.SearchBinData(EffectName, EffectPack))
			{
				if (not EffectManager.IsLoop(EffectBinData))
				{
					fw::EffectParams Params;

					Params.Matrix = mm::Mat44::YawPitchRollTranslation(MapObj->GetRotation(), MapObj->GetPosition());
					Params.Scale = MapObj->GetScale().X;
					Params.Category = fw::EffectCategory_Field;

					EffectManager.CreateEfb(EffectBinData, Params);
				}
			}
		}
	}

	if (uint32 SoundId = GmkSheet->GetUInt16Check("mapobjSE", GmkId))
	{
		fw::SoundManager& SoundManager = fw::SoundManager::Get();

		if (MapObjSoundHandle)
		{
			if (SoundManager.IsLoop(MapObjSoundHandle))
			{
				SoundManager.Stop(MapObjSoundHandle, 0.0f);
			}

			MapObjSoundHandle = fw::SoundHandle();
		}

		MapObjSoundHandle = SoundManager.PlaySe(SoundId, GfFieldSound::GetMapPack(), 1.0f, fw::SoundCategory_None);

		SoundManager.SetPosition(MapObjSoundHandle, MapObj->GetPosition());
	}

	DelayDuration = GmkSheet->GetUInt16Check("mapobj_nextwait", GmkId);
	DelayElapsed = 0.0f;
	MapObjUpdateFunc = &GfFieldMapGimmick::SeqMapObjWaitDelay;
}

void GfFieldMapGimmick::SeqMapObjWaitDelay(float InDeltaTime)
{
	DelayElapsed += InDeltaTime;

	if (DelayElapsed < DelayDuration)
	{
		return;
	}

	MapObjUpdateFunc = nullptr;

	if (bCameraNoWait)
	{
		SetSolved();
	}
}

void GfFieldMapGimmick::SetSolved()
{
	if (bPass)
	{
		if (gmk::ObjMapGimmick* MapGimmickObj = GmkAcc.GetObj<gmk::ObjMapGimmick>())
		{
			GfSmallComQuestGimmick::Create(gmk::Type_MapGimmick, MapGimmickObj->GetId());

			MapGimmickObj->SetSolved();
		}
	}
}

bool GfFieldMapGimmick::IsUseCondMatched() const
{
	if (gmk::Util::IsValidGameCond(UseCondition) and not gmk::Util::CheckGameCond(UseCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(UseGimmick) and not gmk::Util::CheckGimmickCond(UseGimmick))
	{
		return false;
	}

	if (gmk::Util::IsValidScenarioCond(UseScenario) and not gmk::Util::CheckScenarioCond(UseScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(UseQuest) and not gmk::Util::CheckQuestCond(UseQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidTimeCond(UseTime) and not gmk::Util::CheckTimeCond(UseTime))
	{
		return false;
	}

	if (gmk::Util::IsValidWeatherCond(UseWeather) and not gmk::Util::CheckWeatherCond(UseWeather))
	{
		return false;
	}

	return true;
}
