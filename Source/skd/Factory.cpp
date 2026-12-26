#include "Factory.h"

#include "CollisionObject.h"
#include "Dynamics.h"

skd::Dynamics* skd::Factory::CreateDynamics(const skd::ResSolverArray* InResSolverArray, skd::CollisionObject* InCollisionObject, anm::Pose* InPose, skd::IForceInterface* InForceInterface, mm::MemHandle InMemHandle)
{
	if (not InResSolverArray)
	{
		return nullptr;
	}

	skd::Dynamics* Dynamics = mm::New<skd::Dynamics>(MM_TAG_ALLOC(InMemHandle), InResSolverArray, InCollisionObject, InPose, InForceInterface, InMemHandle);

	Dynamics->AddRef();

	return Dynamics;
}

skd::CollisionObject* skd::Factory::CreateCollisionObject(const skd::ResCollisionArray* InResCollisionArray, anm::Pose* InPose, mm::MemHandle InMemHandle)
{
	if (not InResCollisionArray)
	{
		return nullptr;
	}

	skd::CollisionObject* CollisionObject = mm::New<skd::CollisionObject>(MM_TAG_ALLOC(InMemHandle), InResCollisionArray, InPose, InMemHandle);

	CollisionObject->AddRef();

	return CollisionObject;
}
