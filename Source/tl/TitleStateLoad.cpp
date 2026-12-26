#include "TitleStateLoad.h"

#include "TitleMain.h"

void tl::TitleStateLoad::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
{
	tl::TitleMenu& TitleMenu = InTitleMain->GetTitleMenu();

	TitleMenu.SetTitleSelect(tl::TitleMenuSelect_None);

	SwitchState(tl::TitleState_MainScreen);
}
