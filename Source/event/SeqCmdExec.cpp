#include "SeqCmdExec.h"

#include "BgmManager.h"
#include "Chara.h"
#include "CutsceneSoundManager.h"
#include "EnvManager.h"
#include "FadeManager.h"
#include "FrameManager.h"
#include "HideManager.h"
#include "LightManager.h"
#include "Manager.h"
#include "MovieManager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "OffscreenManager.h"
#include "OutsiderManager.h"
#include "QuestManager.h"
#include "SeamlessManager.h"
#include "SelectManager.h"
#include "SeqManager.h"
#include "ShakeManager.h"
#include "SkipManager.h"
#include "TextManager.h"
#include "UIManager.h"
#include "VoiceManager.h"
#include "VolumeManager.h"

#include "gf/GfEventManager.h"
#include "gf/GfGamePad.h"
#include "gf/GfInfo.h"
#include "gf/GfManager.h"
#include "gf/GfObjCommon.h"
#include "gf/GfPauseManager.h"
#include "gf/IGfEvent.h"

static constexpr const char* NewGameWaitEventNames[] =
{
	"bf01010100",
	"bf00001001",
	"bf00002001",
	"bf00003001",
	"bf00004001",
	"bf00005001",
	"bf00006001",
	"bf00007001",
	"bf00008001",
	"bf00009001",
	"bf00010001",
	"bf00012001",
	"bf00012002",
	"bf00015001",
	"bf00015002",
	"bf00015003",
	"bf11001001",
	"bf11002001",
};

