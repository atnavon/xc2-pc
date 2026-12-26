#pragma once

#include "gmk.h"

#include "Obj.h"

#include "mm/Function.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gmk)

static constexpr uint32 SALVAGE_COLLECT_MAX = 3;
static constexpr uint32 SALVAGE_TREASURE_MAX = 3;
static constexpr uint32 SALVAGE_ENEMY_MAX = 3;

struct SalvageRaffleParams
{
	uint32 SalvageTableId = 0;
	uint32 Skill = 0;
	uint32 Score = 0;
};

struct SalvageRaffleResultCollect
{
	uint32 ItemSetId = 0;
};

struct SalvageRaffleResultTreasure
{
	uint32 ItemSetId = 0;
};

struct SalvageRaffleResultEnemy
{
	uint32 EnemySetId = 0;
	uint16 ArrangeId = 0;
	uint8 Level = 0;
};

struct SalvageRaffleResult
{
	uint8 CollectBitmap = 0;
	uint8 TreasureBitmap = 0;
	uint8 EnemyBitmap = 0;
	gmk::SalvageRaffleResultCollect CollectInfos[gmk::SALVAGE_COLLECT_MAX];
	gmk::SalvageRaffleResultTreasure TreasureInfos[gmk::SALVAGE_TREASURE_MAX];
	gmk::SalvageRaffleResultEnemy EnemyInfos[gmk::SALVAGE_ENEMY_MAX];
};

class ObjSalvage : public gmk::Obj
{
public:
	GMK_CHILD(gmk::Type_Salvage, gmk::bin::ObjSalvage)
	MM_RTTI_CHILD(gmk::ObjSalvage, gmk::Obj);

	ObjSalvage();
	virtual ~ObjSalvage() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual void SetDisp(bool bInDisp) override;
	virtual void ApplyDisp() override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj();
	void DisposeGameObj();
	void CreateRaffle(const gmk::SalvageRaffleParams& InParams);
	void DisposeRaffle(bool bInFadeOut);
	void DisposeCollect();
	void DisposeTreasures(bool bInFadeOut);
	void DisposeEnemies(bool bInFadeOut);
	void PopByRaffleResult();
	void ForceDepopTreasure();
	void SeqUpdateSalvageLocators(float InDeltaTime);
	void SeqUpdatePopDepop(float InDeltaTime);
	bool IsPopCondMatchedExceptDist() const;
	bool IsTreasureExist() const;
	uint32 GetFormPcCount() const;
	uint32 GetLocatorCount() const;
	gmk::ObjFormPc* GetFormPc(uint32 InIndex) const;
	gmk::ObjSalvageLocator* GetOriginLocator() const;
	gmk::ObjSalvageLocator* GetTreasureLocator(uint32 InIndex) const;
	gmk::ObjSalvageLocator* GetLocator(uint32 InIndex) const;
	gmk::SalvageSet* GetSalvageSet() const;
	uint16 GetConditionId() const;
	const gmk::SalvageRaffleResult& GetRaffleResult() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::DistCond PopDistance;
	gmk::DistCond EnemyDepopDistance;
	bool bDisp = true;
	bool bRaffleCreate = false;
	bool bRafflePop = false;
	bool bForceDepopTreasure = false;
	gmk::ObjSalvageLocator* OriginLocator = nullptr;
	gmk::SalvageRaffleResult RaffleResult;
	mm::InlineVector<gmk::ObjSalvageLocator*, gmk::SALVAGE_COLLECT_MAX> CollectLocators;
	mm::InlineVector<gmk::ObjSalvageLocator*, gmk::SALVAGE_TREASURE_MAX> TreasureLocators;
	mm::InlineVector<gmk::ObjSalvageLocator*, gmk::SALVAGE_ENEMY_MAX> EnemyLocators;
	mm::MemberFunction<void(gmk::ObjSalvage::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
