#include "GfObjSetupMob.h"

#include "GfDataMob.h"

GfObjSetupMob::GfObjSetupMob(const GfObjParamsMob& InParams)
	: GfObjSetup(GfObjType_Mob, InParams)
{
	if (Id)
	{
		Race = GfDataMob::GetRace(Id);
	}
}

GfObjSetupMob::~GfObjSetupMob()
{
}
