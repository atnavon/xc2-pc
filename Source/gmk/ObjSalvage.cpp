#include "ObjSalvage.h"

#include "Binary.h"
#include "ListSalvage.h"
#include "ObjFormPc.h"
#include "ObjSalvageLocator.h"
#include "SalvageSet.h"
#include "Util.h"

#include "gf/GfBdat_FLD_SalvageConfig.h"
#include "gf/GfBdat_FLD_SalvageEnemySet.h"
#include "gf/GfBdat_FLD_SalvageTable.h"
#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfDataFlags.h"
#include "gf/GfFlags.h"
#include "gf/GfGameSalvage.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"

gmk::ObjSalvage::ObjSalvage()
{
}

gmk::ObjSalvage::~ObjSalvage()
{
	gmk::ObjSalvage::Dispose();
}

void gmk::ObjSalvage::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	float PopRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_ActionDistance);
	float EnemyPopRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_SalvageEnemyDistance);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius);
	gmk::Util::InitDistCond(EnemyDepopDistance, EnemyPopRadius);

	UpdateFunc = &gmk::ObjSalvage::SeqUpdateSalvageLocators;
}

void gmk::ObjSalvage::Dispose()
{
	UpdateFunc = nullptr;

	DisposeRaffle(false);

	EnemyLocators.Clear();
	TreasureLocators.Clear();
	CollectLocators.Clear();
	OriginLocator = nullptr;

	DisposeGameObj();

	gmk::Obj::Dispose();
}

void gmk::ObjSalvage::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (bForceDepopTreasure)
	{
		bForceDepopTreasure = false;

		DisposeTreasures(true);
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjSalvage::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		bool bEnemyAlive = false;

		for (gmk::ObjSalvageLocator* EnemyLocator : EnemyLocators)
		{
			if (EnemyLocator->IsValid() and not EnemyLocator->IsEnemyDead())
			{
				bEnemyAlive = true;

				break;
			}
		}

		if (bEnemyAlive)
		{
			DisposeTreasures(true);
		}

		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjSalvage::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	GfDataFlags::Set(GfFlag1_Salvage, Params.Id, true);
}

void gmk::ObjSalvage::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjSalvage::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
}

uint32 gmk::ObjSalvage::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjSalvage::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjSalvage::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkCollection(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
	gmk::Util::SetGameObjAccess(GameObjHandle, true);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
}

