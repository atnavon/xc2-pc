#include "CharaCmdPlayEffEva.h"

#include "Chara.h"
#include "CharaManager.h"
#include "Extend.h"
#include "MotionStreamManager.h"
#include "ResourceManager.h"

#include "gf/GfEventModel.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayEffEva::ICmd_Finalize()
{
	if (not Flags.Test(event::CharaPlayEffEvaFlag_Loaded))
	{
		return;
	}

	Unload();
}

event::CmdResult event::CharaCmdPlayEffEva::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not GameModel or not GfObjUtil::GetObj(GameModel->GetObjHandle()))
	{
		Unload();

		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float RenderDeltaFrame = Chara->GetFrameInfo().RenderDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		const char* Path = InUpdateParams.Params.Args[1].GetString();

		if (event::CharaManager::Get().IsStreamMode())
		{
			BinEvaData = event::MotionStreamManager::Get().Address(event::Extend::EffEva(mm::Str256::Replace(Path, "event", "effect")));
		}
		else
		{
			BinEvaData = event::ResourceManager::Get().Address(event::Extend::EffEva(mm::Str256::Replace(Path, "event", "effect")));
		}

		if (not BinEvaData)
		{
			return event::CmdResult_Done;
		}

		Player.Play(GameModel, EffectPlayer, BinEvaData);

		Flags.Set(event::CharaPlayEffEvaFlag_Loaded);
		Life = InUpdateParams.Params.Args[2].GetFloat();

		if (Life > 0.0f)
		{
			Flags.Clear(event::CharaPlayEffEvaFlag_Endless);
		}
		else
		{
			Flags.Set(event::CharaPlayEffEvaFlag_Endless);
		}
	}

	float Speed = InUpdateParams.Params.Args[3].GetFloat();

	Player.Update(RenderDeltaFrame * Speed);

	if (not Flags.Test(event::CharaPlayEffEvaFlag_Endless))
	{
		Life -= RenderDeltaFrame;

		if (Life < 0.0f)
		{
			Player.Stop();

			Unload();

			return event::CmdResult_Done;
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayEffEva::Setup(GfEventModel* InGameModel, event::CharaEffectPlayer* InEffectPlayer)
{
	GameModel = InGameModel;
	EffectPlayer = InEffectPlayer;
	Flags.Clear();
}

void event::CharaCmdPlayEffEva::Cleanup()
{
	GameModel = nullptr;
	EffectPlayer = nullptr;
	Flags.Clear();
}

void event::CharaCmdPlayEffEva::Unload()
{
	if (BinEvaData)
	{
		if (event::CharaManager::Get().IsStreamMode())
		{
			event::MotionStreamManager::Get().Free(BinEvaData);
		}

		BinEvaData = nullptr;
	}

	Flags.Clear(event::CharaPlayEffEvaFlag_Loaded);
}
