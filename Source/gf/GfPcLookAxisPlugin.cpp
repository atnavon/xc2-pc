#include "GfPcLookAxisPlugin.h"

#include "GfComBehavior.h"
#include "GfComIk.h"
#include "GfManager.h"
#include "GfObj.h"
#include "GfPcCommon.h"
#include "GfPcTargetIkPlugin.h"

#include "fw/LookAtIkSolver.h"
#include "fw/LookIkSolver.h"
#include "fw/ParamList.h"

GfPcLookAxisPlugin::GfPcLookAxisPlugin()
{
}

GfPcLookAxisPlugin::~GfPcLookAxisPlugin()
{
}

void GfPcLookAxisPlugin::OnDeactivate()
{
	SetYaw(0.0f);

	bYawChange = false;
}

bool GfPcLookAxisPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = InBehaviorComponent;
	Params = GfManager::GetParamList(GfParamList_Access)->GetParam<GfPcLookParams>(GfParamAccess_Look);

	return true;
}

void GfPcLookAxisPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = nullptr;
}

void GfPcLookAxisPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (bYawChange)
	{
		Elapsed += InUpdateInfo.ElapsedGameTime;

		SetYaw(mm::Math::LerpStable(StartYaw, EndYaw, mm::Math::Sat(Elapsed / Params->ChangeBehaviorTime)));

		if (Elapsed >= Params->ChangeBehaviorTime)
		{
			bYawChange = false;
		}
	}
}

void GfPcLookAxisPlugin::ChangeAxisYaw(float InYaw)
{
	StartYaw = Yaw;
	EndYaw = InYaw;
	Elapsed = 0.0f;
	bYawChange = true;
}

void GfPcLookAxisPlugin::SetYaw(float InYaw)
{
	Yaw = InYaw;

	mm::Vec3 LookAxis = mm::Vec3::UnitZ;

	if (mm::Math::Abs(InYaw) > FLT_EPSILON)
	{
		LookAxis = mm::Quat::Rotate(mm::Quat::Yaw(mm::Math::DegToRad(InYaw)), mm::Vec3::UnitZ);
	}

	if (GfComIk* IkComponent = BehaviorComponent->GetObj()->GetIkComponent())
	{
		if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
		{
			LookSolver->SetAxisMS(LookAxis);
		}
		else if (fw::LookAtIkSolver* LookAtSolver = IkComponent->GetSolver<fw::LookAtIkSolver>(GfIkSolverSlot_LookAt))
		{
			LookAtSolver->SetAxisMS(LookAxis);
		}
	}

	if (GfPcTargetIkPlugin* TargetIkPlugin = BehaviorComponent->GetPluginManager().GetPlugin<GfPcTargetIkPlugin>())
	{
		TargetIkPlugin->SetAxisMS(LookAxis);
	}
}
