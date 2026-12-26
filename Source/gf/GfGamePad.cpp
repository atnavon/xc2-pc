#include "GfGamePad.h"

#include "GfEventManager.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfManager.h"
#include "GfMenuCommon.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfPlayFactory.h"

void GfGamePad::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->bEventPause = false;
	This->UpdateInputMode();
	This->PadRelay.Update();
	This->PadData = fw::PadManager::GetControlPadData();

	This->CheckEmergencyEscape(InUpdateInfo);

	if (GfGameManager::IsEnableHoodHomuraEnterBattle(true)
		and not This->PadData.Button.Test(ml::PadButton_R1)
		and This->PadData.Down.Test(ml::PadButton_A))
	{
		GfPlayFactory::CreateHoodHomuraEnterBattle();
	}
}

bool GfGamePad::IsEventPause()
{
	return This->bEventPause;
}

const fw::PadData& GfGamePad::GetPadPlayer()
{
	if (This)
	{
		return This->PadData;
	}
	else
	{
		return fw::PadManager::GetControlPadData();
	}
}

GfGamePad::GfGamePad()
{
	UpdateInputMode();
}

GfGamePad::~GfGamePad()
{
	PadRelay.Unbind();
}

void GfGamePad::UpdateInputMode()
{
	PadRelay.Unbind();
	PadRelay.Bind(GfPadResource_System, GfMem_Program);

	if (GfManager::IsExecModeGame())
	{
		if (GfGameManager::IsEvent(false) or GfGameManager::IsTalking())
		{
			PadRelay.BindAction("pause_event", this, &GfGamePad::ActionEventPause);
		}
		else if (GfGameManager::IsEnableOpenMainMenuSequence())
		{
			PadRelay.BindAction("boot_mainmenu", this, &GfGamePad::ActionOpenMainMenu);
			PadRelay.BindAction("call_system", this, &GfGamePad::ActionOpenSystemMenu);
			PadRelay.BindAction("call_skiptravel", this, &GfGamePad::ActionOpenSkipTravelMenu);
		}
	}
	else if (GfManager::IsExecModeTheater())
	{
		if (GfGameManager::IsEvent(false) or GfGameManager::IsTalking())
		{
			PadRelay.BindAction("pause_event", this, &GfGamePad::ActionEventPause);
		}
	}
}

void GfGamePad::CheckEmergencyEscape(const fw::UpdateInfo& InUpdateInfo)
{
	if (not PadData.Button.TestAll(ml::PadButton_X, ml::PadButton_L1, ml::PadButton_R1, ml::PadButton_L2, ml::PadButton_R2, ml::PadButton_Down))
	{
		EmergencyEscapeElapsed = 0.0f;

		return;
	}

	EmergencyEscapeElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

	if (EmergencyEscapeElapsed > 150.0f)
	{
		EmergencyEscapeElapsed = 0.0f;

		if (not GfGameCondition::IsCondition(2654))
		{
			if (GfObj* LeaderObj = GfObjUtil::GetObj(GfGameManager::GetPartyLeader()))
			{
				GfMsgObjDead DeadMsg;

				DeadMsg.Type = GfDeadType_FallOut;

				LeaderObj->ReceiveMessage(DeadMsg);
			}
		}
	}
}

void GfGamePad::ActionEventPause()
{
	bEventPause = true;
}

void GfGamePad::ActionOpenMainMenu()
{
	if (GfGameManager::IsEnableOpenMainMenu() and GfGameManager::IsEnableOpenMainMenuSequence())
	{
		GfEventManager::CallOpenMainMenu();
		GfMenuObjUtil::PlaySe(GfMenuSeId_OpenMenu);
		GfPlayFactory::CreateOpenMainMenu(GfMainMenuType_Root);
	}
	else
	{
		GfMenuObjUtil::PlaySe(GfMenuSeId_Error);
	}
}

void GfGamePad::ActionOpenSkipTravelMenu()
{
	if (GfGameManager::IsEnableOpenMainMenu()
		and GfGameManager::IsEnableOpenMainMenuSequence()
		and GfMenuManager::CanPlayerControl()
		and GfMenuManager::IsEnableMinimap()
		and not GfMenuObjUtil::IsInBattleChallengeMap())
	{
		GfEventManager::CallOpenMainMenu();
		GfMenuObjUtil::PlaySe(GfMenuSeId_OpenMenu);
		GfPlayFactory::CreateOpenMainMenu(GfMainMenuType_SkipTravel);
	}
	else
	{
		GfMenuObjUtil::PlaySe(GfMenuSeId_Error);
	}
}

void GfGamePad::ActionOpenSystemMenu()
{
	if (GfGameManager::IsEnableOpenMainMenu() and GfGameManager::IsEnableOpenMainMenuSequence())
	{
		GfEventManager::CallOpenMainMenu();
		GfMenuObjUtil::PlaySe(GfMenuSeId_OpenMenu);
		GfPlayFactory::CreateOpenMainMenu(GfMainMenuType_System);
	}
	else
	{
		GfMenuObjUtil::PlaySe(GfMenuSeId_Error);
	}
}
