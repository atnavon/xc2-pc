#include "EffectCmdPlayEva.h"

#include "Effect.h"
#include "EffectManager.h"
#include "Extend.h"
#include "MotionStreamManager.h"
#include "ResourceManager.h"

void event::EffectCmdPlayEva::ICmd_Finalize()
{
	Unload();
}

event::CmdResult event::EffectCmdPlayEva::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::Effect* Effect = InUpdateParams.Params.Args[0].GetPtr<event::Effect>();
	float RenderDeltaFrame = Effect->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		const char* Path = InUpdateParams.Params.Args[1].GetString();

		if (event::EffectManager::Get().IsStreamMode())
		{
			BinEvaData = event::MotionStreamManager::Get().Address(event::Extend::Eva(Path));
		}
		else
		{
			BinEvaData = event::ResourceManager::Get().Address(event::Extend::Eva(Path));
		}

		if (not BinEvaData)
		{
			return event::CmdResult_Done;
		}

		Player.Play(Control, BinEvaData);

		Life = InUpdateParams.Params.Args[2].GetFloat();
	}

	Player.Update(RenderDeltaFrame);

	Life -= RenderDeltaFrame;

	if (Life < 0.0f)
	{
		Player.Stop();

		Unload();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::EffectCmdPlayEva::Setup(event::EffectControl* InControl)
{
	Control = InControl;
}

void event::EffectCmdPlayEva::Unload()
{
	if (BinEvaData)
	{
		if (event::EffectManager::Get().IsStreamMode())
		{
			event::MotionStreamManager::Get().Free(BinEvaData);
		}

		BinEvaData = nullptr;
	}
}
