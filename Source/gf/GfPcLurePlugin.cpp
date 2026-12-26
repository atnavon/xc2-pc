#include "GfPcLurePlugin.h"

#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfManager.h"
#include "GfObj.h"

#include "fw/ParamList.h"

GfPcLurePlugin::GfPcLurePlugin()
{
}

GfPcLurePlugin::~GfPcLurePlugin()
{
}

void GfPcLurePlugin::OnDeactivate()
{
	SetTargetObjHandle(GfObjHandle());
}

bool GfPcLurePlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	ParamList = GfManager::GetParamList(GfParamList_Access);

	return true;
}

void GfPcLurePlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcLurePlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfObjHandle NewTargetObjHandle = PropertyComponent->GetTarget();

	if (NewTargetObjHandle)
	{
		const GfPcAccessParams* AccessParams = ParamList->GetParam<GfPcAccessParams>(GfParamAccess_Human);

		if (not PropertyComponent->IsActiveRangeLure(AccessParams, NewTargetObjHandle))
		{
			NewTargetObjHandle = GfObjHandle();
		}
	}

	TargetObjHandle = NewTargetObjHandle;
}

void GfPcLurePlugin::SetTargetObjHandle(GfObjHandle InObjHandle)
{
	if (TargetObjHandle != InObjHandle)
	{
		TargetObjHandle = InObjHandle;
	}
}

GfObjHandle GfPcLurePlugin::GetTargetObjHandle() const
{
	return TargetObjHandle;
}
