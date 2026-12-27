#include "ObjSe.h"

#include "ActiveList.h"
#include "Binary.h"
#include "Util.h"

#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gf/GfBdat_FLD_SePop.h"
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

	SoundId = FLD_SePop_seName(InParams.Id);
	bMapSe = FLD_SePop_se_type(InParams.Id) != 0;
	bPlayOnce = FLD_SePop_play_once(InParams.Id) != 0;
	VolumeNear = FLD_SePop_volumeMAX(InParams.Id) / 100.0f;
	VolumeFar = FLD_SePop_volumeMIN(InParams.Id) / 100.0f;
	VolumeRoom = FLD_SePop_InRoom_volume(InParams.Id) / 100.0f;

	uint16 PopConditionId = FLD_SePop_Condition(InParams.Id);
	uint16 PopScenarioMin = FLD_SePop_ScenarioFlagMin(InParams.Id);
	uint16 PopScenarioMax = FLD_SePop_ScenarioFlagMax(InParams.Id);
	uint16 PopQuestId = FLD_SePop_QuestFlag(InParams.Id);
	uint8 PopQuestMin = FLD_SePop_QuestFlagMin(InParams.Id);
	uint8 PopQuestMax = FLD_SePop_QuestFlagMax(InParams.Id);
	uint32 PopTimeMask = FLD_SePop_SEpopTime(InParams.Id);
	uint8 PopWeatherMask = FLD_SePop_wtrSEType(InParams.Id);
	uint8 PopGimmickType = FLD_SePop_gimmickType(InParams.Id);
	uint16 PopGimmickId = FLD_SePop_gimmickID(InParams.Id);
	uint8 DepopGimmickType = FLD_SePop_OP_gimmickType(InParams.Id);
	uint16 DepopGimmickId = FLD_SePop_OP_gimmickID(InParams.Id);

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
