#include "ObjEffect.h"

#include "Binary.h"
#include "IObjList.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"

#include "gf/GfFieldManager.h"

gmk::ObjEffect::ObjEffect()
{
}

gmk::ObjEffect::~ObjEffect()
{
	gmk::ObjEffect::Dispose();
}

void gmk::ObjEffect::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	const gmk::bin::ObjEffect& BinEffect = GetBinData();

	uint32 PopTimeMask = 0;

	if (BinEffect.bMorning)
	{
		PopTimeMask |= GfTimeRangeFlag_Morning;
	}

	if (BinEffect.bNoontime)
	{
		PopTimeMask |= GfTimeRangeFlag_Noontime;
	}

	if (BinEffect.bAfternoon)
	{
		PopTimeMask |= GfTimeRangeFlag_Afternoon;
	}

	if (BinEffect.bEvening)
	{
		PopTimeMask |= GfTimeRangeFlag_Evening;
	}

	if (BinEffect.bLateNight)
	{
		PopTimeMask |= GfTimeRangeFlag_LateNight;
	}

	if (BinEffect.bDawn)
	{
		PopTimeMask |= GfTimeRangeFlag_Dawn;
	}

	uint32 PopWeatherMask = 0;

	if (BinEffect.bWeatherDefault)
	{
		PopWeatherMask |= GfWeatherPresetFlag_Default;
	}

	if (BinEffect.bWeatherA)
	{
		PopWeatherMask |= GfWeatherPresetFlag_A;
	}

	if (BinEffect.bWeatherB)
	{
		PopWeatherMask |= GfWeatherPresetFlag_B;
	}

	if (BinEffect.bWeatherC)
	{
		PopWeatherMask |= GfWeatherPresetFlag_C;
	}

	if (BinEffect.bWeatherD)
	{
		PopWeatherMask |= GfWeatherPresetFlag_D;
	}

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);
	gmk::Util::InitInOutCond(PopInOut, BinEffect.bIndoor, BinEffect.bOutdoor);

	if (BinEffect.bCloudSeaLow and not BinEffect.bCloudSeaHigh)
	{
		gmk::Util::InitCloudCond(PopCloud, GfCloudSeaType_Low);
	}
	else if (not BinEffect.bCloudSeaLow and BinEffect.bCloudSeaHigh)
	{
		gmk::Util::InitCloudCond(PopCloud, GfCloudSeaType_High);
	}

	UpdateFunc = &gmk::ObjEffect::SeqValidateEffect;
}

void gmk::ObjEffect::Dispose()
{
	UpdateFunc = nullptr;
	CondFlags.Clear();

	DisposeEffect(false);

	gmk::Obj::Dispose();
}

void gmk::ObjEffect::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdatePopDepopCond();

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjEffect::UpdatePopDepopCond()
{
	bIndoorChanged = bIndoor != gmk::Util::CheckInOutCond(PopInOut);
	bIndoor = gmk::Util::CheckInOutCond(PopInOut);

	CondFlags.Set(gmk::EffectCondFlag_PopCommon, IsPopCommonCondMatched());

	mm::Vec3 Position;

	if (bCamAxis)
	{
		if (not gmk::Util::IsCameraExist())
		{
			return;
		}

		Position = gmk::Util::GetCameraPos();
	}
	else
	{
		if (not gmk::Util::IsPlayerExist())
		{
			return;
		}

		Position = gmk::Util::GetPlayerPos();
	}

	CondFlags.Set(gmk::EffectCondFlag_PopDist, IsPopDistCondMatched(Position));
	CondFlags.Set(gmk::EffectCondFlag_DepopDist, IsDepopDistCondMatched(Position));
}

void gmk::ObjEffect::ResetEffect()
{
	DisposeEffect(false);

	UpdateFunc = &gmk::ObjEffect::SeqValidateEffect;
}

