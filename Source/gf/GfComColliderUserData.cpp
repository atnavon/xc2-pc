#include "GfComColliderUserData.h"

GfComColliderUserData::GfComColliderUserData(GfComCollider* InColliderComponent)
	: ColliderComponent(InColliderComponent)
{
}

GfComCollider* GfComColliderUserData::GetCollider() const
{
	return ColliderComponent;
}
