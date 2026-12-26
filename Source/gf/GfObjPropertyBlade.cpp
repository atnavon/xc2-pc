#include "GfObjPropertyBlade.h"

GfObjPropertyBlade::GfObjPropertyBlade(GfObjHandle InObjHandle)
	: GfObjProperty(InObjHandle)
{
	Character = &CharacterStorage;
	Pc = &PcStorage;
}

GfObjPropertyBlade::~GfObjPropertyBlade()
{
}
