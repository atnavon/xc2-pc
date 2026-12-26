#include "GfPlayComEventFade.h"

#include "GfFieldGimmick.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameScene.h"
#include "GfInfo.h"
#include "GfManager.h"
#include "GfMenuFade.h"
#include "GfPauseManager.h"
#include "GfSequentialPlay.h"
#include "GfSmallComFade.h"

#include "ml/SceneAccSystem.h"

GfPlayComEventFade* GfPlayComEventFade::Create()
{
	return mm::New<GfPlayComEventFade>(MM_TAG_ALLOC(GfMem_Program));
}

bool GfPlayComEventFade::IsDisp()
{
	return DispCount > 0;
}

GfPlayComEventFade::GfPlayComEventFade()
	: GfPlayCom(GfPlayComType_Fade, false)
{
}

void GfPlayComEventFade::Start()
{
	DispCount++;

	FadeWaitRemaining = GfGameEvent::GetEndFadeInWaitDuration();
	FadeDuration = GfGameEvent::GetEndFadeInDuration();
	PartyReadyWaitRemaining = 10.0f;
	MapId = GfGameManager::GetMapId();
}

void GfPlayComEventFade::End()
{
	if (State > 0)
	{
		GfGameScene::SetForcePlayerTalk(false);
		GfFieldGimmick::EndGmkPopWait();
	}

	--DispCount;
}

bool GfPlayComEventFade::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (GfManager::IsExecModeTheater())
	{
		GfGameEvent::ClearBgm();

		return true;
	}

	switch (State)
	{
		case 0:
		{
			if (GfSequentialPlay::HasCommand(GfPlayComType_ReturnTitle, this))
			{
				return true;
			}

			if (not GfSequentialPlay::HasCommand(GfPlayComType_MenuZone, this))
			{
				if (GfSequentialPlay::HasCommand(GfPlayComType_Event, this))
				{
					return true;
				}

				if (not GfPauseManager::IsPause(GfPauseFlag_Play))
				{
					if (GfGameManager::IsFadeClear())
					{
						return true;
					}

					if (GfGameManager::IsEvent(false) and GfGameEvent::IsStop())
					{
						return true;
					}

					if (GfGameEvent::GetPlayEventId() != 41582)
					{
						GfMenuFade::SetFade(1, 0, mm::Col4::Black);
					}

					State = 1;

					GfGameScene::SetForcePlayerTalk(true);
					GfFieldGimmick::StartGmkPopWait();

					return false;
				}
			}

			break;
		}
		case 1:
		{
			if (GfFieldGimmick::IsGmkPopWaiting())
			{
				return false;
			}

			FadeWaitRemaining = GfGameEvent::GetEndFadeInWaitDuration();
			FadeDuration = GfGameEvent::GetEndFadeInDuration();
			State = 2;

			break;
		}
		case 2:
		{
			FadeWaitRemaining -= InUpdateInfo.ElapsedGameTime;

			if (FadeWaitRemaining > 0.0f)
			{
				return false;
			}

			break;
		}
	}

	if (GfGameManager::IsFadeClear())
	{
		return true;
	}

	if (not GfGameParty::IsReadyObj())
	{
		PartyReadyWaitRemaining -= InUpdateInfo.ElapsedGameTime;

		if (PartyReadyWaitRemaining > 0.0f)
		{
			return false;
		}
	}

	MapReadWaitElapsed += InUpdateInfo.ElapsedGameTime;

	if (MapReadWaitElapsed < 5.0f)
	{
		ml::SceneAccSystem SystemAcc;

		if (SystemAcc.IsSeamRead() or SystemAcc.IsShadowCacheRender())
		{
			return false;
		}
	}

	for (uint32 i = 0; i < GF_FADE_PRIO_MAX; ++i)
	{
		GfSmallComFade::Create(i, mm::Math::Trunc(ml::TimeToFrame(FadeDuration)), mm::Col4::Transparent);
	}

	return true;
}
