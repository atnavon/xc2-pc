#include "CharaCmdPlayEva.h"

#include "Chara.h"
#include "CharaManager.h"
#include "Extend.h"
#include "MotionStreamManager.h"
#include "ResourceManager.h"

#include "gf/GfEventModel.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayEva::ICmd_Finalize()
{
	if (not Flags.Test(event::CharaPlayEvaFlag_Loaded))
	{
		return;
	}

	Unload();
}

event::CmdResult event::CharaCmdPlayEva::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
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
			BinEvaData = event::MotionStreamManager::Get().Address(event::Extend::Eva(Path));
			BinAnimData = event::MotionStreamManager::Get().Address(event::Extend::Anm(Path));
		}
		else
		{
			BinEvaData = event::ResourceManager::Get().Address(event::Extend::Eva(Path));
			BinAnimData = event::ResourceManager::Get().Address(event::Extend::Anm(Path));
		}

		if (not BinEvaData)
		{
			return event::CmdResult_Done;
		}

		Player.Play(Chara, GameModel, DynamicsUpdater, BinEvaData, BinAnimData, Flags.Test(event::CharaPlayEvaFlag_ObjControl), Flags.Test(event::CharaPlayEvaFlag_WeaponControl), Path, Position);

		Flags.Set(event::CharaPlayEvaFlag_Loaded);
		Life = InUpdateParams.Params.Args[2].GetFloat();

		if (Life > 0.0f)
		{
			Flags.Clear(event::CharaPlayEvaFlag_Endless);
		}
		else
		{
			Flags.Set(event::CharaPlayEvaFlag_Endless);
		}
	}

	float Speed = InUpdateParams.Params.Args[3].GetFloat();

	Player.Update(RenderDeltaFrame * Speed);

	if (not Flags.Test(event::CharaPlayEvaFlag_Endless))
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

void event::CharaCmdPlayEva::Setup(GfEventModel* InGameModel, event::CharaDynamicsUpdater* InDynamicsUpdater, bool bInObjControl, bool bInWeaponControl)
{
	GameModel = InGameModel;
	DynamicsUpdater = InDynamicsUpdater;
	Flags.Clear();

	if (bInObjControl)
	{
		Flags.Set(event::CharaPlayEvaFlag_ObjControl);
	}

	if (bInWeaponControl)
	{
		Flags.Set(event::CharaPlayEvaFlag_WeaponControl);
	}
}

void event::CharaCmdPlayEva::Cleanup()
{
	GameModel = nullptr;
	DynamicsUpdater = nullptr;
	Flags.Clear();
}

void event::CharaCmdPlayEva::SetPosition(const mm::Vec3& InPosition)
{
	Position = InPosition;
}

void event::CharaCmdPlayEva::Unload()
{
	if (BinEvaData)
	{
		if (event::CharaManager::Get().IsStreamMode())
		{
			event::MotionStreamManager::Get().Free(BinEvaData);
		}

		BinEvaData = nullptr;
	}

	if (BinAnimData)
	{
		if (event::CharaManager::Get().IsStreamMode())
		{
			event::MotionStreamManager::Get().Free(BinAnimData);
		}

		BinAnimData = nullptr;
	}

	Flags.Clear(event::CharaPlayEvaFlag_Loaded);
}
