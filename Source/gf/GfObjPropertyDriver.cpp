#include "GfObjPropertyDriver.h"

GfObjPropertyDriver::GfObjPropertyDriver(GfObjHandle InObjHandle)
	: GfObjProperty(InObjHandle)
{
	Character = &CharacterStorage;
	Pc = &PcStorage;
}

GfObjPropertyDriver::~GfObjPropertyDriver()
{
}