event::CmdResult event::SeqCmdExec::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();
	bool bWaitPause = InUpdateParams.Params.Args[1].GetBool();
	bool bSkipClear = InUpdateParams.Params.Args[2].GetBool();
	bool bSyncBgm = InUpdateParams.Params.Args[3].GetBool();
	bool bResetVolume = InUpdateParams.Params.Args[4].GetBool();
	const event::SeqInfo& SeqInfo = SeqManager->GetSeqInfo();

	bool bCapture = InUpdateParams.Params.Args[5].GetBool();

	if (InUpdateParams.IterIndex == 0)
	{
		if (not GfManager::IsExecModeTheater())
		{
			for (uint32 i = 0; i < mm::CountOf(NewGameWaitEventNames); ++i)
			{
				if (mm::String::Equals(SeqInfo.GetName(), NewGameWaitEventNames[i]))
				{
					SeqManager->SetStartNewGameWait(true);

					break;
				}
			}
		}

		GfEventManager::CallPlayEvent(GfEventType_EventStartFrame, SeqManager->GetSeqInfo().GetEventId());

		event::ObjectManager::Get().SetActiveObject(nullptr);

		if (not SeqInfo.IsTalk())
		{
			uint32 GroupBitmap = 0;

			mm::Bit::Set(GroupBitmap, event::HideGroup_Driver);
			mm::Bit::Set(GroupBitmap, event::HideGroup_DriverWeapon);
			mm::Bit::Set(GroupBitmap, event::HideGroup_Blade);

			if (not SeqInfo.IsHideEnemy())
			{
				mm::Bit::Set(GroupBitmap, event::HideGroup_Enemy);
				mm::Bit::Set(GroupBitmap, event::HideGroup_EnemyWeapon);
			}

			if (not SeqInfo.IsHideNpc())
			{
				mm::Bit::Set(GroupBitmap, event::HideGroup_Npc);
			}

			if (not SeqInfo.IsHideMob())
			{
				mm::Bit::Set(GroupBitmap, event::HideGroup_Mob);
			}

			mm::Bit::Set(GroupBitmap, event::HideGroup_FieldObj);

			if (not SeqInfo.IsHideMap())
			{
				mm::Bit::Set(GroupBitmap, event::HideGroup_Map);
			}

			mm::Bit::Set(GroupBitmap, event::HideGroup_Collection);
			mm::Bit::Set(GroupBitmap, event::HideGroup_Salvage);
			mm::Bit::Set(GroupBitmap, event::HideGroup_Precious);
			mm::Bit::Set(GroupBitmap, event::HideGroup_TreasureBox);
			mm::Bit::Set(GroupBitmap, event::HideGroup_Jump);
			mm::Bit::Set(GroupBitmap, event::HideGroup_Warp);

			if (not SeqInfo.IsField())
			{
				mm::Bit::Set(GroupBitmap, event::HideGroup_DmgEffect);
				mm::Bit::Set(GroupBitmap, event::HideGroup_DmgSound);
			}

			mm::Bit::Set(GroupBitmap, event::HideGroup_Grave);

			event::HideManager::Get().DefineGroup(GroupBitmap);
			event::HideManager::Get().HideGroup(true);

			mm::InlineVector<uint32, 256> NpcIds;
			mm::InlineVector<uint32, 256> EnemyIds;

			event::ObjectManager::Get().ListObjectIds(NpcIds, GfObjType_Npc, false);
			event::ObjectManager::Get().ListObjectIds(NpcIds, GfObjType_Driver, true);
			event::ObjectManager::Get().ListObjectIds(NpcIds, GfObjType_Blade, true);
			event::ObjectManager::Get().ListObjectIds(EnemyIds, GfObjType_Enemy, false);

			event::HideManager::Get().DefineList(NpcIds.GetData(), NpcIds.GetSize(), EnemyIds.GetData(), EnemyIds.GetSize());
			event::HideManager::Get().HideList(true);
		}

		if ((SeqInfo.IsField() or SeqInfo.IsStory() or SeqInfo.IsCutscene()) and SeqInfo.IsOutsiderEnable())
		{
			event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_RoutedNpc);
			event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_Enemy);
			event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_RoutedEnemy);
			event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_RoutedMapObj);
			event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_RoutedMob);

			switch (SeqInfo.GetOutsiderTarget())
			{
				case 1:
					event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_Mob);
					break;
				case 2:
					event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_Npc);
					event::OutsiderManager::Get().SetTarget(event::OutsiderTargetFlag_Mob);
					break;
			}

			event::OutsiderManager::Get().SetField((event::OutsiderFieldType)SeqInfo.GetOutsiderType(), SeqInfo.GetOutsiderPos(), SeqInfo.GetOutsiderRadius());
			event::OutsiderManager::Get().SetActive(true);
		}

		if (SeqInfo.IsTalk() or SeqInfo.IsField())
		{
			if (event::ObjectCharacter* DefaultCharacterObject = event::ObjectManager::Get().GetDefaultCharacter())
			{
				event::TextManager::Get().SetDefaultTalker(DefaultCharacterObject->GetCharacter());
			}
		}

		if (SeqInfo.IsStory())
		{
			event::ShakeManager::Get().SetIdleShake(true);
		}
		else
		{
			event::ShakeManager::Get().SetIdleShake(false);
		}

		if (event::SkipManager::Get().IsSkipVolume() and not event::SkipManager::Get().IsSkip())
		{
			event::SkipManager::Get().SetSkipVolume(false);
		}

		if (event::CutsceneSoundManager::Get().IsPlay())
		{
			event::CutsceneSoundManager::Get().SetSyncFrameOffset(event::FrameManager::Get().GetTotalFrame() - event::CutsceneSoundManager::Get().GetStartedTotalFrame());
		}

		if (event::MovieManager::Get().IsPlay())
		{
			event::MovieManager::Get().Stop();
		}

		event::UIManager::Get().CloseAvantTitle(0);
		event::UIManager::Get().CloseZoneTelop();

		if (SeqInfo.IsCutsceneSound() and not SeqManager->IsStartNewGameWait())
		{
			event::CutsceneSoundManager::Get().PlayAuto(SeqInfo.GetName());
		}

		if (SeqInfo.IsMovie())
		{
			event::MovieManager::Get().PlayAuto(SeqInfo.GetName(), false, false);
		}

		event::FrameManager::Get().SetCaptureRequested(bCapture);

		if (SeqInfo.IsTalk() or SeqInfo.IsField())
		{
			event::VoiceManager::Get().SetMultipleMode(false);
		}
		else
		{
			event::VoiceManager::Get().SetMultipleMode(true);
		}

		bool bWasStoryCutsceneOrMovie = false;

		switch (SeqManager->GetPrevCategory())
		{
			case event::SeqCategory_Story:
			case event::SeqCategory_Cutscene:
			case event::SeqCategory_Movie:
				bWasStoryCutsceneOrMovie = true;
				break;
		}

		bool bIsStoryCutsceneOrMovie = false;

		if (SeqInfo.IsStory() or SeqInfo.IsCutscene() or SeqInfo.IsMovie())
		{
			bIsStoryCutsceneOrMovie = true;
		}

		if (SeqManager->IsSeamlessNext() and (bWasStoryCutsceneOrMovie != bIsStoryCutsceneOrMovie))
		{
			if (SeqInfo.GetStartBgmEnable())
			{
				event::BgmManager::Get().Clear();
			}
			else
			{
				event::BgmManager::Get().PlayDefault();
			}
		}

		SeqManager->SetPrevCategory(SeqInfo.GetCategory());

		event::BgmManager::Get().SetHandOver(SeqInfo.GetEndBgmEnable());

		if (SeqInfo.GetColorFilterNearId() or SeqInfo.GetColorFilterFarId())
		{
			event::EnvManager::Get().SetColorFilter(event::EnvColorFilterType_FadeIn, SeqInfo.GetColorFilterNearId(), SeqInfo.GetColorFilterFarId(), 0.0f);
		}
		else
		{
			event::EnvManager::Get().SetColorFilter(event::EnvColorFilterType_None, NO_INDEX, NO_INDEX, 0.0f);
		}

		if (SeqInfo.GetTonemapStrength() > 0.0f)
		{
			event::EnvManager::Get().SetTonemap(true, SeqInfo.GetTonemapStrength());
		}

		uint32 CharacterObjectCount = event::ObjectManager::Get().GetCharacterCount();

		for (uint32 i = 0; i < CharacterObjectCount; ++i)
		{
			event::ObjectManager::Get().GetCharacter(i)->GetCharacter()->SetDispJiji(SeqInfo.IsDispJiji());
		}

		bool bHideWeapon = SeqInfo.IsHideWeapon();

		for (uint32 i = 0; i < CharacterObjectCount; ++i)
		{
			for (uint32 j = 0; j < GF_HAND_COUNT; ++j)
			{
				event::ObjectManager::Get().GetCharacter(i)->GetCharacter()->SetHideWeapon(event::CharaWeaponHideType_Event, bHideWeapon, j);
			}
		}

		event::LightManager::Get().Stop();

		if (const char* LightName = mm::String::NullIfEmpty(SeqInfo.GetLightName()))
		{
			event::LightManager::Get().Play(LightName);
		}

		event::LightManager::Get().StopOffscreen();

		for (uint32 i = 1; i < ml::RENDER_VIEW_MAX; ++i)
		{
			if (event::OffscreenManager::Get().IsViewExist(i))
			{
				event::LightManager::Get().PlayOffscreen(i);
			}
		}

		if (SeqInfo.IsTalk() or SeqInfo.IsMovie())
		{
			event::EnvManager::Get().SetAutoResetScene(false);
		}
		else
		{
			event::EnvManager::Get().SetAutoResetScene(true);
		}

		if (SeqInfo.IsField() or SeqInfo.IsStory() or SeqInfo.IsCutscene())
		{
			event::EnvManager::Get().ResetScene();
		}

		event::UIManager::Get().SetLoading(false);

		if (SeqInfo.IsTalk() or SeqInfo.IsField() or mm::String::Equals(SeqInfo.GetName(), "bf08030100"))
		{
			event::SkipManager::Get().SetSkipFast(false);
		}
		else
		{
			event::SkipManager::Get().SetSkipFast(true);
		}

		if (not event::FadeManager::Get().IsFadeDisable())
		{
			event::FadeManager::Get().Request(event::FadePlannerType_StartFadeIn);
		}

		event::VolumeManager::Get().EndSeamlessVolume(SeqInfo.GetStartFadeInDuration());

		if (bResetVolume)
		{
			for (uint32 i = 0; i < event::VolumeCategory_COUNT; ++i)
			{
				event::VolumeManager::Get().ResetCategoryVolume(event::VolumeCategory(i), SeqInfo.GetStartFadeInDuration());
			}
		}

		SkipState = event::SeqExecSkipState_None;

		if (event::SkipManager::Get().IsSkip())
		{
			SkipState = event::SeqExecSkipState_End;
		}

		NoSkipMenuRemaining = -1.0f;
		bReadNextSeam = false;

		SeqManager->SetPhaseName("exec");
	}

	if (SeqManager->IsStartNewGameWait() and InUpdateParams.IterIndex > 0)
	{
		if (event::UIManager::Get().StartNewGameWait())
		{
			SeqManager->SetStartNewGameWait(false);

			if (SeqInfo.IsCutsceneSound())
			{
				event::CutsceneSoundManager::Get().PlayAuto(SeqInfo.GetName());
			}
		}
	}

	bool bUIOpen = event::SelectManager::Get().IsActive()
		or event::QuestManager::Get().IsActive()
		or event::UIManager::Get().IsCommonUI()
		or event::UIManager::Get().IsFieldSkill()
		or event::UIManager::Get().IsShop()
		or event::UIManager::Get().IsMoneySelect()
		or event::UIManager::Get().IsExpSelect()
		or event::UIManager::Get().IsGetItem()
		or event::UIManager::Get().IsPneumaNameSelect()
		or event::UIManager::Get().IsNewGameWait()
		or event::UIManager::Get().IsMinigame()
		or event::UIManager::Get().IsBattleChallengeUI()
		or event::UIManager::Get().IsNamedUI();

	static constexpr const char* UnpausableEventNames[] =
	{
		"bf10470100",
		"bf10480100",
		"bf10500100",
		"bf11870100",
		"bf11900100",
		"campfev001",
	};

	switch (SkipState)
	{
		case event::SeqExecSkipState_None:
		{
			if (not bUIOpen and not bEnd and NoSkipMenuRemaining < 0.0f and not SeqInfo.IsTalk())
			{
				if (not event::SkipManager::Get().IsSkip())
				{
					if (not event::MovieManager::Get().IsPersistScreen() and GfGamePad::IsEventPause())
					{
						bool bUnpausable = false;

						for (uint32 i = 0; i < mm::CountOf(UnpausableEventNames); ++i)
						{
							if (mm::String::Equals(SeqInfo.GetName(), UnpausableEventNames[i]))
							{
								bUnpausable = true;

								break;
							}
						}

						if (not bUnpausable)
						{
							SkipState = event::SeqExecSkipState_Start;
						}
					}
				}
			}

			break;
		}
		case event::SeqExecSkipState_Start:
		{
			if (bUIOpen or bEnd)
			{
				event::UIManager::Get().CloseSkip();

				SkipState = event::SeqExecSkipState_None;

				break;
			}

			bool bResult = false;

			if (event::UIManager::Get().OpenSkip(bResult))
			{
				if (bResult)
				{
					event::SkipManager::Get().SetSkipVolume(true);
					event::FadeManager::Get().PlayEventSkip(true, 30);

					SkipState = event::SeqExecSkipState_Fade;
				}
				else
				{
					NoSkipMenuRemaining = 35.0f;
					SkipState = event::SeqExecSkipState_None;
				}
			}

			break;
		}
		case event::SeqExecSkipState_Fade:
		{
			if (not event::FadeManager::Get().IsFadingEventSkip())
			{
				event::SkipManager::Get().SetSkip(true);

				SkipState = event::SeqExecSkipState_End;
			}

			break;
		}
		case event::SeqExecSkipState_End:
		{
			if (not event::SkipManager::Get().IsSkip())
			{
				event::FadeManager::Get().PlayEventSkip(false, 30);

				SkipState = event::SeqExecSkipState_None;
			}

			break;
		}
	}

	if (NoSkipMenuRemaining >= 0.0f)
	{
		NoSkipMenuRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());
	}

	if (SeqInfo.IsStory() or SeqInfo.IsCutscene())
	{
		if (not bReadNextSeam)
		{
			if (event::FrameManager::Get().GetPageIndex() >= event::Manager::Get().GetPageCount())
			{
				if (not event::SeamlessManager::Get().IsFramePointActive())
				{
					event::SeamlessManager::Get().ReadNextPoint(event::Manager::Get().GetSceneName());

					bReadNextSeam = true;
				}
			}
		}
	}

	if (bFadeOut)
	{
		if (event::FrameManager::Get().GetPageIndex() >= event::Manager::Get().GetPageCount())
		{
			float FadeOutStartFrame = event::FrameManager::Get().GetMaxFrame() - FadeOutDuration;

			if (event::FrameManager::Get().GetFrame() >= FadeOutStartFrame)
			{
				event::FadeManager::Get().Request(event::FadePlannerType_EndFadeOut);
				event::VolumeManager::Get().StartSeamlessVolume(SeqInfo.GetEndFadeOutDuration());

				bFadeOut = false;
			}
		}
	}

	if (bCapture and event::FrameManager::Get().IsCapture())
	{
		event::MovieManager::Get().SetPersistScreen(true);
	}

	if (not bEnd or SkipState == event::SeqExecSkipState_Fade)
	{
		return event::CmdResult_Stop;
	}

	if (event::FadeManager::Get().IsFading())
	{
		return event::CmdResult_Stop;
	}

	if (event::UIManager::Get().IsChapterTelop())
	{
		return event::CmdResult_Stop;
	}

	if (event::FrameManager::Get().IsAnyPause())
	{
		event::FrameManager::Get().PauseClearAll();
	}

	if (bWaitPause and GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		return event::CmdResult_Stop;
	}

	if (bSyncBgm and SkipState == event::SeqExecSkipState_End)
	{
		if (event::BgmManager::Get().IsPlay())
		{
			event::BgmManager::Get().SetSyncFrame(event::FrameManager::Get().GetTotalFrame() - event::BgmManager::Get().GetStartedTotalFrame());
		}
	}

	if (event::SkipManager::Get().IsSkip())
	{
		event::BgmManager::Get().CancelOvertime();
	}

	if (bSkipClear and not GfManager::IsExecModeTheater())
	{
		event::FadeManager::Get().PlayEventSkip(false, 30);
		event::SkipManager::Get().SetSkip(false);
	}

	if (uint32 EnvSeamEventId = SeqInfo.GetEnvSeamEventId())
	{
		event::EnvManager::Get().SaveTransferEnvironment(EnvSeamEventId);
	}

	return event::CmdResult_Done;
}

void event::SeqCmdExec::SetStart()
{
	bEnd = false;
}

void event::SeqCmdExec::SetEnd()
{
	bEnd = true;
}

void event::SeqCmdExec::SetFadeOut(bool bInFadeOut, float InDuration)
{
	bFadeOut = bInFadeOut;
	FadeOutDuration = InDuration;
}
