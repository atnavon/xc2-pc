#include "GfScriptPluginMenu.h"

#include "GfManager.h"
#include "GfMenuCommon.h"
#include "GfMenuManager.h"
#include "GfMenuObjBladeCreate.h"
#include "GfMenuObjEnvironmentInfo.h"
#include "GfMenuObjMinimap.h"
#include "GfMenuObjPartyFormation.h"
#include "GfMenuObjPopup.h"
#include "GfMenuObjQuestLog.h"
#include "GfMenuObjTutorial.h"
#include "GfPlayComMenuChapterSave.h"
#include "GfPlayComMenuCommonMessage.h"
#include "GfPlayFactory.h"
#include "GfSequentialPlay.h"

#include "vm/Script.h"

static void DispCommonUI(vm::Thread* InThread)
{
	uint32 CommonWindowId = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfPlayFactory::CreateCommonMessage(CommonWindowId));
}

static void IsDispCommonUI(vm::Thread* InThread)
{
	uint32 Handle = vm::ArgIntGet(InThread, 1);

	vm::RetValPushBool(InThread, GfPlayComMenuCommonMessage::IsDisp(Handle));
}

static void GetDispCommonUI(vm::Thread* InThread)
{
	uint32 Handle = vm::ArgIntGet(InThread, 1);

	vm::RetValPushInt(InThread, GfPlayFactory::GetCommonMessageResult(Handle));
}

static void OpenChapterSave(vm::Thread* InThread)
{
	uint32 EventId = vm::ArgIntOptGet(InThread, 1, 0);

	GfPlayFactory::CreateMenuChapterSave(EventId);
}

static void IsCloseChapterSave(vm::Thread* InThread)
{
	vm::RetValPushBool(InThread, not GfPlayComMenuChapterSave::IsDisp());
}

static void OpenChapter(vm::Thread* InThread)
{
	uint32 Chapter = vm::ArgIntGet(InThread, 1);

	GfPlayFactory::CreateMenuChapter(Chapter);
}

static void OpenChapterEnd(vm::Thread* InThread)
{
	uint32 Chapter = vm::ArgIntGet(InThread, 1);

	GfPlayFactory::CreateMenuChapterEnd(Chapter);
}

static void OpenZone(vm::Thread* InThread)
{
	uint32 TextId = vm::ArgIntGet(InThread, 1);

	GfPlayFactory::CreateMenuZone(TextId);
}

static void SettingPartyFormBeforeBattle(vm::Thread* InThread)
{
	GfMenuObjPartyFormation::SetFieldOpen();
}

static void OpenPartyForm(vm::Thread* InThread)
{
	GfPlayFactory::CreateOpenMenu(GfFSMenuId_PartyFormation);
}

static void IsOpenPartyForm(vm::Thread* InThread)
{
	vm::RetValPushBool(InThread, GfSequentialPlay::IsOpenMenu(GfFSMenuId_PartyFormation));
}

static void OpenBladeCreate(vm::Thread* InThread)
{
	uint32 BladeCreateId = vm::ArgIntGet(InThread, 1);

	GfMenuObjBladeCreate::SetBladeCreateId(BladeCreateId);
	GfPlayFactory::CreateOpenMenu(GfFSMenuId_BladeCreate);
}

static void WaitCloseFullScreen(vm::Thread* InThread)
{
	if (GfMenuManager::IsOpenFullscreen())
	{
		vm::WaitModeSet(InThread);
	}
}

static void EnableEnvironmentInfo(vm::Thread* InThread)
{
	GfMenuObjEnvironmentInfo::Enable();
}

static void DisableEnvironmentInfo(vm::Thread* InThread)
{
	GfMenuObjEnvironmentInfo::Disable();
}

static void OpenMinigame(vm::Thread* InThread)
{
	GfPlayFactory::CreateMinigame();
}

static void OpenTutorialText(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 TextId = vm::ArgIntGet(InThread, 2);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	if (vm::WorkIndexGet(InThread) == 0)
	{
		GfMenuObjTutorial::OpenText(Index, TextId);

		vm::WorkIndexSet(InThread, 1);
		vm::WaitModeSet(InThread);
	}
	else
	{
		if (GfMenuObjTutorial::IsWaiting())
		{
			vm::WaitModeSet(InThread);
		}
	}
}

static void CloseTutorialText(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	GfMenuObjTutorial::CloseText(Index);
}

static void NextTutorialText(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 TextId = vm::ArgIntGet(InThread, 2);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	if (vm::WorkIndexGet(InThread) == 0)
	{
		GfMenuObjTutorial::OpenText(Index, TextId);

		vm::WorkIndexSet(InThread, 1);
		vm::WaitModeSet(InThread);
	}
	else
	{
		if (GfMenuObjTutorial::IsWaiting())
		{
			vm::WaitModeSet(InThread);
		}
	}
}

