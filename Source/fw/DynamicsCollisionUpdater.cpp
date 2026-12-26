#include "DynamicsCollisionUpdater.h"

#include "skd/CollisionObject.h"

fw::DynamicsCollisionUpdater::DynamicsCollisionUpdater()
{
}

fw::DynamicsCollisionUpdater::~DynamicsCollisionUpdater()
{
	Unbind();
}

void fw::DynamicsCollisionUpdater::IDynamicsCollisionUpdater_Update()
{
	CollisionObj->Update();
}

void fw::DynamicsCollisionUpdater::Bind(skd::CollisionObject* InCollisionObj)
{
	Unbind();

	CollisionObj = InCollisionObj;
	CollisionObj->AddRef();
}

void fw::DynamicsCollisionUpdater::Unbind()
{
	mm::SafeRelease(CollisionObj);
}

bool fw::DynamicsCollisionUpdater::IsBound() const
{
	return CollisionObj;
}
