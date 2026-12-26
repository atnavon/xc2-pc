#include "ObjSeLine.h"

#include "ActiveList.h"
#include "Binary.h"
#include "IObjList.h"
#include "ObjSeLinePoint.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/SoundManager.h"

#include "gf/GfFieldSound.h"
#include "gf/GfGameManager.h"

gmk::ObjSeLine::ObjSeLine()
{
}

gmk::ObjSeLine::~ObjSeLine()
{
	gmk::ObjSeLine::Dispose();
}

void gmk::ObjSeLine::Create(const gmk::ObjParams& InParams)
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

void gmk::ObjSeLine::Dispose()
{
	DisposeSe(true);

	gmk::Obj::Dispose();
}

void gmk::ObjSeLine::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bPop = IsPopCondMatched();

	if (CanPopSe())
	{
		CreateSe();
	}
	else if (CanDepopSe())
	{
		DisposeSe(true);
	}
}

void gmk::ObjSeLine::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjSeLine::ApplyDisp()
{
	if (SoundHandle)
	{
		fw::SoundManager::Get().SetVolume(SoundHandle, bDisp ? VolumeFar : 0.0f, 0.0f);
	}
}

void gmk::ObjSeLine::UpdateInActiveList(float InDeltaTime)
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

	const gmk::bin::ObjSeLine& BinData = GetBinData();

	if (BinData.DistanceFar <= 0.0f)
	{
		return;
	}

	if (not gmk::Util::IsPlayerExist())
	{
		return;
	}

	mm::Vec3 PlayerPos = gmk::Util::GetPlayerPos();
	float Distance = MM_LARGE_FLOAT;
	uint32 PointCount = GetPointCount();

	if (PointCount > 1)
	{
		mm::Vec3 LineStart;

		if (not GetPointPos(LineStart, 0))
		{
			return;
		}

		for (uint32 i = 1; i < PointCount; ++i)
		{
			mm::Vec3 LineEnd;

			if (not GetPointPos(LineEnd, i))
			{
				return;
			}

			mm::Vec3 NearestPos;

			mm::Math::ClosestPointLinePoint(NearestPos, LineStart, LineEnd, PlayerPos);

			Distance = mm::Math::Min(Distance, mm::Vec3::Distance(PlayerPos, NearestPos));

			LineStart = LineEnd;
		}
	}

	float Alpha = mm::Math::AlphaSafe(Distance, BinData.DistanceNear, BinData.DistanceFar);
	float Volume = mm::Math::Sat(mm::Math::Lerp(VolumeNear, VolumeFar, Alpha));

	Volume = mm::Math::Lerp(VolumeFar, Volume, mm::Math::Min(Elapsed, 1.0f));

	if (GfGameManager::IsRoom())
	{
		Volume *= VolumeRoom;
	}

	fw::SoundManager::Get().SetVolume(SoundHandle, Volume, 0.0f);
}

void gmk::ObjSeLine::CreateSe()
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

		GmkActiveList<gmk::ObjSeLine>::Get().AddObj(this);
	}
	else
	{
		Dispose();
	}
}

void gmk::ObjSeLine::DisposeSe(bool bInFadeOut)
{
	if (SoundHandle)
	{
		fw::SoundManager::Get().Stop(SoundHandle, bInFadeOut ? 1.0f : 0.0f);

		SoundHandle = fw::SoundHandle();

		GmkActiveList<gmk::ObjSeLine>::Get().RemoveObj(this);
	}
}

bool gmk::ObjSeLine::CanPopSe() const
{
	if (SoundHandle)
	{
		return false;
	}

	if (not bPop)
	{
		return false;
	}

	return IsPlayerInsideBounds();
}

bool gmk::ObjSeLine::CanDepopSe() const
{
	if (not SoundHandle)
	{
		return false;
	}

	if (not bPop)
	{
		return true;
	}

	return not IsPlayerInsideBounds();
}

bool gmk::ObjSeLine::IsPopCondMatched() const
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

bool gmk::ObjSeLine::IsPlayerInsideBounds() const
{
	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	const gmk::bin::ObjSeLine& BinData = GetBinData();

	mm::Vec3 PlayerPos = gmk::Util::GetPlayerPos();
	mm::Vec3 BoundsMin = BinData.BoundsMin;
	mm::Vec3 BoundsMax = BinData.BoundsMax;

	if (PlayerPos.X < BoundsMin.X or PlayerPos.X >= BoundsMax.X)
	{
		return false;
	}

	if (PlayerPos.Y < BoundsMin.Y or PlayerPos.Y >= BoundsMax.Y)
	{
		return false;
	}

	if (PlayerPos.Z < BoundsMin.Z or PlayerPos.Z >= BoundsMax.Z)
	{
		return false;
	}

	return true;
}

gmk::IObjList* gmk::ObjSeLine::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_SeLinePoint);
}

gmk::ObjSeLinePoint* gmk::ObjSeLine::GetPoint(uint32 InIndex) const
{
	gmk::IObjList* PointList = GetPointList();

	if (not PointList)
	{
		return nullptr;
	}

	uint32 ObjIndex = GetBinData().PointIndexStart + InIndex;

	if (ObjIndex >= PointList->GetObjCount())
	{
		return nullptr;
	}

	return PointList->GetObj(ObjIndex)->As<gmk::ObjSeLinePoint>();
}

uint32 gmk::ObjSeLine::GetPointCount() const
{
	const gmk::bin::ObjSeLine& BinData = GetBinData();

	return BinData.PointIndexEnd - BinData.PointIndexStart;
}

bool gmk::ObjSeLine::GetPointPos(mm::Vec3& OutPos, uint32 InIndex) const
{
	gmk::ObjSeLinePoint* Point = GetPoint(InIndex);

	if (not Point)
	{
		return false;
	}

	OutPos = Point->GetBinData().Position;

	return true;
}
