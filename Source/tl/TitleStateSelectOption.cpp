#include "TitleStateSelectOption.h"

#include "TitleMain.h"

void tl::TitleStateSelectOption::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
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

bool tl::TitleStateSelectOption::DisplayMenu(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	TitleMenu.OpenOptions();

	while (not TitleMenu.IsOpenOptions())
	{
		if (InTitleMain->IsFinalizing())
		{
			SwitchState(tl::TitleState_Destroy);

			return true;
		}

		InTitleMain->Sleep(1);
	}

	TitleMenu.SetupOptions();

	return false;
}

bool tl::TitleStateSelectOption::CheckMenuResult(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	while (not TitleMenu.IsExitOptions())
	{
		if (InTitleMain->IsFinalizing())
		{
			TitleMenu.CloseOptions();

			SwitchState(tl::TitleState_Destroy);

			return true;
		}

		InTitleMain->Sleep(1);
	}

	TitleMenu.ExitOptions();

	return false;
}

bool tl::TitleStateSelectOption::WaitFadeOutMenu(tl::TitleMain* InTitleMain)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	while (not TitleMenu.IsCloseOptions())
	{
		InTitleMain->Sleep(1);
	}

	InTitleMain->ClearReturnToTitle();

	SwitchState(tl::TitleState_MainScreen);

	return true;
}
