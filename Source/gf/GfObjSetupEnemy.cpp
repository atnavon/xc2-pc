#include "GfObjSetupEnemy.h"

#include "GfDataBlade.h"
#include "GfDataEnemy.h"
#include "GfEnemyCommon.h"
#include "GfObjUtil.h"
#include "GfSaveData.h"

GfObjSetupEnemy::GfObjSetupEnemy(const GfObjParamsEnemy& InParams)
	: GfObjSetup(GfObjType_Enemy, InParams)
{
	BladeId = InParams.BladeId;

	if (BladeId)
	{
		BladeData = mm::New<GfBladeData>(MM_TAG_ALLOC(GfMem_Program));

		GfDataBlade::SetupBladeData(*BladeData, BladeId, false);
	}

	ParamId = InParams.ParamId;
	ArrangeId = InParams.ArrangeId;

	if (not ArrangeId)
	{
		ArrangeId = 1;
	}

	if (InParams.ActMoveId)
	{
		ActMoveId = InParams.ActMoveId;
	}

	EnemyData = mm::New<GfEnemyData>(MM_TAG_ALLOC(GfMem_Program));

	GfDataEnemy::SetupEnemyData(*EnemyData, ArrangeId, InParams.Level);

	if (GfObjSetupEnemy* MasterObjSetup = GfObjUtil::GetSetupEnemy(InParams.MasterObjHandle))
	{
		if (EnemyData->BladeAttribute)
		{
			MasterObjSetup->EnemyData->BladeAttribute = EnemyData->BladeAttribute;
		}
	}
}

GfObjSetupEnemy::~GfObjSetupEnemy()
{
	mm::Delete(GfMem_Program, BladeData);
	mm::Delete(GfMem_Program, EnemyData);
}

void GfObjSetupEnemy::SetPopAction(GfEnemyPopAction InPopAction)
{
	switch (InPopAction)
	{
		case GfEnemyPopAction_SpecialA:
			AsmState = "S_specialA_01";
			break;
		case GfEnemyPopAction_SpecialB:
			AsmState = "S_specialB_01";
			break;
		case GfEnemyPopAction_IdleSpawnBelow:
		case GfEnemyPopAction_SpawnBelow:
			AsmState = "S_specialC_00";
			break;
		case GfEnemyPopAction_IdleSpawnAbove:
		case GfEnemyPopAction_SpawnAbove:
			AsmState = "S_specialD_00";
			break;
		case GfEnemyPopAction_Default:
			AsmState = "S_idle";
			break;
	}

	bMotionRandomStart = mm::OneOf(InPopAction, GfEnemyPopAction_Default, GfEnemyPopAction_SpecialA, GfEnemyPopAction_SpecialB);
}
