#include "CharaCmdPlayAction.h"

#include "Chara.h"
#include "CharaUtil.h"
#include "SkipManager.h"

#include "gf/GfBdat_EVT_acttype.h"
#include "gf/GfEventModel.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdPlayAction::ICmd_Finalize()
{
	if (Flags.Test(event::CharaPlayActionFlag_Seamless))
	{
		Flags.Clear(event::CharaPlayActionFlag_Seamless);
	}
	else
	{
		Idle();
	}
}

event::CmdResult event::CharaCmdPlayAction::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		event::CharaActionType ActionType = (event::CharaActionType)InUpdateParams.Params.Args[1].GetInt();
		float Duration = InUpdateParams.Params.Args[2].GetFloat();
		bool bBlendIn = InUpdateParams.Params.Args[3].GetBool();
		bool bBlendOut = InUpdateParams.Params.Args[4].GetBool();

		Standby(ActionType, Duration, bBlendIn, bBlendOut);
	}

	if (not Flags.Test(event::CharaPlayActionFlag_Play) and not Flags.Test(event::CharaPlayActionFlag_Empty))
	{
		if (not event::CharaUtil::IsActionBusy(GameObj))
		{
			Play(GameObj);
		}
	}

	if (not Flags.Test(event::CharaPlayActionFlag_Endless))
	{
		Life -= DeltaFrame;

		if (Life < 0.0f)
		{
			Idle();

			return event::CmdResult_Done;
		}
	}

	if (Flags.Test(event::CharaPlayActionFlag_Play))
	{
		const char* EndState = EVT_acttype_stat2(Type);
		const char* IdleState = EVT_acttype_statI(Type);

		if (event::CharaUtil::CheckStates(GameObj, EndState, IdleState))
		{
			if (GfObjUtil::GetObj(GameObjHandle))
			{
				if (Flags.Test(event::CharaPlayActionFlag_Play))
				{
					Type = event::CharaActionType_None;
					Life = -1.0f;
				}
			}

			Flags.Clear(event::CharaPlayActionFlag_Play);
			Flags.Clear(event::CharaPlayActionFlag_Empty);
			Flags.Clear(event::CharaPlayActionFlag_Active);

			return event::CmdResult_Done;
		}
	}

	return event::CmdResult_Stop;
}

void event::CharaCmdPlayAction::Setup(GfObjHandle InGameObjHandle, GfEventModel* InGameEventModel, event::CharaDynamicsUpdater* InDynamicsUpdater, event::CharaCmdSetIdle* InCmdSetIdle, bool bInMessageMode)
{
	GameObjHandle = InGameObjHandle;
	GameModel = InGameEventModel;
	DynamicsUpdater = InDynamicsUpdater;
	CmdSetIdle = InCmdSetIdle;

	if (bInMessageMode)
	{
		Flags.Set(event::CharaPlayActionFlag_MessageMode);
	}
	else
	{
		Flags.Clear(event::CharaPlayActionFlag_MessageMode);
	}
}

void event::CharaCmdPlayAction::Standby(event::CharaActionType InType, float InDuration, bool bInBlendIn, bool bInBlendOut)
{
	if (InDuration > 0.0f)
	{
		Flags.Clear(event::CharaPlayActionFlag_Endless);
	}
	else
	{
		Flags.Set(event::CharaPlayActionFlag_Endless);
	}

	if (bInBlendIn and not event::SkipManager::Get().IsSkip())
	{
		Flags.Set(event::CharaPlayActionFlag_BlendIn);
	}
	else
	{
		Flags.Clear(event::CharaPlayActionFlag_BlendIn);
	}

	if (bInBlendOut)
	{
		Flags.Set(event::CharaPlayActionFlag_BlendOut);
	}
	else
	{
		Flags.Clear(event::CharaPlayActionFlag_BlendOut);
	}

	Type = InType;
	Life = InDuration;
	Flags.Set(event::CharaPlayActionFlag_Active);
}

