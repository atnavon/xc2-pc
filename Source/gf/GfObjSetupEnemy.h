#pragma once

#include "gf.h"

#include "GfObjSetup.h"

MM_NAMESPACE(gf)

struct GfObjParamsEnemy : GfObjParams
{
	GfAssetSetupEnemy* AssetSetup = nullptr;
	uint32 BladeId = 0;
	uint32 ParamId = 0;
	uint32 ArrangeId = 0;
	uint32 ActMoveId = 0;
	uint32 ResourceId = 0;
	uint16 Level = 1;
	uint8 LevelRev = 0;
	uint8 Size = 0;
	GfObjMountSlot WeaponMountSlot = GfObjMountSlot_Weapon;

	GfObjParamsEnemy()
	{
		Type = GfObjType_Enemy;
		Layer = GfObjLayer_Game1;
		bModelCameraFade = true;
	}
};

class GfObjSetupEnemy : public GfObjSetup
{
public:
	MM_RTTI_CHILD(GfObjSetupEnemy, GfObjSetup);

	explicit GfObjSetupEnemy(const GfObjParamsEnemy& InParams);
	virtual ~GfObjSetupEnemy() override;
	void SetPopAction(GfEnemyPopAction InPopAction);

	uint32 ArrangeId = 0;
	uint32 ParamId = 0;
	uint32 BladeId = 0;
	uint32 ActMoveId = 0;
	const char* AsmState = "S_idle";
	bool bMotionRandomStart = false;
	bool bSnapToGround = false;
	bool bSummon = false;
	bool bChangeBattleAfterIdle = false;
	uint32 SavedHp = 0;
	float BattleDelay = 0.0f;
	GfEnemyData* EnemyData = nullptr;
	GfBladeData* BladeData = nullptr;
};

MM_NAMESPACE_END()
