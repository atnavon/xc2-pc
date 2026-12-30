#include "TitleStateMainScreen.h"

#include "TitleMain.h"
#include "TitleTheaterUtil.h"

#include "fw/RenderParam.h"

#include "gf/GfDataBlade.h"
#include "gf/GfDataDifficulty.h"
#include "gf/GfDataManager.h"
#include "gf/GfDataUtil.h"
#include "gf/GfEventManager.h"
#include "gf/GfGameLoad.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameSave.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuObjOptions.h"
#include "gf/GfSaveData.h"
#include "gf/GfSaveDataUtil.h"
#include "gf/GfSmallComFade.h"

#include "ml/SceneAccSystem.h"

void tl::TitleStateMainScreen::OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState)
{
	GfEventManager::AddListener(this);

	InTitleMain->SetMaskVolumeGameSe(0.0f);
}

void tl::TitleStateMainScreen::OnLeave(tl::TitleMain* InTitleMain, tl::TitleStateBase* InNextState)
{
	GfEventManager::RemoveListener(this);
}

void tl::TitleStateMainScreen::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();
	tl::TitleMenuSelect TitleSelect = TitleMenu.GetTitleSelect();

	TitleMenu.SetTitleSelect(tl::TitleMenuSelect_None);

	InTitleMain->ClearReturnToTitle();

	if (CheckReturnEvent(InTitleMain))
	{
		return;
	}

	LoadSaveDataForTitle(InTitleMain);

	if (TitleSelect != tl::TitleMenuSelect_Options)
	{
		PlayTitleEvent(InTitleMain);
	}

	if (DisplayMenu(InTitleMain, TitleSelect != tl::TitleMenuSelect_Options))
	{
		return;
	}

	if (CheckMenuResult(InTitleMain))
	{
		return;
	}

	WaitCloseMenu(InTitleMain);
}

void tl::TitleStateMainScreen::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventStartFrame:
			bEventStarted = true;
			break;
	}
}

void tl::TitleStateMainScreen::LoadSaveDataForTitle(tl::TitleMain* InTitleMain)
{
	GfGameLoad GameLoad(GF_SAVE_SLOT_AUTO);
	GfSaveData* SaveData = mm::Construct(InTitleMain->GetSaveBuffer());

	GameLoad.LoadGame(SaveData, GfGameLoadMode_MicroThread);

	GfOptionsData* OptionsData = mm::Construct(InTitleMain->GetOptionsBuffer());

	GameLoad.LoadOptions(OptionsData, GfGameLoadMode_MicroThread);

	if (OptionsData->Magic != GF_SAVE_DATA_MAGIC)
	{
		GfSaveDataUtil::SetupOptionsData(*OptionsData);

		GfGameSave GameSave;

		GameSave.SaveOptions(GfGameSaveMode_MicroThread);
	}

	if (OptionsData->FrameRate == 0)
	{
		GfMenuObjOptions::InitDisplayOptions(*OptionsData);
	}

	if (not GfGameUtil::IsAdvancedGameOption())
	{
		GfGameUtil::ClearAdvancedGameOption(*OptionsData);
	}

	if (not GfGameUtil::IsAdvancedDifficulty())
	{
		GfGameUtil::ClearAdvancedDifficulty(*OptionsData);
	}

	if (not GfGameManager::IsBattleChallengeInstalled())
	{
		GfGameUtil::ClearBattleChallengeOption(*OptionsData);
	}

	tl::TitleTheaterUtil::SetEventPlayFlagByOrderedQuest(InTitleMain->GetSaveBuffer()->Game);

	static bool bWindowOptionsApplied = false;

	if (not bWindowOptionsApplied)
	{
		bWindowOptionsApplied = true;

		GfMenuObjOptions::ApplyWindowOptions(*OptionsData);
	}

	GfSaveDataUtil::ApplyOptionsData();
	GfManager::SetupOptionsData(*OptionsData);
}

