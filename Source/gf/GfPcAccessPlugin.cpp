#include "GfPcAccessPlugin.h"

#include "GfComAsm.h"
#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfManager.h"
#include "GfObj.h"
#include "GfSmallComAccessTarget.h"

#include "fw/ParamList.h"

GfPcAccessPlugin::GfPcAccessPlugin()
{
}

GfPcAccessPlugin::~GfPcAccessPlugin()
{
}

void GfPcAccessPlugin::OnDeactivate()
{
	SetTargetObjHandle(GfObjHandle());
}

bool GfPcAccessPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	ParamList = GfManager::GetParamList(GfParamList_Access);

	return true;
}

void GfPcAccessPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	SetTargetObjHandle(GfObjHandle());
}

void GfPcAccessPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfObjHandle NewTargetObjHandle = PropertyComponent->GetTarget();

	if (NewTargetObjHandle)
	{
		bool bDog = PropertyComponent->IsDog();
		bool bWall = PropertyComponent->IsWall();
		uint32 ParamIndex;

		if (bDog)
		{
			ParamIndex = bWall ? GfParamAccess_DogWall : GfParamAccess_Dog;
		}
		else
		{
			ParamIndex = bWall ? GfParamAccess_HumanWall : GfParamAccess_Human;
		}

		const GfPcAccessParams* AccessParams = ParamList->GetParam<GfPcAccessParams>(ParamIndex);

		if (not PropertyComponent->IsActiveRangeAccess(AccessParams, NewTargetObjHandle))
		{
			NewTargetObjHandle = GfObjHandle();
		}
	}

	SetTargetObjHandle(NewTargetObjHandle);
}

void GfPcAccessPlugin::SetTargetEnable(bool bInEnable)
{
	bTargetEnable = bInEnable;
}

void GfPcAccessPlugin::SetTargetObjHandle(GfObjHandle InObjHandle)
{
	GfObjHandle NewTargetObjHandle;

	if (bTargetEnable)
	{
		NewTargetObjHandle = InObjHandle;
	}
	else
	{
		NewTargetObjHandle = GfObjHandle();
	}

	if (TargetObjHandle != NewTargetObjHandle)
	{
		TargetObjHandle = NewTargetObjHandle;

		GfSmallComAccessTarget::Create(TargetObjHandle);
	}
}

GfObjHandle GfPcAccessPlugin::GetTargetObjHandle() const
{
	return TargetObjHandle;
}
