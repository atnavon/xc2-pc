#include "GfObjSetupDriver.h"

GfObjSetupDriver::GfObjSetupDriver(const GfObjParamsDriver& InParams)
	: GfObjSetup(GfObjType_Driver, InParams)
{
	Params = InParams;
}

GfObjSetupDriver::~GfObjSetupDriver()
{
}
