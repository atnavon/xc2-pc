#include "GfPlayComReturnTitle.h"

#include "GfGameManager.h"
#include "GfMenuObjPopup.h"

#include "tl/TitleMain.h"

GfPlayComReturnTitle* GfPlayComReturnTitle::Create(const GfReturnTitleParams& InParams)
{
	return mm::New<GfPlayComReturnTitle>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfPlayComReturnTitle::GfPlayComReturnTitle(const GfReturnTitleParams& InParams)
	: GfPlayCom(GfPlayComType_ReturnTitle, false)
{
	Params = InParams;
}

void GfPlayComReturnTitle::Start()
{
	GfMenuObjPopup::CloseAll();
}

bool GfPlayComReturnTitle::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (Params.bWaitVoiceEnd)
	{
		if (GfGameManager::IsPlayEnemyVoice() or GfGameManager::IsPlayPartyMemberVoice())
		{
			WaitVoiceRemaining = 20.0f;
		}

		if (WaitVoiceRemaining > 0.0f)
		{
			WaitVoiceRemaining -= ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

			if (WaitVoiceRemaining > 0.0f)
			{
				return false;
			}
		}
	}

	if (tl::TitleMain* TitleMain = tl::TitleMain::GetPtr())
	{
		TitleMain->ReturnToTitle();
	}

	return true;
}
