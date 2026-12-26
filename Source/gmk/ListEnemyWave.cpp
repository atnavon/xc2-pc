#include "ListEnemyWave.h"

#include "Set.h"

#include "gf/GfBdat_RSC_GmkSetList.h"
#include "gf/GfGameManager.h"

gmk::ListEnemyWave::ListEnemyWave(uint32 InFrameUpdateCount)
	: ObjList(InFrameUpdateCount)

{
}

gmk::ListEnemyWave::~ListEnemyWave()
{
}

void gmk::ListEnemyWave::Dispose()
{
	if (Params.Set and Params.Set->CanCreateGameObj())
	{
		GfGameManager::SetStopMainMenuOpenForGmk(false);
	}

	ObjList::Dispose();
}
