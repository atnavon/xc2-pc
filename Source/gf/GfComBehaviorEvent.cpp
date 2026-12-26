#include "GfComBehaviorEvent.h"

#include "GfComAsm.h"
#include "GfComEventAnim.h"
#include "GfComIk.h"
#include "GfComPropertyEvent.h"
#include "GfFootIkControllerPlugin.h"
#include "GfMessage.h"
#include "GfObj.h"

#include "fw/LookAtIkSolver.h"
#include "fw/LookIkSolver.h"
#include "fw/SpineIkSolver.h"

GfComBehaviorEvent::GfComBehaviorEvent()
{
}

GfComBehaviorEvent::~GfComBehaviorEvent()
{
}

void GfComBehaviorEvent::Update(const fw::UpdateInfo& InUpdateInfo)
{
	PluginManager.Update(InUpdateInfo);

	if (not Flags.Test(GfComBehaviorEventFlag_FootIk))
	{
		SetFookIkEnable(true);

		Flags.Set(GfComBehaviorEventFlag_FootIk);
	}

	ExecCmdTurn.Update(InUpdateInfo.ElapsedGameTime);
}

bool GfComBehaviorEvent::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	return GfComBehavior::ReceiveMessage(InSender, InMsg);
}

void GfComBehaviorEvent::Cleanup()
{
	PluginManager.Cleanup();
}

void GfComBehaviorEvent::Setup()
{
	if (GfComEventAnim* EventAnimComponent = GetObj()->GetEventAnimComponent())
	{
		EventAnimComponent->SetCallback(GfAsmNotifyLayer_System, GF_ASM_NOTIFY_NAME_SYSTEM, GfEventAnimAsmCallback(this, &GfComBehavior::EventAnimCallback));
	}

	PluginManager.BeginSetup(this, 4);
	PluginManager.RegisterPlugin<GfFootIkControllerPlugin>(true);
	PluginManager.EndSetup();
	PluginManager.SetPluginActive<GfFootIkControllerPlugin>(true);
}

void GfComBehaviorEvent::SetTargetIk(bool bInEnable, float InFadeDuration, bool bInNeckOnly)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (GfComEventAnim* EventAnimComponent = GetObj()->GetEventAnimComponent())
		{
			if (EventAnimComponent->IsAsm())
			{
				if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
				{
					fw::SpineIkSolver* SpineSolver = LookSolver->GetSpineSolver();
					fw::LookAtIkSolver* LookAtSolver = LookSolver->GetLookAtSolver();

					if (bInEnable)
					{
						if (Flags.Test(GfComBehaviorEventFlag_TargetIk))
						{
							if (LookAtSolver)
							{
								LookAtSolver->StartTargetFade(InFadeDuration);
							}

							if (SpineSolver and not bInNeckOnly)
							{
								SpineSolver->StartTargetFade(InFadeDuration);
							}
						}
						else
						{
							if (LookAtSolver)
							{
								LookAtSolver->FadeIn(InFadeDuration);
							}

							if (SpineSolver and not bInNeckOnly)
							{
								SpineSolver->FadeIn(InFadeDuration);
							}
						}

						Flags.Set(GfComBehaviorEventFlag_TargetIk);
					}
					else
					{
						if (LookAtSolver)
						{
							LookAtSolver->FadeOut(InFadeDuration);
						}

						if (SpineSolver and not bInNeckOnly)
						{
							SpineSolver->FadeOut(InFadeDuration);
						}

						Flags.Clear(GfComBehaviorEventFlag_TargetIk);
					}
				}
			}
		}
	}
}

void GfComBehaviorEvent::SetTargetIkPosition(const mm::Vec3& InTargetPosition)
{
	if (GfComIk* IkComponent = GetObj()->GetIkComponent())
	{
		if (GfComEventAnim* EventAnimComponent = GetObj()->GetEventAnimComponent())
		{
			if (EventAnimComponent->IsAsm())
			{
				if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
				{
					LookSolver->SetTarget(InTargetPosition);
				}
			}
		}
	}
}

void GfComBehaviorEvent::SetFookIkEnable(bool bInEnable)
{
	if (GetObj()->GetIkComponent())
	{
		if (GfComEventAnim* EventAnimComponent = GetObj()->GetEventAnimComponent())
		{
			if (EventAnimComponent->IsAsm())
			{
				if (GfFootIkControllerPlugin* FootIkControllerPlugin = PluginManager.GetPlugin<GfFootIkControllerPlugin>())
				{
					FootIkControllerPlugin->SetEnableDownIk(bInEnable);
				}
			}
		}
	}
}

void GfComBehaviorEvent::ExecTurnCmd(float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration)
{
	GfFieldExecCmdTurnParams Params;

	Params.ObjHandle = GetObjHandle();
	Params.TargetYaw = InYaw;
	Params.Speed = InSpeed;
	Params.SlowThreshold = MM_HALF_PI;
	Params.NoAnimThreshold = InNoAnimThreshold;
	Params.NoAnimDuration = InNoAnimDuration;

	ExecCmdTurn.Setup(Params);
}

void GfComBehaviorEvent::DisposeTurnCmd()
{
	ExecCmdTurn.Cleanup();
}

void GfComBehaviorEvent::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	if (GfComPropertyEvent* PropertyComponent = GetObj()->GetPropertyEventComponent())
	{
		PropertyComponent->ReceiveMessage(GetObj(), InMsg);
	}
}

bool GfComBehaviorEvent::IsTurnEnd() const
{
	return ExecCmdTurn.IsEnd();
}
