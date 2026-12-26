#include "GfObjSetupMap.h"

GfObjSetupMap::GfObjSetupMap(const GfObjParamsMap& InParams)
	: GfObjSetup(GfObjType_Map, InParams)
{
	if (InParams.bMap)
	{
		MapId = InParams.Id;
	}
	else
	{
		MapJumpId = InParams.Id;
	}

	bGameMap = true;
}

GfObjSetupMap::~GfObjSetupMap()
{
}
