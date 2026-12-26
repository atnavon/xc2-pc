#include "ComponentObj.h"

#include "UpdatableObj.h"

fw::ComponentObj::ComponentObj()
{
}

fw::ComponentObj::~ComponentObj()
{
}

uint8 fw::ComponentObj::GetLayerIndex() const
{
	return Obj->GetLayerIndex();
}
