#include "GfObjSetupBlade.h"

#include "GfGameUtil.h"

GfObjSetupBlade::GfObjSetupBlade(const GfObjParamsBlade& InParams)
	: GfObjSetup(GfObjType_Blade, InParams)
{
	BladeSlot = InParams.BladeSlot;
	bCondModel = GfGameUtil::IsCondBladeModel(InParams.Id);
	Params = InParams;
}

GfObjSetupBlade::~GfObjSetupBlade()
{
}
