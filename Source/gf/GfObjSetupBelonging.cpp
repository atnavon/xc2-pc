#include "GfObjSetupBelonging.h"

GfObjSetupBelonging::GfObjSetupBelonging(const GfObjParamsBelonging& InParams)
	: GfObjSetup(GfObjType_Belonging, InParams)
{
	MountIndex = InParams.Append.GetMountIndex();
	Alpha = InParams.bDisp ? 1.0f : 0.0f;
}

GfObjSetupBelonging::~GfObjSetupBelonging()
{
}
