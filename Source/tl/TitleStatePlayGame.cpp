#include "TitleStatePlayGame.h"

#include "TitleMain.h"

#include "gf/GfDataManager.h"
#include "gf/GfEventManager.h"
#include "gf/GfGameEvent.h"
#include "gf/GfGameUtil.h"
#include "gf/GfSaveData.h"
#include "gf/GfShipRollCamPlugin.h"
#include "gf/GfSmallComFade.h"

void tl::TitleStatePlayGame::OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState)
{
	EventState = 0;

	GfSaveData* SaveBuffer = InTitleMain->GetSaveBuffer();

	GfEventManager::AddListener(this);

	InTitleMain->StopTitleBgm(2.0f);

	tl::TitleMenuSelect TitleSelect = InTitleMain->GetTitleMenu().GetTitleSelect();

	if (TitleSelect == tl::TitleMenuSelect_Continue or (TitleSelect == tl::TitleMenuSelect_None and SaveBuffer->Game.LandmarkMapJumpId))
	{
		GfSmallComFade::Create(0, 15, mm::Col4::Black);
		GfSmallComFade::Create(1, 15, mm::Col4::Black);
		GfSmallComFade::Create(2, 15, mm::Col4::Black);

		GfSleepFrame(15.0f);

		GfGameEvent::Stop();

		GfManager::SetupContinueGame(&SaveBuffer->System, &SaveBuffer->Game, InTitleMain->GetOptionsBuffer());

		if (not GfGameUtil::IsAdvancedGameOption())
		{
			GfGameUtil::ClearAdvancedGameOption(GfDataManager::GetOptionsData());
			GfGameUtil::ClearAdvancedGameOption(*InTitleMain->GetOptionsBuffer());
		}

		if (not GfGameUtil::IsAdvancedDifficulty())
		{
			GfGameUtil::ClearAdvancedDifficulty(GfDataManager::GetOptionsData());
			GfGameUtil::ClearAdvancedDifficulty(*InTitleMain->GetOptionsBuffer());
		}
	}
	else
	{
		if (InTitleMain->GetPlayTitleEventId() != 10001)
		{
			GfSmallComFade::Create(0, 15, mm::Col4::Black);
			GfSmallComFade::Create(1, 15, mm::Col4::Black);
			GfSmallComFade::Create(2, 15, mm::Col4::Black);

			GfSleepFrame(15.0f);

			GfGameEvent::Stop();

			while (GfGameEvent::IsPlaying())
			{
				InTitleMain->Sleep(1);
			}

			EventState = 0;

			GfGameUtil::ClearClothes(GfDataManager::GetGameData());

			InTitleMain->PlayTitleEvent(10001);

			while (EventState != 2)
			{
				InTitleMain->Sleep(1);
			}
		}

		if (TitleSelect == tl::TitleMenuSelect_NewGame)
		{
			GfSaveData* SaveData = InTitleMain->GetSaveBuffer();
			GfOptionsData* OptionsData = InTitleMain->GetOptionsBuffer();

			GfGameUtil::ClearAdvancedGameOption(*OptionsData);
			GfManager::SetupNewGame(&SaveData->System, &SaveData->Game, OptionsData);
		}
	}

	InTitleMain->SetMaskVolumeFade(1.0f, 0.5f);
	InTitleMain->SetMaskVolumeGameSe(1.0f);

	GfManager::StartGame(SaveBuffer->System.Magic == GF_SAVE_DATA_MAGIC);
	GfShipRollCamPlugin::SetEnable(false, false);

	GfDataManager::GetOptionsData() = *InTitleMain->GetOptionsBuffer();
}

void tl::TitleStatePlayGame::OnLeave(tl::TitleMain* InTitleMain, tl::TitleStateBase* InNextState)
{
	GfEventManager::RemoveListener(this);
}

void tl::TitleStatePlayGame::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
{
	while (true)
	{
		if (InTitleMain->IsReturnToTitle())
		{
			InTitleMain->ClearReturnToTitle();

			SwitchState(tl::TitleState_ReturnToTitle);

			return;
		}

		if (InTitleMain->IsFinalizing())
		{
			SwitchState(tl::TitleState_Destroy);

			return;
		}

		InTitleMain->Sleep(1);
	}
}

void tl::TitleStatePlayGame::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	if (InType == GfEventType_EventSequenceEnd)
	{
		EventState = 0;
	}
	else if (InType == GfEventType_EventStartFrame)
	{
		EventState = 2;
	}
}