static void OpenTutorialArrow(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	uint32 Dir = vm::ArgIntGet(InThread, 2);
	int32 X = vm::ArgIntGet(InThread, 3);
	int32 Y = vm::ArgIntGet(InThread, 4);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	GfMenuObjTutorial::OpenFocus(Index, mm::Vec2i16(X, Y), Dir);
}

static void CloseTutorialArrow(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	GfMenuObjTutorial::CloseFocus(Index);
}

static void OpenTutorialIcon(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);
	int32 X = vm::ArgIntGet(InThread, 2);
	int32 Y = vm::ArgIntGet(InThread, 3);

	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	GfMenuObjTutorial::OpenIcon(Index, mm::Vec2i16(X, Y));
}

static void CloseTutorialIcon(vm::Thread* InThread)
{
	uint32 Index = vm::ArgIntGet(InThread, 1);

	GfMenuObjTutorial::CloseIcon(Index);
}

static void CloseTutorial(vm::Thread* InThread)
{
	GfMenuObjTutorial::CloseAll();
}

static void OpenPopup(vm::Thread* InThread)
{
	uint32 Id = vm::ArgIntGet(InThread, 1);
	GfMenuObjPopupParams Params;

	Params.Type = GfMenuObjPopupType_System;
	Params.System.Id = Id;

	GfMenuObjPopup::Open(Params);
}

static void StartTutorial(vm::Thread* InThread)
{
	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	if (vm::WorkIndexGet(InThread) == 0)
	{
		GfMenuObjTutorial::Start();

		vm::WorkIndexSet(InThread, 1);
		vm::WaitModeSet(InThread);
	}
	else
	{
		if (GfMenuObjTutorial::IsWaiting())
		{
			vm::WaitModeSet(InThread);
		}
	}
}

static void EnableMinimap(vm::Thread* InThread)
{
	GfMenuObjMinimap::Enable();
}

static void DisableMinimap(vm::Thread* InThread)
{
	GfMenuObjMinimap::Disable();
}

static void LockQuestLogOpen(vm::Thread* InThread)
{
	GfMenuObjQuestLog::LockOpen();
}

static void UnlockQuestLogOpen(vm::Thread* InThread)
{
	GfMenuObjQuestLog::UnlockOpen();
}

static void GetTutorialStartID(vm::Thread* InThread)
{
	vm::RetValPushInt(InThread, GfMenuManager::GetTutorialStartId());
}

static vm::PluginFunction Functions[] =
{
	{ "dispCommonUI", DispCommonUI },
	{ "isDispCommonUI", IsDispCommonUI },
	{ "getDispCommonUI", GetDispCommonUI },
	{ "openChapterSave", OpenChapterSave },
	{ "isCloseChapterSave", IsCloseChapterSave },
	{ "openChapter", OpenChapter },
	{ "openChapterEnd", OpenChapterEnd },
	{ "openZone", OpenZone },
	{ "settingPartyFormBeforeBattle", SettingPartyFormBeforeBattle },
	{ "openPartyForm", OpenPartyForm },
	{ "isOpenPartyForm", IsOpenPartyForm },
	{ "openBladeCreate", OpenBladeCreate },
	{ "waitCloseFullScreen", WaitCloseFullScreen },
	{ "enableEnvironmentInfo", EnableEnvironmentInfo },
	{ "disableEnvironmentInfo", DisableEnvironmentInfo },
	{ "openMiniGame", OpenMinigame },
	{ "openTutorialText", OpenTutorialText },
	{ "closeTutorialText", CloseTutorialText },
	{ "nextTutorialText", NextTutorialText },
	{ "openTutorialArrow", OpenTutorialArrow },
	{ "closeTutorialArrow", CloseTutorialArrow },
	{ "openTutorialIcon", OpenTutorialIcon },
	{ "closeTutorialIcon", CloseTutorialIcon },
	{ "closeTutorial", CloseTutorial },
	{ "openPopup", OpenPopup },
	{ "startTutorial", StartTutorial },
	{ "enableMinimap", EnableMinimap },
	{ "disableMinimap", DisableMinimap },
	{ "lockQuestLogOpen", LockQuestLogOpen },
	{ "unlockQuestLogOpen", UnlockQuestLogOpen },
	{ "getTutorialStartID", GetTutorialStartID },
	{ nullptr, nullptr },
};

void gf::GfRegisterPluginMenu()
{
	vm::PluginRegister("ui", Functions);
}