void gmk::ObjSalvage::DisposeGameObj()
{
	if (GameObjHandle)
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjSalvage::CreateRaffle(const gmk::SalvageRaffleParams& InParams)
{
	DisposeRaffle(false);

	float CollectMultipleFactor = FLD_SalvageConfig_Value(GfGameSalvageConfigId_CollectMultipleFactor) / 100.0f;
	float CollectSkillFactor = InParams.Skill * (FLD_SalvageConfig_Value(GfGameSalvageConfigId_CollectSkillFactor) / 100.0f);
	float CollectScoreFactor = InParams.Score * (FLD_SalvageConfig_Value(GfGameSalvageConfigId_CollectScoreFactor) / 100.0f);
	float CollectBaseFactor = 1.0f;
	float CollectFactor = 1.0f;
	uint32 CollectMax = CollectLocators.GetSize();

	for (uint32 i = 0; i < CollectMax; ++i)
	{
		if ((((CollectBaseFactor + CollectScoreFactor) * CollectFactor) + CollectSkillFactor) < mm::ThreadRand::Float())
		{
			break;
		}

		uint32 CollectIndex = mm::Algo::BallotInt(0, FLD_SalvageTable_ColleTablePercent_COUNT - 1, [&InParams](uint32 InIndex)
		{
			return FLD_SalvageTable_ColleTablePercent(InParams.SalvageTableId, InIndex);
		});

		if (uint32 ItemSetId = FLD_SalvageTable_ColleTable(InParams.SalvageTableId, CollectIndex))
		{
			mm::Bit::Set(RaffleResult.CollectBitmap, i);

			RaffleResult.CollectInfos[i].ItemSetId = ItemSetId;
		}
		else
		{
			mm::Bit::Clear(RaffleResult.CollectBitmap, i);

			RaffleResult.CollectInfos[i].ItemSetId = 0;
		}

		CollectFactor *= CollectMultipleFactor;
	}

	float TreasureMultipleFactor = FLD_SalvageConfig_Value(GfGameSalvageConfigId_TreasureMultipleFactor) / 100.0f;
	float TreasureSkillFactor = InParams.Skill * (FLD_SalvageConfig_Value(GfGameSalvageConfigId_TreasureSkillFactor) / 100.0f);
	float TreasureScoreFactor = InParams.Score * (FLD_SalvageConfig_Value(GfGameSalvageConfigId_TreasureScoreFactor) / 100.0f);
	float TreasureBaseFactor = FLD_SalvageTable_TresureBoxHit(InParams.SalvageTableId) / 10000.0f;
	float TreasureFactor = 1.0f;
	uint32 TreasureMax = TreasureLocators.GetSize();

	for (uint32 i = 0; i < TreasureMax; ++i)
	{
		if ((((TreasureBaseFactor + TreasureScoreFactor) * TreasureFactor) + TreasureSkillFactor) < mm::ThreadRand::Float())
		{
			break;
		}

		uint32 TreasureIndex = mm::Algo::BallotInt(0, FLD_SalvageTable_TresureTablePercent_COUNT - 1, [&InParams](uint32 InIndex)
		{
			return FLD_SalvageTable_TresureTablePercent(InParams.SalvageTableId, InIndex);
		});

		if (uint32 ItemSetId = FLD_SalvageTable_TresureTable(InParams.SalvageTableId, TreasureIndex))
		{
			mm::Bit::Set(RaffleResult.TreasureBitmap, i);

			RaffleResult.TreasureInfos[i].ItemSetId = ItemSetId;
		}
		else
		{
			mm::Bit::Clear(RaffleResult.TreasureBitmap, i);

			RaffleResult.TreasureInfos[i].ItemSetId = 0;
		}

		TreasureFactor *= TreasureMultipleFactor;
	}

	float EnemyMultipleFactor = FLD_SalvageConfig_Value(GfGameSalvageConfigId_EnemyMultipleFactor) / 100.0f;
	float EnemySkillFactor = InParams.Skill * (FLD_SalvageConfig_Value(GfGameSalvageConfigId_EnemySkillFactor) / 100.0f);
	float EnemyScoreFactor = InParams.Score * (FLD_SalvageConfig_Value(GfGameSalvageConfigId_EnemyScoreFactor) / 100.0f);
	float EnemyBaseFactor = FLD_SalvageTable_EnemyPopHit(InParams.SalvageTableId) / 10000.0f;
	float EnemyCountFactor = 1.0f;
	float EnemyMax = mm::Math::Min(FLD_SalvageTable_EnemyLotteries(InParams.SalvageTableId), EnemyLocators.GetSize());

	for (uint32 i = 0; i < EnemyMax; ++i)
	{
		if ((((EnemyBaseFactor - EnemyScoreFactor) * EnemyCountFactor) - EnemySkillFactor) < mm::ThreadRand::Float())
		{
			break;
		}

		uint32 EnemyPopIndex = mm::Algo::BallotInt(0, FLD_SalvageTable_EnemyPopTablePercent_COUNT - 1, [&InParams](uint32 InIndex)
		{
			return FLD_SalvageTable_EnemyPopTablePercent(InParams.SalvageTableId, InIndex);
		});

		if (uint32 EnemySetId = FLD_SalvageTable_EnemyPopTable(InParams.SalvageTableId, EnemyPopIndex))
		{
			mm::Bit::Set(RaffleResult.EnemyBitmap, i);

			RaffleResult.EnemyInfos[i].EnemySetId = EnemySetId;

			uint32 EnemyIndex = mm::Algo::BallotInt(0, FLD_SalvageEnemySet_enePer_COUNT - 1, [EnemySetId](uint32 InIndex)
			{
				return FLD_SalvageEnemySet_enePer(EnemySetId, InIndex);
			});

			RaffleResult.EnemyInfos[i].ArrangeId = FLD_SalvageEnemySet_eneID(EnemySetId, EnemyIndex);
			RaffleResult.EnemyInfos[i].Level = FLD_SalvageEnemySet_eneLv(EnemySetId, EnemyIndex);
		}
		else
		{
			mm::Bit::Clear(RaffleResult.EnemyBitmap, i);

			RaffleResult.EnemyInfos[i].EnemySetId = 0;
		}

		EnemyCountFactor *= EnemyMultipleFactor;
	}

	bRaffleCreate = true;
	bRafflePop = false;
}

void gmk::ObjSalvage::DisposeRaffle(bool bInFadeOut)
{
	if (not bRaffleCreate)
	{
		return;
	}

	RaffleResult = gmk::SalvageRaffleResult();
	bRaffleCreate = false;
	bRafflePop = false;

	if (gmk::SalvageSet* SalvageSet = GetSalvageSet())
	{
		if (SalvageSet->IsValid())
		{
			if (gmk::IObjList* LocatorList = SalvageSet->GetList(gmk::Type_SalvageLocator))
			{
				if (LocatorList->IsValid())
				{
					DisposeTreasures(bInFadeOut);
					DisposeCollect();
					DisposeEnemies(bInFadeOut);
				}
			}
		}
	}
}

void gmk::ObjSalvage::DisposeCollect()
{
	for (gmk::ObjSalvageLocator* TreasureLocator : TreasureLocators)
	{
		TreasureLocator->DisposeCollectDropItemEmitter();
	}
}

void gmk::ObjSalvage::DisposeTreasures(bool bInFadeOut)
{
	for (gmk::ObjSalvageLocator* TreasureLocator : TreasureLocators)
	{
		TreasureLocator->DisposeTreasureGameObj(bInFadeOut);
	}
}

void gmk::ObjSalvage::DisposeEnemies(bool bInFadeOut)
{
	for (gmk::ObjSalvageLocator* EnemyLocator : EnemyLocators)
	{
		EnemyLocator->DisposeEnemyGameObj(bInFadeOut);
	}
}

void gmk::ObjSalvage::PopByRaffleResult()
{
	for (uint32 i = 0; i < gmk::SALVAGE_COLLECT_MAX; ++i)
	{
		if (mm::Bit::Test(RaffleResult.CollectBitmap, i))
		{
			CollectLocators[i]->Pop(RaffleResult.CollectInfos[i].ItemSetId);
		}
	}

	for (uint32 i = 0; i < gmk::SALVAGE_TREASURE_MAX; ++i)
	{
		if (mm::Bit::Test(RaffleResult.TreasureBitmap, i))
		{
			TreasureLocators[i]->Pop(RaffleResult.TreasureInfos[i].ItemSetId);
		}
	}

	for (uint32 i = 0; i < gmk::SALVAGE_ENEMY_MAX; ++i)
	{
		if (mm::Bit::Test(RaffleResult.EnemyBitmap, i))
		{
			EnemyLocators[i]->Pop(RaffleResult.EnemyInfos[i].EnemySetId);
			EnemyLocators[i]->SetEnemyPopInfo(RaffleResult.EnemyInfos[i].ArrangeId, RaffleResult.EnemyInfos[i].Level);
		}
	}

	bRafflePop = true;
}

void gmk::ObjSalvage::ForceDepopTreasure()
{
	bForceDepopTreasure = true;
}

void gmk::ObjSalvage::SeqUpdateSalvageLocators(float InDeltaTime)
{
	uint32 SalvageLocatorCount = GetLocatorCount();

	if (SalvageLocatorCount)
	{
		if (not GetLocator(0))
		{
			return;
		}

		for (uint32 i = 0; i < SalvageLocatorCount; ++i)
		{
			gmk::ObjSalvageLocator* Locator = GetLocator(i);

			switch (Locator->GetLocatorType())
			{
				case gmk::bin::SalvageLocatorType_Collect:
				{
					if (not CollectLocators.IsFull())
					{
						CollectLocators.Add(Locator);
					}

					break;
				}
				case gmk::bin::SalvageLocatorType_TreasureBox:
				{
					if (not TreasureLocators.IsFull())
					{
						TreasureLocators.Add(Locator);
					}

					break;
				}
				case gmk::bin::SalvageLocatorType_Origin:
				{
					if (not OriginLocator)
					{
						OriginLocator = Locator;
					}

					break;
				}
				case gmk::bin::SalvageLocatorType_Enemy:
				{
					if (not EnemyLocators.IsFull())
					{
						EnemyLocators.Add(Locator);
					}

					break;
				}
			}
		}
	}

	UpdateFunc = &gmk::ObjSalvage::SeqUpdatePopDepop;
}

void gmk::ObjSalvage::SeqUpdatePopDepop(float InDeltaTime)
{
	if (IsPopCondMatchedExceptDist() and gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		if (not GameObjHandle)
		{
			CreateGameObj();
		}
	}
	else
	{
		if (GameObjHandle)
		{
			DisposeGameObj();
		}
	}

	if (bRafflePop)
	{
		for (uint32 i = 0; i < EnemyLocators.GetSize(); ++i)
		{
			if (mm::Bit::Test(RaffleResult.EnemyBitmap, i))
			{
				EnemyLocators[i]->Update(InDeltaTime);
			}
		}

		for (uint32 i = 0; i < CollectLocators.GetSize(); ++i)
		{
			if (mm::Bit::Test(RaffleResult.CollectBitmap, i))
			{
				CollectLocators[i]->Update(InDeltaTime);
			}
		}

		for (uint32 i = 0; i < TreasureLocators.GetSize(); ++i)
		{
			if (mm::Bit::Test(RaffleResult.TreasureBitmap, i))
			{
				TreasureLocators[i]->Update(InDeltaTime);
			}
		}

		if (not gmk::Util::IsBattle())
		{
			if (not gmk::Util::CheckDistCond(EnemyDepopDistance, GetPosition()))
			{
				DisposeEnemies(true);
			}
		}
	}
}

bool gmk::ObjSalvage::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjSalvage::IsTreasureExist() const
{
	for (gmk::ObjSalvageLocator* TreasureLocator : TreasureLocators)
	{
		if (TreasureLocator->IsTreasureExist())
		{
			return true;
		}
	}

	return false;
}

uint32 gmk::ObjSalvage::GetFormPcCount() const
{
	const gmk::bin::ObjSalvage& BinSalvage = GetBinData();

	return BinSalvage.FormPcIndexEnd - BinSalvage.FormPcIndexStart;
}

uint32 gmk::ObjSalvage::GetLocatorCount() const
{
	const gmk::bin::ObjSalvage& BinSalvage = GetBinData();

	return BinSalvage.LocatorIndexEnd - BinSalvage.LocatorIndexStart;
}

gmk::ObjFormPc* gmk::ObjSalvage::GetFormPc(uint32 InIndex) const
{
	if (gmk::IObjList* FormPcList = GetSalvageSet()->GetList(gmk::Type_FormPc))
	{
		uint32 Index = GetBinData().FormPcIndexStart + InIndex;

		if (Index < FormPcList->GetObjCount())
		{
			return FormPcList->GetObj(Index)->As<gmk::ObjFormPc>();
		}
	}

	return nullptr;
}

gmk::ObjSalvageLocator* gmk::ObjSalvage::GetOriginLocator() const
{
	return OriginLocator;
}

gmk::ObjSalvageLocator* gmk::ObjSalvage::GetTreasureLocator(uint32 InIndex) const
{
	return TreasureLocators[InIndex];
}

gmk::ObjSalvageLocator* gmk::ObjSalvage::GetLocator(uint32 InIndex) const
{
	if (gmk::IObjList* LocatorList = GetSalvageSet()->GetList(gmk::Type_SalvageLocator))
	{
		uint32 Index = GetBinData().LocatorIndexStart + InIndex;

		if (Index < LocatorList->GetObjCount())
		{
			return LocatorList->GetObj(Index)->As<gmk::ObjSalvageLocator>();
		}
	}

	return nullptr;
}

gmk::SalvageSet* gmk::ObjSalvage::GetSalvageSet() const
{
	return mm::BaseCast<gmk::ListSalvage>(GetList())->GetSalvageSet();
}

uint16 gmk::ObjSalvage::GetConditionId() const
{
	return PopCondition.ConditionId;
}

const gmk::SalvageRaffleResult& gmk::ObjSalvage::GetRaffleResult() const
{
	return RaffleResult;
}
