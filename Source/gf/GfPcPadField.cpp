#include "GfPcPadField.h"

#include "GfComPropertyPc.h"
#include "GfGameManager.h"

#include "btl/BattleChallengeManager.h"
#include "btl/BattleGlobal.h"
#include "btl/Utility.h"

GfPcPadField::GfPcPadField()
{
}

GfPcPadField::~GfPcPadField()
{
}

void GfPcPadField::Bind()
{
	PadRelay.Bind(GfPadResource_Field, GfMem_Program);
	PadRelay.BindAction("decide", this, &GfPcPadField::ActionDecide);
	PadRelay.BindAction("jump", this, &GfPcPadField::ActionJump);
	PadRelay.BindAction("lock", this, &GfPcPadField::ActionLock);
	PadRelay.BindAction("wall_release", this, &GfPcPadField::ActionWallRelease);
	PadRelay.BindAction("lure", this, &GfPcPadField::ActionLure);
	PadRelay.BindAxis("move_front", this, &GfPcPadField::AxisMoveFront);
	PadRelay.BindAxis("move_side", this, &GfPcPadField::AxisMoveSide);
}

void GfPcPadField::Unbind()
{
	PadRelay.Unbind();
}

void GfPcPadField::Update(GfComPropertyPc* InPropertyComponent)
{
	PropertyComponent = InPropertyComponent;
	PadRelay.Update();
	PropertyComponent = nullptr;
}

void GfPcPadField::SetInput(GfPcInput InInput)
{
	if (not PropertyComponent)
	{
		return;
	}

	if (btl::Utility::IsBanOperateForField())
	{
		return;
	}

	if (btl::BattleGlobal::IsPause())
	{
		return;
	}

	if (InInput == GfPcInput_FieldLure and btl::BattleChallengeManager::IsResult())
	{
		return;
	}

	PropertyComponent->SetInputFlag(InInput);
}

void GfPcPadField::ActionDecide()
{
	SetInput(GfPcInput_FieldDecide);
}

void GfPcPadField::ActionJump()
{
	if (GfGameManager::IsDisableJumpForRide())
	{
		return;
	}

	SetInput(GfPcInput_FieldJump);
}

void GfPcPadField::ActionLock()
{
	if (GfGameManager::IsDisableAutoRun())
	{
		return;
	}

	SetInput(GfPcInput_FieldLock);
}

void GfPcPadField::ActionWallRelease()
{
	SetInput(GfPcInput_FieldWallRelease);
}

void GfPcPadField::ActionLure()
{
	SetInput(GfPcInput_FieldLure);
}

void GfPcPadField::AxisMoveFront(float InValue)
{
	if (PropertyComponent and PropertyComponent->IsField())
	{
		if (btl::Utility::IsBanOperateForField())
		{
			PropertyComponent->SetInputY(0.0f);
		}
		else
		{
			PropertyComponent->SetInputY(InValue);
		}
	}
}

void GfPcPadField::AxisMoveSide(float InValue)
{
	if (PropertyComponent and PropertyComponent->IsField())
	{
		if (btl::Utility::IsBanOperateForField())
		{
			PropertyComponent->SetInputX(0.0f);
		}
		else
		{
			PropertyComponent->SetInputX(InValue);
		}
	}
}
