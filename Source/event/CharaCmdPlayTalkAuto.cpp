#include "CharaCmdPlayTalkAuto.h"

#include "Chara.h"
#include "ScheduleManager.h"
#include "Scheduler.h"

#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

event::CharaCmdPlayTalkAuto::~CharaCmdPlayTalkAuto()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (Flags.Test(event::CharaPlayTalkAutoFlag_Play))
		{
			if (Flags.Test(event::CharaPlayTalkAutoFlag_MessageMode))
			{
				GfMsgGameLipAction LipActionMsg;

				LipActionMsg.Type = GfObjLipActionType_Idle;

				GameObj->ReceiveMessage(LipActionMsg);
			}
		}
	}
}

event::CmdResult event::CharaCmdPlayTalkAuto::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float GameDeltaFrame = Chara->GetFrameInfo().GameDeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		float Duration = InUpdateParams.Params.Args[1].GetFloat();

		Standby(Duration);
	}

	if (not Flags.Test(event::CharaPlayTalkAutoFlag_Play))
	{
		if (not event::ScheduleManager::Get().IsPlay(event::ScheduleOrder_Enter, GameObjHandle))
		{
			Play(GameObj);

			Flags.Set(event::CharaPlayTalkAutoFlag_Play);
		}
	}

	Life -= GameDeltaFrame;

	if (Life < 0.0f)
	{
		Idle();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdPlayTalkAuto::Setup(GfObjHandle InGameObjHandle, event::CharaCmdPlayAction* InCmdPlayAction, bool bInMessageMode)
{
	GameObjHandle = InGameObjHandle;
	CmdPlayAction = InCmdPlayAction;

	if (bInMessageMode)
	{
		Flags.Set(event::CharaPlayTalkAutoFlag_MessageMode);
	}
	else
	{
		Flags.Clear(event::CharaPlayTalkAutoFlag_MessageMode);
	}
}

void event::CharaCmdPlayTalkAuto::Standby(float InDuration)
{
	Life = InDuration;
	Flags.Set(event::CharaPlayTalkAutoFlag_Active);
}

void event::CharaCmdPlayTalkAuto::Play(GfObj* InGameObj)
{
	if (InGameObj)
	{
		if (not Flags.Test(event::CharaPlayTalkAutoFlag_Play) and not CmdPlayAction->IsEmpty())
		{
			if (Flags.Test(event::CharaPlayTalkAutoFlag_MessageMode))
			{
				GfMsgGameLipAction LipActionMsg;

				LipActionMsg.Type = GfObjLipActionType_Play;

				InGameObj->ReceiveMessage(LipActionMsg);

				GfMsgGameSetLipWeight SetLipWeightMsg;

				SetLipWeightMsg.Weight = 0.5f;

				InGameObj->ReceiveMessage(SetLipWeightMsg);
			}
		}
	}
}

void event::CharaCmdPlayTalkAuto::Idle()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (Flags.Test(event::CharaPlayTalkAutoFlag_Play))
		{
			if (Flags.Test(event::CharaPlayTalkAutoFlag_MessageMode))
			{
				GfMsgGameLipAction LipActionMsg;

				LipActionMsg.Type = GfObjLipActionType_Idle;

				GameObj->ReceiveMessage(LipActionMsg);
			}

			Life = -1.0f;
		}
	}

	Flags.Clear(event::CharaPlayTalkAutoFlag_Play);
	Flags.Clear(event::CharaPlayTalkAutoFlag_Active);
}
