#include "GfComDynamics.h"

#include "GfComAsm.h"
#include "GfComModel.h"
#include "GfComWind.h"
#include "GfObj.h"

#include "anm/Pose.h"

#include "fw/DynamicsForceCalculator.h"
#include "fw/DynamicsManager.h"
#include "fw/WindForceCalculator.h"

#include "skd/CollisionObject.h"
#include "skd/Dynamics.h"
#include "skd/Factory.h"
#include "skd/ResDynamics.h"

GfComDynamics::GfComDynamics()
{
}

GfComDynamics::~GfComDynamics()
{
}

void GfComDynamics::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
	if (fw::DynamicsManager* DynamicsManager = fw::DynamicsManager::GetPtr())
	{
		if (Updater.IsBound())
		{
			DynamicsManager->RemoveUpdater(InPrevLayerIndex, &Updater);
			DynamicsManager->AddUpdater(InNewLayerIndex, &Updater);
		}

		if (CollisionUpdater.IsBound())
		{
			DynamicsManager->RemoveCollisionUpdater(InPrevLayerIndex, &CollisionUpdater);
			DynamicsManager->AddCollisionUpdater(InNewLayerIndex, &CollisionUpdater);
		}
	}
}

void GfComDynamics::Cleanup()
{
	if (fw::WindForceCalculator* WindForceCalculator = mm::RTTI::Cast<fw::WindForceCalculator>(ForceCalculator.Get()))
	{
		WindForceCalculator->UnbindProbe();
	}

	if (fw::DynamicsManager* DynamicsManager = fw::DynamicsManager::GetPtr())
	{
		if (Updater.IsBound())
		{
			DynamicsManager->RemoveUpdater(GetLayerIndex(), &Updater);

			Updater.Unbind();
		}

		if (CollisionUpdater.IsBound())
		{
			DynamicsManager->RemoveCollisionUpdater(GetLayerIndex(), &CollisionUpdater);

			CollisionUpdater.Unbind();
		}
	}
}

void GfComDynamics::Setup(const GfComDynamicsParams& InParams)
{
	if (not InParams.ResDynamics)
	{
		return;
	}

	GfComModel* ModelComponent = GetObj()->GetModelComponent();

	if (not ModelComponent)
	{
		return;
	}

	anm::Pose* Pose = ModelComponent->GetPose();

	if (not Pose)
	{
		return;
	}

	skd::CollisionObject* CollisionObject = InParams.CollisionObject;

	if (not CollisionObject)
	{
		CollisionObject = skd::Factory::CreateCollisionObject(InParams.ResDynamics->GetCollisionArray(), Pose, GfMem_Program);
	}

	if (InParams.ForceCalculator)
	{
		ForceCalculator = InParams.ForceCalculator;
	}
	else if (GfComWind* WindComponent = GetObj()->GetWindComponent())
	{
		ForceCalculator <<= fw::WindForceCalculator::Create();

		mm::RTTI::Cast<fw::WindForceCalculator>(ForceCalculator.Get())->BindProbe(WindComponent->GetProbe());
	}

	skd::Dynamics* Dynamics = skd::Factory::CreateDynamics(InParams.ResDynamics->GetSolverArray(), CollisionObject, Pose, ForceCalculator, GfMem_Program);

	Dynamics->SetCollisionIterCount(InParams.CollisionIterCount);

	if (fw::DynamicsManager* DynamicsManager = fw::DynamicsManager::GetPtr())
	{
		Updater.Bind(Dynamics, ModelComponent->GetFrame(), mm::Delegate<void()>(this, &GfComDynamics::ApplyAttribute));

		DynamicsManager->AddUpdater(GetLayerIndex(), &Updater);

		if (not InParams.CollisionObject)
		{
			CollisionUpdater.Bind(CollisionObject);

			DynamicsManager->AddCollisionUpdater(GetLayerIndex(), &CollisionUpdater);
		}
	}

	DefaultCollisionIterCount = InParams.CollisionIterCount;

	mm::SafeRelease(Dynamics);

	if (not InParams.CollisionObject)
	{
		mm::SafeRelease(CollisionObject);
	}
}

void GfComDynamics::ApplyAttribute()
{
	if (GfComAsm* AsmComponent = GetObj()->GetAsmComponent())
	{
		uint64 AsmAttribute = AsmComponent->GetAttribute();

		if (AsmAttribute & GfAnimAttributeFlag_IdleDynamics)
		{
			Updater.GetDynamics()->SetMovementDistanceLimit(0.03f);
			Updater.GetDynamics()->SetMovementAngleLimit(0.1f);
		}
		else
		{
			Updater.GetDynamics()->SetMovementDistanceLimit(0.1f);
			Updater.GetDynamics()->SetMovementAngleLimit(0.0f);
		}

		if ((AsmAttribute & GfAnimAttributeFlag_PreciseDynamics) or bForcePreciseDynamics)
		{
			Updater.GetDynamics()->SetCollisionIterCount(30);
		}
		else
		{
			Updater.GetDynamics()->SetCollisionIterCount(DefaultCollisionIterCount);
		}
	}
}

void GfComDynamics::Reset()
{
	Updater.Reset();
}

void GfComDynamics::ResetMovement()
{
	Updater.SetEnableMovement(false);
	Updater.SetEnableMovement(true);
}

void GfComDynamics::SetBlendWeight(float InWeight)
{
	skd::Dynamics* Dynamics = Updater.GetDynamics();

	if (not Dynamics)
	{
		return;
	}

	Dynamics->SetBlendWeight(InWeight);
}

void GfComDynamics::SetSpeed(float InSpeed)
{
	Updater.SetSpeed(InSpeed);
}

void GfComDynamics::SetParentMovement(const fw::Transform& InTransform)
{
	Updater.SetParentMovement(InTransform);
}

void GfComDynamics::SetForcePreciseDynamics(bool bInEnable)
{
	bForcePreciseDynamics = bInEnable;
}
