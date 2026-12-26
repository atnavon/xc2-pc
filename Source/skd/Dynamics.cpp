#include "Dynamics.h"

#include "CollisionObject.h"
#include "ResDynamics.h"
#include "Solver.h"

#include "anm/Pose.h"
#include "anm/Transform.h"

skd::Dynamics::Dynamics(const skd::ResSolverArray* InResSolverArray, skd::CollisionObject* InCollisionObject, anm::Pose* InPose, skd::IForceInterface* InForceInterface, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	ResSolverArray = InResSolverArray;

	Solvers.Initialize(InMemHandle);

	Pose = InPose;
	Pose->AddRef();

	CollisionObject = InCollisionObject;
	CollisionObject->AddRef();

	ForceInterface = InForceInterface;

	CreateSolvers();
}

skd::Dynamics::~Dynamics()
{
	mm::Release(Pose);
	mm::Release(CollisionObject);

	DestroySolvers();
}

void skd::Dynamics::Update(float InDeltaTime)
{
	if (InDeltaTime < FLT_EPSILON)
	{
		return;
	}

	for (skd::Solver* Solver : Solvers)
	{
		Solver->Solve(InDeltaTime, CollisionObject, ForceInterface, Pose, CollisionIterCount);
	}
}

void skd::Dynamics::Reset()
{
	for (skd::Solver* Solver : Solvers)
	{
		Solver->Initialize(Pose);
	}
}

void skd::Dynamics::NotifyMovement(float InDeltaTime, const mm::Vec3& InNewTranslation, const mm::Quat& InNewRotation, const mm::Vec3& InPrevTranslation, const mm::Quat& InPrevRotation)
{
	anm::Transform NewTransform(InNewTranslation, mm::Quat::Canonicalize(InNewRotation), mm::Vec3::One);
	anm::Transform PrevTransform(InPrevTranslation, mm::Quat::Canonicalize(InPrevRotation), mm::Vec3::One);
	anm::Transform MovementTransform = anm::Transform::Mul(anm::Transform::Invert(NewTransform), PrevTransform);

	float DeltaFrame = InDeltaTime * skd::FRAME_RATE;

	if (MovementDistanceLimit > 0.0f)
	{
		float DistanceLimit = MovementDistanceLimit * DeltaFrame;
		float Distance = mm::Vec3::Length(MovementTransform.Position);

		if (Distance > DistanceLimit)
		{
			MovementTransform.Position *= DistanceLimit / Distance;
		}
	}

	if (MovementAngleLimit > 0.0f)
	{
		float AngleLimit = MovementAngleLimit * DeltaFrame;
		float Angle = mm::Vec3::Angle(mm::Vec3::UnitZ, anm::Transform::TransformDir(MovementTransform, mm::Vec3::UnitZ));

		if (Angle > AngleLimit)
		{
			MovementTransform.Rotation = mm::Quat::Nlerp(mm::Quat::Identity, MovementTransform.Rotation, AngleLimit / Angle);
		}
	}

	for (skd::Solver* Solver : Solvers)
	{
		Solver->NotifyMovement(MovementTransform);
	}
}

void skd::Dynamics::CreateSolvers()
{
	Solvers.Resize(ResSolverArray->Solvers.GetSize());

	for (uint32 i = 0; i < Solvers.GetSize(); ++i)
	{
		Solvers[i] = mm::New<skd::Solver>(MM_TAG_ALLOC(MemHandle), &ResSolverArray->Solvers[i], i, MemHandle);
		Solvers[i]->Initialize(Pose);
	}
}

void skd::Dynamics::DestroySolvers()
{
	for (skd::Solver* Solver : Solvers)
	{
		mm::Delete(MemHandle, Solver);
	}

	Solvers.Clear();
}

void skd::Dynamics::SetBlendWeight(float InWeight)
{
	for (skd::Solver* Solver : Solvers)
	{
		Solver->SetBlendWeight(InWeight);
	}
}

void skd::Dynamics::SetCollisionIterCount(uint32 InIterCount)
{
	CollisionIterCount = InIterCount;
}

void skd::Dynamics::SetMovementDistanceLimit(float InLimit)
{
	MovementDistanceLimit = InLimit;
}

void skd::Dynamics::SetMovementAngleLimit(float InLimit)
{
	MovementAngleLimit = InLimit;
}

anm::Pose* skd::Dynamics::GetPose()
{
	return Pose;
}
