#include "GfPcTargetIkPlugin.h"

#include "GfComAsm.h"
#include "GfComBehavior.h"
#include "GfComIk.h"
#include "GfComPropertyPc.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "GfPcCommon.h"

#include "fw/LookIkSolver.h"
#include "fw/ParamList.h"

GfPcTargetIkPlugin::GfPcTargetIkPlugin()
{
}

GfPcTargetIkPlugin::~GfPcTargetIkPlugin()
{
}

void GfPcTargetIkPlugin::OnActivate()
{
	LookIkSolver->FadeIn(Params->TargetMoveTime);
}

void GfPcTargetIkPlugin::OnDeactivate()
{
	LookIkSolver->FadeOut(Params->TargetMoveTime);

	UpRatio = 1.0f;
	DownRatio = 1.0f;

	LookIkSolver->SetTargetUpRatio(UpRatio);
	LookIkSolver->SetTargetDownRatio(DownRatio);
}

bool GfPcTargetIkPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	LookIkSolver = InBehaviorComponent->GetObj()->GetIkComponent()->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look);

	if (not LookIkSolver)
	{
		return false;
	}

	Params = GfManager::GetParamList(GfParamList_Access)->GetParam<GfPcLookParams>(GfParamAccess_Look);

	return true;
}

void GfPcTargetIkPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	mm::SafeRelease(LookIkSolver);
}

void GfPcTargetIkPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (not TargetObjHandle)
	{
		return;
	}

	if (GfComAsm* AsmComponent = InBehaviorComponent->GetObj()->GetAsmComponent())
	{
		uint64 AsmAttribute = AsmComponent->GetAttribute();
		float Change = InUpdateInfo.ElapsedGameTime / Params->ChangeBehaviorTime;

		if (AsmAttribute & GfAnimAttributeFlag_LookIkUpDisable)
		{
			UpRatio -= Change;
		}
		else
		{
			UpRatio += Change;
		}

		UpRatio = mm::Math::Sat(UpRatio);

		LookIkSolver->SetTargetUpRatio(UpRatio);

		if (AsmAttribute & GfAnimAttributeFlag_LookIkDownDisable)
		{
			DownRatio -= Change;
		}
		else
		{
			DownRatio += Change;
		}

		DownRatio = mm::Math::Sat(DownRatio);

		LookIkSolver->SetTargetDownRatio(DownRatio);
	}

	if (GfObj* TargetObj = GfObjUtil::GetObj(TargetObjHandle))
	{
		GfMsgPcGetLookPoint GetLookPointMsg;

		if (TargetObj->ReceiveMessage(InBehaviorComponent->GetObj(), GetLookPointMsg) and GetLookPointMsg.bValid)
		{
			LookIkSolver->SetTarget(GetLookPointMsg.Point);

			GfObjAcc TargetObjAcc(TargetObj);

			if (TargetObjAcc.TestAttribute(GfObjAttributeFlag_LookAt) and IsActiveRange(InBehaviorComponent->GetObj()->GetPropertyPcComponent()->GetTransform(), GetLookPointMsg.Point))
			{
				if (not LookIkSolver->IsEnable() or LookIkSolver->IsFadeOut())
				{
					LookIkSolver->FadeIn(Params->TargetMoveTime);
				}
			}
			else
			{
				if (LookIkSolver->IsEnable() or LookIkSolver->IsFadeIn())
				{
					LookIkSolver->FadeOut(Params->TargetMoveTime);
				}
			}
		}
	}
}

void GfPcTargetIkPlugin::SetTarget(GfObjHandle InObjHandle)
{
	if (InObjHandle)
	{
		LookIkSolver->StartTargetFade(Params->TargetMoveTime);
	}

	TargetObjHandle = InObjHandle;
}

void GfPcTargetIkPlugin::SetAxisMS(const mm::Vec3& InAxis)
{
	AxisMS = InAxis;
}

bool GfPcTargetIkPlugin::IsActiveRange(const fw::Transform& InTransform, const mm::Vec3& InLookPoint) const
{
	mm::Vec3 LookDir = mm::Vec3::NormalizeXZ(InLookPoint - InTransform.Position);
	float LookAngle = mm::Vec3::Angle(mm::Quat::Rotate(InTransform.Rotation, AxisMS), LookDir);

	return mm::Math::RadToDeg(LookAngle) <= Params->LookAngle;
}
