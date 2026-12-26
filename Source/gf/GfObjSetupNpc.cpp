#include "GfObjSetupNpc.h"

GfObjSetupNpc::GfObjSetupNpc(const GfObjParamsNpc& InParams)
	: GfObjSetup(GfObjType_Npc, InParams)
{
	Name = InParams.Name;
}

GfObjSetupNpc::~GfObjSetupNpc()
{
}
