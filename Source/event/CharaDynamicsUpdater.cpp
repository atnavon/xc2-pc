#include "CharaDynamicsUpdater.h"

#include "gf/GfComDynamics.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

event::CharaDynamicsUpdater::CharaDynamicsUpdater()
{
}

event::CharaDynamicsUpdater::~CharaDynamicsUpdater()
{
}

void event::CharaDynamicsUpdater::Setup(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;
	Flags.Clear();
	BlendWeight = 0.0f;
}

void event::CharaDynamicsUpdater::Cleanup()
{
	GameObjHandle = GfObjHandle();
	BlendWeight = 0.0f;
}

void event::CharaDynamicsUpdater::Update()
{
	if (Flags.Test(event::CharaDynamicsUpdaterFlag_ResetDynamics))
	{
		ResetDynamics(GameObjHandle);

		--ResetDynamicsFrameCounter;

		if (ResetDynamicsFrameCounter < 0)
		{
			Flags.Clear(event::CharaDynamicsUpdaterFlag_ResetDynamics);
		}
	}

	if (Flags.Test(event::CharaDynamicsUpdaterFlag_ResetMovement))
	{
		ResetMovement(GameObjHandle);

		--ResetMovementFrameCounter;

		if (ResetMovementFrameCounter < 0)
		{
			Flags.Clear(event::CharaDynamicsUpdaterFlag_ResetMovement);
		}
	}

	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (GfComDynamics* DynamicsComponent = GameObj->GetDynamicsComponent())
		{
			DynamicsComponent->SetBlendWeight(BlendWeight);
		}
	}
}

void event::CharaDynamicsUpdater::ResetDynamics(uint32 InFrameCount)
{
	ResetDynamics(GameObjHandle);

	Flags.Set(event::CharaDynamicsUpdaterFlag_ResetDynamics);
	ResetDynamicsFrameCounter = InFrameCount;
}

void event::CharaDynamicsUpdater::ResetDynamics(GfObjHandle InGameObjHandle)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(InGameObjHandle))
	{
		if (GfComDynamics* DynamicsComponent = GameObj->GetDynamicsComponent())
		{
			DynamicsComponent->Reset();
			DynamicsComponent->ResetMovement();
		}
	}
}

void event::CharaDynamicsUpdater::ResetMovement(uint32 InFrameCount)
{
	ResetMovement(GameObjHandle);

	Flags.Set(event::CharaDynamicsUpdaterFlag_ResetMovement);
	ResetMovementFrameCounter = InFrameCount;
}

void event::CharaDynamicsUpdater::ResetMovement(GfObjHandle InGameObjHandle)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(InGameObjHandle))
	{
		if (GfComDynamics* DynamicsComponent = GameObj->GetDynamicsComponent())
		{
			DynamicsComponent->ResetMovement();
		}
	}
}

void event::CharaDynamicsUpdater::SetBlendWeight(float InWeight)
{
	BlendWeight = mm::Math::Sat(InWeight);
}