void tl::TitleStateMainScreen::PlayTitleEvent(tl::TitleMain* InTitleMain)
{
	bEventStarted = false;

	GfSmallComFade::Create(0, 0, mm::Col4::Black);
	GfSmallComFade::Create(1, 0, mm::Col4::Black);
	GfSmallComFade::Create(2, 0, mm::Col4::Black);

	uint32 EventId;

	if (InTitleMain->GetSaveBuffer()->Game.GameClearCount >= 2)
	{
		static uint32 EventIds[] =
		{
			10607,
			10608,
			10609,
		};

		EventId = mm::Algo::Rand(EventIds);
	}
	else if (InTitleMain->GetSaveBuffer()->Game.GameClearCount >= 1)
	{
		if (GfDataBlade::IsPneumaNameHikari(InTitleMain->GetSaveBuffer()->Game))
		{
			EventId = 10606;
		}
		else
		{
			EventId = 10605;
		}
	}
	else
	{
		static uint32 ChapterEventIds[] =
		{
			10001,
			10504,
			10505,
			10506,
			10507,
			10508,
			10509,
			10510,
			10511,
			10512,
			10513,
		};

		EventId = ChapterEventIds[mm::Math::Min(InTitleMain->GetChapterIndexFromSaveData(), mm::CountOf(ChapterEventIds) - 1)];
	}

	if (EventId != 10001)
	{
		GfGameUtil::CopyClothes(GfDataManager::GetGameData(), InTitleMain->GetSaveBuffer()->Game);
	}

	InTitleMain->PlayTitleEvent(EventId);

	while (not bEventStarted)
	{
		InTitleMain->Sleep(1);
	}

	fw::RenderParam::ResetScene(0);
	fw::RenderParam::EndWeatherFade(0);

	GfSmallComFade::Create(0, 15, mm::Col4::Transparent);
	GfSmallComFade::Create(1, 15, mm::Col4::Transparent);
	GfSmallComFade::Create(2, 15, mm::Col4::Transparent);
}

bool tl::TitleStateMainScreen::DisplayMenu(tl::TitleMain* InTitleMain, bool bInFadeOut)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	InTitleMain->PlayTitleBgm();

	TitleMenu.OpenTitle(bInFadeOut);

	while (not TitleMenu.IsOpenTitle())
	{
		if (InTitleMain->IsFinalizing())
		{
			SwitchState(tl::TitleState_Destroy);

			return true;
		}

		InTitleMain->Sleep(1);
	}

	TitleMenu.SetupTitle();

	return false;
}

bool tl::TitleStateMainScreen::CheckMenuResult(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	while (true)
	{
		if (TitleMenu.IsResultTitle())
		{
			TitleMenu.SetTitleSelect(TitleMenu.GetResultTitle());

			return false;
		}

		if (InTitleMain->IsReturnToTitle())
		{
			TitleMenu.CloseTitle(true, true);

			InTitleMain->ClearReturnToTitle();

			SwitchState(tl::TitleState_ReturnToTitle);

			return true;
		}

		if (InTitleMain->IsFinalizing())
		{
			TitleMenu.CloseTitle(true, true);

			SwitchState(tl::TitleState_Destroy);

			return true;
		}

		InTitleMain->Sleep(1);
	}
}

bool tl::TitleStateMainScreen::CheckReturnEvent(tl::TitleMain* InTitleMain)
{
	if (not InTitleMain->GetPlayEventParams().EventId)
	{
		return false;
	}

	SwitchState(tl::TitleState_SelectEvent);

	return true;
}

bool tl::TitleStateMainScreen::WaitCloseMenu(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	bool bFadeOut = false;

	switch (TitleMenu.GetTitleSelect())
	{
		case tl::TitleMenuSelect_Continue:
		case tl::TitleMenuSelect_EventTheater:
		{
			bFadeOut = true;

			break;
		}
	}

	TitleMenu.CloseTitle(bFadeOut, false);

	while (not TitleMenu.IsCloseTitle())
	{
		InTitleMain->Sleep(1);
	}

	switch (TitleMenu.GetTitleSelect())
	{
		case tl::TitleMenuSelect_NewGame:
		case tl::TitleMenuSelect_Continue:
			SwitchState(tl::TitleState_PlayGame);
			break;
		case tl::TitleMenuSelect_Options:
			SwitchState(tl::TitleState_SelectOption);
			break;
		case tl::TitleMenuSelect_EventTheater:
			SwitchState(tl::TitleState_SelectEvent);
			break;
		default:
			SwitchState(tl::TitleState_ReturnToTitle);
			break;
	}

	return true;
}
