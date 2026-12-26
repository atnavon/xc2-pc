#include "CharaCmdTurnRot.h"

#include "Chara.h"
#include "CharaUtil.h"
#include "SkipManager.h"

#include "gf/GfGameUtil.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdTurnRot::ICmd_Finalize()
{
	if (not Flags.Test(event::CharaTurnRotFlag_Active))
	{
		return;
	}

	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (GameObj)
	{
		event::CharaUtil::ExecCommand(GameObj, "C_idle");

		GfGameUtil::DisposeTurnCmd(GameObjHandle);

		DynamicsUpdater->ResetMovement(0);
	}

	Flags.Clear(event::CharaTurnRotFlag_Active);
}

event::CmdResult event::CharaCmdTurnRot::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float X = InUpdateParams.Params.Args[1].GetFloat();
	float Y = InUpdateParams.Params.Args[2].GetFloat();
	float Z = InUpdateParams.Params.Args[3].GetFloat();
	event::CharaTurnType Type = (event::CharaTurnType)InUpdateParams.Params.Args[4].GetInt();
	float Speed = InUpdateParams.Params.Args[5].GetFloat();
	mm::Vec3 RotationTo(X, Y, Z);

	if (Type == event::CharaTurnType_Warp)
	{
		Chara->SetRotation(RotationTo);

		DynamicsUpdater->ResetMovement(0);

		return event::CmdResult_Done;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		Chara->SetRotation(mm::Vec3(0.0f, RotationTo.Y, 0.0f));

		event::CharaUtil::ExecCommand(GameObj, "C_idle");

		DynamicsUpdater->ResetMovement(0);

		Flags.Clear(event::CharaTurnRotFlag_Active);

		return event::CmdResult_Done;
	}

	if (InUpdateParams.IterIndex == 0)
	{
		Flags.Clear();
	}

	if (not Flags.Test(event::CharaTurnRotFlag_Active))
	{
		if (Chara->IsTurnable())
		{
			GfGameUtil::ExecTurnCmd(GameObjHandle, RotationTo.Y, Speed, 0.0f, 0.25f);

			Flags.Set(event::CharaTurnRotFlag_Active);
		}
	}

	if (GfGameUtil::IsTurnEnd(GameObjHandle))
	{
		Flags.Clear(event::CharaTurnRotFlag_Active);

		return event::CmdResult_Done;
	}

	return event::CmdResult_Stop;
}

void event::CharaCmdTurnRot::Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	GameObjHandle = InGameObjHandle;
	DynamicsUpdater = InDynamicsUpdater;
}
