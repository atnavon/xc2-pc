#include "GfObjSetupExtra.h"

#include "GfAppend.h"

GfObjSetupExtra::GfObjSetupExtra(const GfObjParamsExtra& InParams)
	: GfObjSetup(GfObjType_Extra, InParams)
{
	MountIndex = InParams.Append.GetMountIndex();
}

GfObjSetupExtra::~GfObjSetupExtra()
{
}
