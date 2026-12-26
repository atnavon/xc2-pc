#include "ObjRoutedFootPrint.h"

#include "Binary.h"
#include "IObjList.h"
#include "ObjRoutedFootPrintPoint.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"

#include "gf/GfFieldManager.h"

#include "mm/InlineString.h"

gmk::ObjRoutedFootPrint::ObjRoutedFootPrint()
{
}

gmk::ObjRoutedFootPrint::~ObjRoutedFootPrint()
{
	gmk::ObjRoutedFootPrint::Dispose();
}

void gmk::ObjRoutedFootPrint::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);

	const char* EffectName = Sheet->GetStringCheck("FootEffect", InParams.Id);

	if (not mm::String::IsEmpty(EffectName))
	{
		if (fw::EffectPack* EffectPack = GfFieldManager::GetEffectPack())
		{
			mm::Str32 EffectName2 = EffectName;

			EffectName2[EffectName2.GetLength() - 1]++;

			EffectData[0] = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
			EffectData[1] = fw::EffectManager::Get().SearchBinData(EffectName2, EffectPack);
		}
	}
}

void gmk::ObjRoutedFootPrint::Dispose()
{
	EffectData[0] = nullptr;
	EffectData[1] = nullptr;

	gmk::Obj::Dispose();
}

void gmk::ObjRoutedFootPrint::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bool bPop = IsPopCondMatched();
	uint32 PointCount = GetPointCount();

	for (uint32 i = 0; i < PointCount; ++i)
	{
		gmk::ObjRoutedFootPrintPoint* Point = GetPoint(i);

		if (not Point or not Point->IsValid())
		{
			continue;
		}

		void* PointEffectData = EffectData[i % 2];

		if (not PointEffectData)
		{
			continue;
		}

		if (bPop)
		{
			Point->UpdateEffect(PointEffectData);
		}
		else
		{
			Point->DisposeEffect();
		}
	}
}

bool gmk::ObjRoutedFootPrint::IsPopCondMatched() const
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

	return true;
}

gmk::IObjList* gmk::ObjRoutedFootPrint::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_RoutedFootPrintPoint);
}

gmk::ObjRoutedFootPrintPoint* gmk::ObjRoutedFootPrint::GetPoint(uint32 InIndex) const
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

	return PointList->GetObj(ObjIndex)->As<gmk::ObjRoutedFootPrintPoint>();
}

uint32 gmk::ObjRoutedFootPrint::GetPointCount() const
{
	const gmk::bin::ObjRoutedFootPrint& BinData = GetBinData();

	return BinData.PointIndexEnd - BinData.PointIndexStart;
}

bool gmk::ObjRoutedFootPrint::GetPointPos(mm::Vec3& OutPos, uint32 InIndex) const
{
	gmk::ObjRoutedFootPrintPoint* Point = GetPoint(InIndex);

	if (not Point)
	{
		return false;
	}

	if (not Point->IsValid())
	{
		return false;
	}

	OutPos = Point->GetBinData().Position;

	return true;
}
