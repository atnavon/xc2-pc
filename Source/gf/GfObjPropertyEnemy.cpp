#include "GfObjPropertyEnemy.h"

GfObjPropertyEnemy::GfObjPropertyEnemy(GfObjHandle InObjHandle)
	: GfObjProperty(InObjHandle)
{
	Character = &CharacterStorage;
}

GfObjPropertyEnemy::~GfObjPropertyEnemy()
{
}
