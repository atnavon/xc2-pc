#include "TitleStateSelectEvent.h"

#include "TitleMain.h"

#include "gf/GfGameEvent.h"
#include "gf/GfGameManager.h"
#include "gf/GfManager.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfReqCommand.h"
#include "gf/GfSmallComFade.h"

void tl::TitleStateSelectEvent::OnEnter(tl::TitleMain* InTitleMain, tl::TitleStateBase* InPrevState)
{
	GfGameEvent::Stop();

	while (GfGameEvent::IsPlaying())
	{
		InTitleMain->Sleep(1);
	}

	if (GfGameManager::GetMapJumpId() != NO_INDEX)
	{
		GfMapJumpParams MapJumpParams;

		MapJumpParams.MapJumpId = NO_INDEX;
		MapJumpParams.bNoOutroFade = true;
		MapJumpParams.bNoIntroFade = true;

		GfPlayFactory::CreateMapJump(MapJumpParams);

		GfSleepFrame(30.0f);

		while (GfGameManager::IsMapJump())
		{
			InTitleMain->Sleep(1);
		}
	}

	GfManager::SetExecState(GfExecState_Theater);

	GfSmallComFade::Create(0, 0, mm::Col4::Black);
	GfSmallComFade::Create(1, 15, mm::Col4::Transparent);
	GfSmallComFade::Create(2, 15, mm::Col4::Transparent);
}

void tl::TitleStateSelectEvent::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
{
	if (DisplayMenu(InTitleMain))
	{
		return;
	}

	if (CheckMenuResult(InTitleMain))
	{
		return;
	}

	WaitFadeOutMenu(InTitleMain);
}

bool tl::TitleStateSelectEvent::DisplayMenu(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	TitleMenu.OpenEventTheater();

	while (not TitleMenu.IsOpenEventTheater())
	{
		if (InTitleMain->IsFinalizing())
		{
			SwitchState(tl::TitleState_Destroy);

			return true;
		}

		InTitleMain->Sleep(1);
	}

	TitleMenu.SetupEventTheater();

	return false;
}

bool tl::TitleStateSelectEvent::CheckMenuResult(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	while (true)
	{
		if (TitleMenu.IsResultEventTheater())
		{
			uint32 EventId = TitleMenu.GetPlayEventId();

			if (not EventId)
			{
				return true;
			}

			GfEventTheaterParams Params = InTitleMain->GetPendingPlayEventParams();

			Params.EventId = EventId;

			InTitleMain->SetPlayEventParams(Params);

			return false;
		}

		if (TitleMenu.IsExitEventTheater())
		{
			TitleMenu.ExitEventTheater();

			InTitleMain->ClearReturnToTitle();
			InTitleMain->SetPlayEventParams(GfEventTheaterParams());

			GfManager::SetExecState(GfExecState_Title);

			SwitchState(tl::TitleState_MainScreen);

			return true;
		}

		if (InTitleMain->IsFinalizing())
		{
			TitleMenu.CloseEventTheater();

			SwitchState(tl::TitleState_Destroy);

			return true;
		}

		InTitleMain->Sleep(1);
	}
}

bool tl::TitleStateSelectEvent::WaitFadeOutMenu(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	TitleMenu.FadeOutEventTheater();

	SwitchState(tl::TitleState_PlayEvent);

	return true;
}
