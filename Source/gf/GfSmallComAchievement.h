#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfSmallComAchievement : public GfSmallCom
{
public:
	static void AddTotalCount(uint32 InStatsId, int32 InCount);
	static void Create(uint32 InStatsId, int32 InCount, uint32 InBladeId = 0);
	static void CreateTotal(uint32 InStatsId, int32 InCount, uint32 BladeId = 0);
	static void CreatePartyBlade(uint32 InStatsId, int32 InCount);
	static void CreatePartyBladeAll(uint32 InStatsId, int32 InCount);
	static void CreateCurrentBlade(GfObjHandle InDriverObjHandle, uint32 InStatsId, int32 InCount);
	static void CreateBladeArts(GfObjHandle InDriverObjHandle, uint32 InArtsId);
	static void CreateBladeArtsSp(GfObjHandle InDriverObjHandle, uint32 InArtsId);
	static void CreateBladeSupportArts(GfObjHandle InDriverObjHandle);
	static void CreateKizuna(GfObjHandle InDriverObjHandle);
	static void CreateKizunaTalk();
	static void CreateBattle();
	static void CreateKillEnemy(GfObjHandle InDriverObjHandle);
	static void CreateFightCombo();
	static void CreateFightComboFinish();
	static void CreateElementalCombo(GfObjHandle InDriverObjHandle);
	static void CreateElementalComboFinish(GfObjHandle InDriverObjHandle);
	static void CreateDriverCombo2(GfObjHandle InDriverObjHandle);
	static void CreateDriverCombo4(GfObjHandle InDriverObjHandle);
	static void CreateBladeCombo2();
	static void CreateBladeCombo3();
	static void CreateFusionCombo();
	static void CreateChainAttack(GfObjHandle InDriverObjHandle);
	static void CreateButtonChallenge();
	static void CreateHelp(GfObjHandle InDriverObjHandle);
	static void CreatePotion();
	static void CreateAvoid(GfObjHandle InDriverObjHandle);
	static void CreateGuard(GfObjHandle InDriverObjHandle);
	static void CreateBladeChange(GfObjHandle InBladeObjHandle);
	static void CreateRecover(GfObjHandle InDriverObjHandle, uint32 InDamage);
	static void CreateDamageMax(GfObjHandle InObjHandle, uint32 InDamage);
	static void CreateDamageAdd(GfObjHandle InObjHandle, uint32 InDamage);
	static void CreateDamageGet(GfObjHandle InDriverObjHandle, uint32 InDamage);
	static void CreateCriticalHit(GfObjHandle InDriverObjHandle);
	static void CreateCriticalGet(GfObjHandle InDriverObjHandle);
	static void CreateBackAttack(GfObjHandle InDriverObjHandle);
	static void CreateOverKill();
	static void CreateBladeCreate();
	static void CreateCrystal();
	static void CreateEtherCube(uint32 InCount);
	static void CreateBattleChallengeClear();
	static void CreateBattleChallengeClearStage(uint32 InChallengeId);
	static void CreateTiger(uint32 InStatsId);

	explicit GfSmallComAchievement(uint32 InStatsId, int32 InCount, uint32 InBladeId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	static inline uint32 SalvageShopCount = 0;

	uint32 StatsId = 0;
	int32 Count = 0;
	GfBladeIdList BladeIds;
};

MM_NAMESPACE_END()
