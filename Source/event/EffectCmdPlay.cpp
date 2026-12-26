#include "EffectCmdPlay.h"

#include "Effect.h"
#include "EffectManager.h"

void event::EffectCmdPlay::ICmd_Finalize()
{
	Life = -1.0f;
}

event::CmdResult event::EffectCmdPlay::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not Control)
	{
		return event::CmdResult_Done;
	}

	event::Effect* Effect = InUpdateParams.Params.Args[0].GetPtr<event::Effect>();
	float DeltaFrame = Effect->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		Life = InUpdateParams.Params.Args[1].GetFloat();

		float Speed = InUpdateParams.Params.Args[2].GetFloat();
		uint32 Skip = InUpdateParams.Params.Args[3].GetInt();
		uint32 Priority = InUpdateParams.Params.Args[4].GetInt();

		if (not event::EffectManager::Get().IsStreamMode())
		{
			Control->Generate();
			Control->SetSpeed(Speed);
			Control->SetSkip(Skip);
		}

		Control->SetPriority(Priority);
	}

	Life -= DeltaFrame;

	if (Life < 0.0f)
	{
		if (event::EffectManager::Get().IsStreamMode())
		{
			Control->Kill();
		}
		else
		{
			Control->Dead();
		}

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::EffectCmdPlay::Setup(event::EffectControl* InControl)
{
	Control = InControl;
}
