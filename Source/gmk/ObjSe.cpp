#include "ObjSe.h"

#include "ActiveList.h"
#include "Binary.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gf/GfFieldSound.h"
#include "gf/GfGameManager.h"

gmk::ObjSe::ObjSe()
{
}

gmk::ObjSe::~ObjSe()
{
	gmk::ObjSe::Dispose();
}

void gmk::ObjSe::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	SoundId = Sheet->GetUInt16Check("seName", InParams.Id);
	bMapSe = Sheet->GetFlagValue("flag", InParams.Id, "se_type") != 0;
	bPlayOnce = Sheet->GetFlagValue("flag", InParams.Id, "play_once") != 0;
	VolumeNear = Sheet->GetUInt8Check("volumeMAX", InParams.Id) / 100.0f;
	VolumeFar = Sheet->GetUInt8Check("volumeMIN", InParams.Id) / 100.0f;
	VolumeRoom = Sheet->GetUInt8Check("InRoom_volume", InParams.Id) / 100.0f;

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);
	uint32 PopTimeMask = Sheet->GetUInt16Check("SEpopTime", InParams.Id);
	uint8 PopWeatherMask = Sheet->GetUInt8Check("wtrSEType", InParams.Id);
	uint8 PopGimmickType = Sheet->GetUInt8Check("gimmickType", InParams.Id);
	uint16 PopGimmickId = Sheet->GetUInt16Check("gimmickID", InParams.Id);
	uint8 DepopGimmickType = Sheet->GetUInt8Check("OP_gimmickType", InParams.Id);
	uint16 DepopGimmickId = Sheet->GetUInt16Check("OP_gimmickID", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);
	gmk::Util::InitGimmickCond(PopGimmick, PopGimmickType, PopGimmickId);
	gmk::Util::InitGimmickCond(DepopGimmick, DepopGimmickType, DepopGimmickId);
}

void gmk::ObjSe::Dispose()
{
	DisposeSe(false);
	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjSe::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bool bNewPop = IsPopCondMatched();

	if (bNewPop != bPop)
	{
		if (bNewPop)
		{
			CreatePhantom();
		}
		else
		{
			DisposePhantom();
		}

		bPop = bNewPop;
	}

	if (CanPopSe())
	{
		CreateSe();
	}
	else if (CanDepopSe())
	{
		DisposeSe(true);
	}
}

void gmk::ObjSe::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjSe::ApplyDisp()
{
	if (SoundHandle)
	{
		fw::SoundManager::Get().SetVolume(SoundHandle, bDisp ? VolumeFar : 0.0f, 0.0f);
	}
}

void gmk::ObjSe::UpdateInActiveList(float InDeltaTime)
{
	if (not SoundHandle)
	{
		return;
	}

	Elapsed += InDeltaTime;

	if (not bDisp)
	{
		return;
	}

	const gmk::bin::ObjSe& BinData = GetBinData();

	if (BinData.DistanceFar <= 0.0f)
	{
		return;
	}

	if (not gmk::Util::IsPlayerExist())
	{
		return;
	}

	float Distance = mm::Vec3::Distance(gmk::Util::GetPlayerPos(), GetPosition());
	float Alpha = mm::Math::AlphaSafe(Distance, BinData.DistanceNear, BinData.DistanceFar);
	float Volume = mm::Math::Sat(mm::Math::Lerp(VolumeNear, VolumeFar, Alpha));

	Volume = mm::Math::Lerp(VolumeFar, Volume, mm::Math::Min(Elapsed, 1.0f));

	if (GfGameManager::IsRoom())
	{
		Volume *= VolumeRoom;
	}

	fw::SoundManager::Get().SetVolume(SoundHandle, Volume, 0.0f);
}

void gmk::ObjSe::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	if (IsAreaShape())
	{
		Phantom.Create(this, nullptr, false);
	}
}

void gmk::ObjSe::DisposePhantom()
{
	Phantom.Dispose();
}

void gmk::ObjSe::CreateSe()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeSe(true);

	if (bPlayOnce and bPlay)
	{
		return;
	}

	fw::SoundPack* SoundPack;

	if (bMapSe)
	{
		SoundPack = GfFieldSound::GetMapPack();
	}
	else
	{
		SoundPack = GfFieldSound::GetCommonPack();
	}

	SoundHandle = fw::SoundManager::Get().PlaySe(SoundId, SoundPack, VolumeFar, fw::SoundCategory_Env);

	if (SoundHandle)
	{
		Elapsed = 0.0f;
		bPlay = true;

		GmkActiveList<gmk::ObjSe>::Get().AddObj(this);
	}
	else
	{
		Dispose();
	}
}

void gmk::ObjSe::DisposeSe(bool bInFadeOut)
{
	if (SoundHandle)
	{
		fw::SoundManager::Get().Stop(SoundHandle, bInFadeOut ? 1.0f : 0.0f);

		SoundHandle = fw::SoundHandle();

		GmkActiveList<gmk::ObjSe>::Get().RemoveObj(this);
	}
}

bool gmk::ObjSe::CanPopSe() const
{
	if (SoundHandle)
	{
		return false;
	}

	if (not bPop)
	{
		return false;
	}

	if (Phantom.IsValid() and not Phantom.IsEnter())
	{
		return false;
	}

	return true;
}

bool gmk::ObjSe::CanDepopSe() const
{
	if (not SoundHandle)
	{
		return false;
	}

	if (not bPop)
	{
		return true;
	}

	if (Phantom.IsValid() and not Phantom.IsEnter())
	{
		return true;
	}

	return false;
}

bool gmk::ObjSe::IsPopCondMatched() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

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

	if (gmk::Util::IsValidGimmickCond(DepopGimmick) and gmk::Util::CheckGimmickCond(DepopGimmick))
	{
		return false;
	}

	return true;
}
