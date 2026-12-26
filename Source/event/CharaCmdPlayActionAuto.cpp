#include "CharaCmdPlayActionAuto.h"

#include "Chara.h"
#include "CharaCommon.h"
#include "CharaDynamicsUpdater.h"
#include "CharaUtil.h"
#include "ScheduleManager.h"
#include "Scheduler.h"
#include "SkipManager.h"

#include "gf/GfBdat_EVT_acttype.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

event::CharaCmdPlayActionAuto::~CharaCmdPlayActionAuto()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (Flags.Test(event::CharaPlayActionAutoFlag_Play))
		{
			if (Flags.Test(event::CharaPlayActionAutoFlag_MessageMode))
			{
				GfMsgGameTalkAction TalkActionMsg;

				TalkActionMsg.Type = GfObjTalkActionType_BlendOut;

				GameObj->ReceiveMessage(TalkActionMsg);
			}
			else
			{
				const char* EndCommand = EVT_acttype_cmd2(event::CharaActionType_Talk_A);
				const char* EndState = EVT_acttype_stat2(event::CharaActionType_Talk_A);

				event::CharaUtil::ExecCommand(GameObj, EndCommand, EndState, EndState);
			}
		}
	}
}

event::CmdResult event::CharaCmdPlayActionAuto::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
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

	if (not Flags.Test((event::CharaPlayActionAutoFlag_Play)))
	{
		if (not event::CharaUtil::IsActionBusy(GameObj) and not event::ScheduleManager::Get().IsPlay(event::ScheduleOrder_Enter, GameObjHandle))
		{
			Play(GameObj);

			Flags.Set(event::CharaPlayActionAutoFlag_Play);
		}
	}

	Life -= GameDeltaFrame;

	if (Life < 0.0f)
	{
		Idle();

		return event::CmdResult_Done;
	}

	return event::CmdResult_Stop;
}

void event::CharaCmdPlayActionAuto::Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater, bool bInMessageMode)
{
	GameObjHandle = InGameObjHandle;
	DynamicsUpdater = InDynamicsUpdater;

	if (bInMessageMode)
	{
		Flags.Set(event::CharaPlayActionAutoFlag_MessageMode);
	}
	else
	{
		Flags.Clear(event::CharaPlayActionAutoFlag_MessageMode);
	}
}

void event::CharaCmdPlayActionAuto::Standby(float InDuration)
{
	Life = InDuration;
	Flags.Set(event::CharaPlayActionAutoFlag_Active);
}

void event::CharaCmdPlayActionAuto::Play(GfObj* InGameObj)
{
	if (not InGameObj or Flags.Test(event::CharaPlayActionAutoFlag_Play))
	{
		return;
	}

	bool bBlendIn = not event::SkipManager::Get().IsSkip();

	if (Flags.Test(event::CharaPlayActionAutoFlag_MessageMode))
	{
		GfMsgGameTalkAction TalkActionMsg;

		TalkActionMsg.Type = bBlendIn ? GfObjTalkActionType_BlendIn : GfObjTalkActionType_Play;

		InGameObj->ReceiveMessage(TalkActionMsg);
	}
	else
	{
		const char* StartCommand = EVT_acttype_cmd0(event::CharaActionType_Talk_A);
		const char* StartState = EVT_acttype_stat0(event::CharaActionType_Talk_A);
		const char* HoldState = EVT_acttype_stat1(event::CharaActionType_Talk_A);

		if (bBlendIn)
		{
			event::CharaUtil::ExecCommand(InGameObj, StartCommand, StartState, StartState);
		}
		else
		{
			event::CharaUtil::SetState(InGameObj, HoldState);
		}
	}

	if (not bBlendIn)
	{
		DynamicsUpdater->ResetDynamics(0);
	}
}

void event::CharaCmdPlayActionAuto::Idle()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (Flags.Test(event::CharaPlayActionAutoFlag_Play))
		{
			bool bBlendOut = not event::SkipManager::Get().IsSkip();

			if (Flags.Test(event::CharaPlayActionAutoFlag_MessageMode))
			{
				GfMsgGameTalkAction TalkActionMsg;

				TalkActionMsg.Type = bBlendOut ? GfObjTalkActionType_BlendOut : GfObjTalkActionType_Idle;

				GameObj->ReceiveMessage(TalkActionMsg);
			}
			else
			{
				const char* EndCommand = EVT_acttype_cmd2(event::CharaActionType_Talk_A);
				const char* EndState = EVT_acttype_stat2(event::CharaActionType_Talk_A);
				const char* IdleState = EVT_acttype_statI(event::CharaActionType_Talk_A);

				if (bBlendOut)
				{
					event::CharaUtil::ExecCommand(GameObj, EndCommand, EndState, EndState);
				}
				else
				{
					event::CharaUtil::SetState(GameObj, IdleState);
				}
			}

			if (not bBlendOut)
			{
				DynamicsUpdater->ResetDynamics(0);
			}

			Life = -1.0f;
		}
	}

	Flags.Clear(event::CharaPlayActionAutoFlag_Play);
	Flags.Clear(event::CharaPlayActionAutoFlag_Active);
}