void event::CharaCmdPlayAction::Play(GfObj* InGameObj)
{
	bool bBlendIn = Flags.Test(event::CharaPlayActionFlag_BlendIn);
	const char* StartCommand = EVT_acttype_cmd0(Type);

	if (mm::String::IsEmpty(StartCommand))
	{
		Flags.Set(event::CharaPlayActionFlag_Empty);
	}
	else
	{
		if (Flags.Test(event::CharaPlayActionFlag_MessageMode))
		{
			GfMsgGameTalkAction TalkActionMsg;

			TalkActionMsg.Type = bBlendIn ? GfObjTalkActionType_BlendIn : GfObjTalkActionType_Play;

			InGameObj->ReceiveMessage(TalkActionMsg);
		}
		else
		{
			const char* StartState = EVT_acttype_stat0(Type);
			const char* HoldState = EVT_acttype_stat1(Type);

			if (bBlendIn)
			{
				bool bHandled = false;

				if (Type == event::CharaActionType_Battle)
				{
					if (GameModel)
					{
						switch (GameModel->GetType())
						{
							case GfEventModelType_Driver:
							case GfEventModelType_Blade:
							case GfEventModelType_Weapon:
							case GfEventModelType_Enemy:
								GameModel->SetWeaponBattleCommand();
								bHandled = true;
								break;
						}
					}
				}

				if (not bHandled)
				{
					event::CharaUtil::ExecCommand(InGameObj, StartCommand, StartState, StartState);
				}
			}
			else
			{
				bool bHandled = false;

				if (Type == event::CharaActionType_Battle)
				{
					if (GameModel)
					{
						switch (GameModel->GetType())
						{
							case GfEventModelType_Driver:
							case GfEventModelType_Blade:
							case GfEventModelType_Weapon:
							case GfEventModelType_Enemy:
								GameModel->SetWeaponBattleState();
								bHandled = true;
								break;
						}
					}
				}

				if (not bHandled)
				{
					event::CharaUtil::SetState(InGameObj, HoldState);
				}
			}
		}

		Flags.Set(event::CharaPlayActionFlag_Play);
	}

	if (not bBlendIn)
	{
		DynamicsUpdater->ResetDynamics(0);
	}
}

void event::CharaCmdPlayAction::Idle()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (Flags.Test(event::CharaPlayActionFlag_Play))
		{
			bool bBlendOut = Flags.Test(event::CharaPlayActionFlag_BlendOut) and not event::SkipManager::Get().IsSkip();
			const char* EndCommand = EVT_acttype_cmd2(Type);

			if (Flags.Test(event::CharaPlayActionFlag_MessageMode))
			{
				if (not mm::String::IsEmpty(EndCommand))
				{
					GfMsgGameTalkAction TalkActionMsg;

					TalkActionMsg.Type = bBlendOut ? GfObjTalkActionType_BlendOut : GfObjTalkActionType_Idle;

					GameObj->ReceiveMessage(TalkActionMsg);
				}
			}
			else
			{
				const char* EndState = EVT_acttype_stat2(Type);
				const char* IdleState = EVT_acttype_statI(Type);

				if (not mm::String::IsEmpty(EndCommand))
				{
					if (bBlendOut)
					{
						bool bHandled = false;

						if (Type == event::CharaActionType_Battle)
						{
							if (GameModel)
							{
								switch (GameModel->GetType())
								{
									case GfEventModelType_Driver:
									case GfEventModelType_Blade:
									case GfEventModelType_Weapon:
									case GfEventModelType_Enemy:
										GameModel->SetWeaponFieldCommand();
										bHandled = true;
										break;
								}
							}
						}

						if (not bHandled)
						{
							event::CharaUtil::ExecCommand(GameObj, EndCommand, EndState, EndState);
						}
					}
					else
					{
						bool bHandled = false;

						if (Type == event::CharaActionType_Battle)
						{
							if (GameModel)
							{
								switch (GameModel->GetType())
								{
									case GfEventModelType_Driver:
									case GfEventModelType_Blade:
									case GfEventModelType_Weapon:
									case GfEventModelType_Enemy:
										GameModel->SetWeaponFieldState();
										bHandled = true;
										break;
								}
							}
						}

						if (not bHandled)
						{
							event::CharaUtil::SetState(GameObj, IdleState);
						}
					}
				}
			}

			if (not bBlendOut)
			{
				DynamicsUpdater->ResetDynamics(0);
			}

			Type = event::CharaActionType_None;
			Life = -1.0f;
		}
	}

	Flags.Clear(event::CharaPlayActionFlag_Play);
	Flags.Clear(event::CharaPlayActionFlag_Empty);
	Flags.Clear(event::CharaPlayActionFlag_Active);
}

void event::CharaCmdPlayAction::SetSeamless()
{
	Flags.Set(event::CharaPlayActionFlag_Seamless);
}

event::CharaActionType event::CharaCmdPlayAction::GetType() const
{
	return Type;
}

float event::CharaCmdPlayAction::GetLife() const
{
	if (Flags.Test(event::CharaPlayActionFlag_Active))
	{
		return Life;
	}
	else
	{
		return 9999.0f;
	}
}

bool event::CharaCmdPlayAction::IsEmpty() const
{
	return Flags.Test(event::CharaPlayActionFlag_Empty);
}