void gmk::ObjEffect::CreateEffect()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	const gmk::bin::ObjEffect& BinEffect = GetBinData();
	mm::Vec3 Position;
	mm::Vec3 Rotation;

	GetLocatorPosRot(Position, Rotation);

	if (BinEffect.bSnapToGround)
	{
		GetPositionSnapToGround(Position, Position, true);
	}

	fw::EffectParams EffectParams;

	EffectParams.Matrix = mm::Mat44::YawPitchRollTranslation(Rotation, Position);
	EffectParams.Color.RGB = mm::Col3::FromRGBA(BinEffect.Color);
	EffectParams.Color.A = 1.0f;
	EffectParams.Scale = BinEffect.Scale;
	EffectParams.FadeInStart = BinEffect.FadeInStart;
	EffectParams.FadeInEnd = BinEffect.FadeInEnd;
	EffectParams.FadeOutStart = BinEffect.FadeOutStart;
	EffectParams.FadeOutEnd = BinEffect.FadeOutEnd;
	EffectParams.bDisp = bDisp;
	EffectParams.Category = fw::EffectCategory_Field;

	EffectHandle = fw::EffectManager::Get().CreateEfb(BinEffectData, EffectParams);

	if (BinEffect.StartTime)
	{
		fw::EffectManager::Get().Skip(EffectHandle, BinEffect.StartTime);
	}
}

void gmk::ObjEffect::DisposeEffect(bool bInFadeOut)
{
	if (EffectHandle)
	{
		fw::EffectManager& EffectManager = fw::EffectManager::Get();

		if (bInFadeOut and not bIndoorChanged)
		{
			if (EffectManager.GetDeadType(EffectHandle))
			{
				EffectManager.Dead(EffectHandle);
			}
			else
			{
				EffectManager.FadeOut(EffectHandle, 5);
			}
		}
		else
		{
			fw::EffectManager::Get().Remove(EffectHandle);
		}

		EffectHandle = fw::EffectHandle();
	}
}

void gmk::ObjEffect::SeqValidateEffect(float InDeltaTime)
{
	if (fw::EffectPack* EffectPack = GfFieldManager::GetEffectPack())
	{
		fw::EffectManager& EffectManager = fw::EffectManager::Get();

		BinEffectData = EffectManager.SearchBinData(GetBinData().EffectName, EffectPack);

		if (BinEffectData)
		{
			bCamAxis = EffectManager.IsCamAxis(BinEffectData);
			UpdateFunc = &gmk::ObjEffect::SeqUpdate;
		}
	}
}

void gmk::ObjEffect::SeqUpdate(float InDeltaTime)
{
	if (CanPopEffect())
	{
		CreateEffect();
	}

	if (CanDepopEffect())
	{
		DisposeEffect(true);
	}
}

void gmk::ObjEffect::GetLocatorPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation) const
{
	OutPosition = GetPosition();
	OutRotation = GetRotation();

	int32 LocatorIndex = GetBinData().LocatorIndex;

	if (LocatorIndex >= 0)
	{
		if (gmk::IObjList* LocatorList = GetSet()->GetList(gmk::Type_EffectLocator))
		{
			if (LocatorList->IsValid())
			{
				gmk::Obj* Locator = LocatorList->GetObj(LocatorIndex);

				OutPosition = Locator->GetPosition();
				OutRotation = Locator->GetRotation();
			}
		}
	}
}

bool gmk::ObjEffect::CanPopEffect() const
{
	if (EffectHandle)
	{
		return false;
	}

	return CondFlags.Test(gmk::EffectCondFlag_PopCommon) and CondFlags.Test(gmk::EffectCondFlag_PopDist);
}

bool gmk::ObjEffect::CanDepopEffect() const
{
	if (not EffectHandle)
	{
		return false;
	}

	return not CondFlags.Test(gmk::EffectCondFlag_PopCommon) or CondFlags.Test(gmk::EffectCondFlag_DepopDist);
}

bool gmk::ObjEffect::IsPopCommonCondMatched() const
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

	if (not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (not gmk::Util::CheckWeatherCond(PopWeather))
	{
		return false;
	}

	if (not gmk::Util::CheckInOutCond(PopInOut))
	{
		return false;
	}

	if (gmk::Util::IsValidCloudCond(PopCloud) and not gmk::Util::CheckCloudCond(PopCloud))
	{
		return false;
	}

	return true;
}

bool gmk::ObjEffect::IsPopDistCondMatched(const mm::Vec3& InPosition) const
{
	if (IsAreaShape() and not IsInsideShape(InPosition, 0.0f))
	{
		return false;
	}

	return true;
}

bool gmk::ObjEffect::IsDepopDistCondMatched(const mm::Vec3& InPosition) const
{
	if (IsAreaShape() and not IsInsideShape(InPosition, GetBinData().DepopDist))
	{
		return true;
	}

	return false;
}
