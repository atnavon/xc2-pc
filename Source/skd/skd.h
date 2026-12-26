#pragma once

#include "mm/mm.h"
#include "anm/anm.h"

MM_NAMESPACE(skd)

constexpr inline uint32 FRAME_RATE = 30;

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(skd)
enum ResCollisionType : uint32;
enum ResHingeConstraintFlags : uint32;
enum ResNodeFlags : uint16;
enum ResStickConstraintFlags : uint32;
struct CollisionArray;
struct CollisionCapsule;
struct CollisionPlane;
struct CollisionSphere;
struct Node;
struct ResCollision;
struct ResCollisionArray;
struct ResCollisionCapsule;
struct ResCollisionPlane;
struct ResCollisionSphere;
struct ResConstraint;
struct ResHingeConstraint;
struct ResNode;
struct ResNodeCollision;
struct ResSolver;
struct ResSolverArray;
struct ResSpringConstraint;
struct ResStickConstraint;
class CollisionObject;
class Dynamics;
class Factory;
class IForceInterface;
class ResDynamics;
class Solver;
MM_NAMESPACE_END()
// FWDECL_END
