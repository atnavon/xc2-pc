#pragma once

#include "skd.h"

MM_NAMESPACE(skd)

class Factory : public mm::NoInstance
{
public:
	static skd::Dynamics* CreateDynamics(const skd::ResSolverArray* InResSolverArray, skd::CollisionObject* InCollisionObject, anm::Pose* InPose, skd::IForceInterface* InForceInterface, mm::MemHandle InMemHandle);
	static skd::CollisionObject* CreateCollisionObject(const skd::ResCollisionArray* InResCollisionArray, anm::Pose* InPose, mm::MemHandle InMemHandle);
};

MM_NAMESPACE_END()
