#include "TitleStateReturnToTitle.h"

#include "TitleMain.h"

#include "gf/GfManager.h"
#include "gf/GfMapManager.h"
#include "gf/GfReqManager.h"
#include "gf/GfSequentialPlay.h"

void tl::TitleStateReturnToTitle::OnUpdate(tl::TitleMain* InTitleMain, const fw::UpdateInfo& InUpdateInfo)
{
	GfManager::StartTitle();

	InTitleMain->GetTitleMenu().SetTitleSelect(tl::TitleMenuSelect_None);

	while (GfSequentialPlay::IsPlay())
	{
		InTitleMain->Sleep(1);
	}

	while (GfReqManager::IsExistCommand())
	{
		InTitleMain->Sleep(1);
	}

	while (not GfMapManager::IsMapReady())
	{
		InTitleMain->Sleep(1);
	}

	GfManager::SetupDefault();

	if (InTitleMain->IsFinalizing())
	{
		SwitchState(tl::TitleState_Destroy);
	}
	else
	{
		SwitchState(tl::TitleState_MainScreen);
	}
}
