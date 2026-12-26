#include "TitleMain.h"

#include "TitleStateDestroy.h"
#include "TitleStateLoad.h"
#include "TitleStateMainScreen.h"
#include "TitleStatePlayEvent.h"
#include "TitleStatePlayGame.h"
#include "TitleStateReturnToTitle.h"
#include "TitleStateSelectEvent.h"
#include "TitleStateSelectOption.h"

#include "fw/SoundCommon.h"

#include "gf/GfDataFlags.h"
#include "gf/GfDataUtil.h"
#include "gf/GfMenuManager.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfSaveData.h"
#include "gf/GfSoundManager.h"

#include "ml/MicroThread.h"

void tl::TitleMain::Create()
{
	mm::New<tl::TitleMain>(MM_TAG_ALLOC(fw::Mem_Proc));
}

void tl::TitleMain::Destroy()
{
	mm::Delete(fw::Mem_Proc, This);
}

tl::TitleMain::TitleMain()
	: StateMachine(fw::Mem_Proc)
{
	Initialize();
}

tl::TitleMain::~TitleMain()
{
	Finalize();
}

void tl::TitleMain::Initialize()
{
	CreateSaveBuffers();

	StateMachine.BeginSetup(this, tl::TitleState_COUNT);
	StateMachine.AddState<tl::TitleStateLoad>(tl::TitleState_Load);
	StateMachine.AddState<tl::TitleStateMainScreen>(tl::TitleState_MainScreen);
	StateMachine.AddState<tl::TitleStateSelectEvent>(tl::TitleState_SelectEvent);
	StateMachine.AddState<tl::TitleStateSelectOption>(tl::TitleState_SelectOption);
	StateMachine.AddState<tl::TitleStatePlayGame>(tl::TitleState_PlayGame);
	StateMachine.AddState<tl::TitleStatePlayEvent>(tl::TitleState_PlayEvent);
	StateMachine.AddState<tl::TitleStateReturnToTitle>(tl::TitleState_ReturnToTitle);
	StateMachine.AddState<tl::TitleStateDestroy>(tl::TitleState_Destroy);
	StateMachine.EndSetup();
	StateMachine.SetState(tl::TitleState_Load);

	UpdateMicroGroup = ml::MicroThread::CreateGroup();
	UpdateMicroThread = ml::MicroThread::CreateThread(UpdateMicroGroup, ml::MicroThreadCallback(this, &tl::TitleMain::UpdateMicroThreadEntry), "Title");
}

void tl::TitleMain::Finalize()
{
	GfSoundManager::ReleaseCategoryHandle(FadeMaskSoundCategoryHandle);
	GfSoundManager::ReleaseCategoryHandle(GameSeMaskSoundCategoryHandle);

	bFinalizing = true;

	while (StateMachine.GetState() != tl::TitleState_Destroy)
	{
		Sleep(1);
	}

	StopTitleBgm(0.0f);

	TitleMenu.ExitTitle();

	if (UpdateMicroThread)
	{
		ml::MicroThread::ReleaseThread(UpdateMicroThread);
	}

	if (UpdateMicroGroup)
	{
		ml::MicroThread::ReleaseGroup(UpdateMicroGroup);
	}

	StateMachine.Cleanup();

	DestroySaveBuffers();
}

void tl::TitleMain::Update(const fw::UpdateInfo& InUpdateInfo)
{
	UpdateInfo = InUpdateInfo;

	if (bPlayBgm)
	{
		if (GfSoundManager::GetPtr())
		{
			if (not GfSoundManager::IsPlaying(BgmSoundHandle))
			{
				BgmSoundHandle = GfSoundManager::PlayBgm("stream/bgm/m02.wav", 1.0f, false, fw::SoundCategory_System);
			}
		}
	}

	if (UpdateMicroGroup)
	{
		ml::MicroThread::UpdateGroup(UpdateMicroGroup);

		if (not UpdateMicroThread)
		{
			ml::MicroThread::ReleaseGroup(UpdateMicroGroup);

			UpdateMicroGroup = ml::MICROGROUP();
		}
	}
}

void tl::TitleMain::UpdateMicroThreadEntry()
{
	StateMachine.Update(UpdateInfo);

	while (StateMachine.GetState() != tl::TitleState_Destroy)
	{
		Sleep(1);

		StateMachine.Update(UpdateInfo);
	}

	UpdateMicroThread = ml::MICROTHREAD();
}

void tl::TitleMain::Sleep(uint32 InTicks)
{
	ml::MicroThread::SleepTicks(InTicks);
}

tl::TitleMenu& tl::TitleMain::GetTitleMenu()
{
	return TitleMenu;
}

bool tl::TitleMain::IsReturnToTitle() const
{
	return bReturnToTitle;
}

bool tl::TitleMain::IsFinalizing() const
{
	return bFinalizing;
}

bool tl::TitleMain::IsValidAoc() const
{
	if (SaveBuffer->System.Magic != GF_SAVE_DATA_MAGIC)
	{
		return true;
	}

	return not GfDataUtil::IsInvalidAoc(SaveBuffer->Game);
}

void tl::TitleMain::ReturnToTitle(int32 InSaveIndex)
{
	switch (StateMachine.GetState())
	{
		case tl::TitleState_MainScreen:
		case tl::TitleState_PlayGame:
		case tl::TitleState_PlayEvent:
			bReturnToTitle = true;
			break;
	}

	SetMaskVolumeFade(0.0f, GfManager::IsExecModeTheater() ? 0.0f : 2.0f);
	SetMaskVolumeGameSe(0.0f);
}

void tl::TitleMain::ClearReturnToTitle()
{
	bReturnToTitle = false;
}

void tl::TitleMain::PlayTitleEvent(uint32 InEventId)
{
	TitleEventId = InEventId;

	if (InEventId)
	{
		GfPlayFactory::CreateOneEvent(InEventId);
	}
}

void tl::TitleMain::PlayTitleBgm()
{
	if (BgmSoundHandle)
	{
		return;
	}

	bPlayBgm = true;
}

void tl::TitleMain::StopTitleBgm(float InFade)
{
	if (BgmSoundHandle)
	{
		GfSoundManager::Stop(BgmSoundHandle, InFade);

		BgmSoundHandle = GfSoundHandle();
	}

	bPlayBgm = false;
}

void tl::TitleMain::SetMaskVolumeFade(float InVolume, float InDuration)
{
	if (not FadeMaskSoundCategoryHandle)
	{
		FadeMaskSoundCategoryHandle = GfSoundManager::CreateCategoryHandle();
	}

	if (FadeMaskSoundCategoryHandle)
	{
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_Bgm, InVolume, InDuration);
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_Character, InVolume, InDuration);
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_CharacterNoSlow, InVolume, InDuration);
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_Field, InVolume, InDuration);
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_Env, InVolume, InDuration);
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_Gimmick, InVolume, InDuration);
		GfSoundManager::SetCategoryVolume(FadeMaskSoundCategoryHandle, fw::SoundCategory_Weather, InVolume, InDuration);
	}
}

void tl::TitleMain::SetMaskVolumeGameSe(float InVolume)
{
	if (not GameSeMaskSoundCategoryHandle)
	{
		GameSeMaskSoundCategoryHandle = GfSoundManager::CreateCategoryHandle();
	}

	if (GameSeMaskSoundCategoryHandle)
	{
		GfSoundManager::SetCategoryVolume(GameSeMaskSoundCategoryHandle, fw::SoundCategory_Bgm, InVolume, 0.0f);
		GfSoundManager::SetCategoryVolume(GameSeMaskSoundCategoryHandle, fw::SoundCategory_Character, InVolume, 0.0f);
	}
}

void tl::TitleMain::SetPendingPlayEventParams(const GfEventTheaterParams& InParams)
{
	PendingPlayEventParams = InParams;
}

void tl::TitleMain::SetPlayEventParams(const GfEventTheaterParams& InParams)
{
	PlayEventParams = InParams;
}

const GfEventTheaterParams& tl::TitleMain::GetPendingPlayEventParams() const
{
	return PendingPlayEventParams;
}

const GfEventTheaterParams& tl::TitleMain::GetPlayEventParams() const
{
	return PlayEventParams;
}

GfWeatherType tl::TitleMain::GetEventTheaterWeather(uint32 InEventId) const
{
	if (not SaveBuffer)
	{
		return GfWeatherType_None;
	}

	for (uint32 i = 0; i < mm::CountOf(SaveBuffer->Game.Events); ++i)
	{
		const GfEventData& EventData = SaveBuffer->Game.Events[i];

		if (EventData.EventId == InEventId)
		{
			return (GfWeatherType)EventData.WeatherType;
		}
	}

	return GfWeatherType_None;
}

void tl::TitleMain::CreateSaveBuffers()
{
	if (SaveBuffer)
	{
		mm::Construct(SaveBuffer);
	}
	else
	{
		SaveBuffer = mm::New<GfSaveData>(MM_TAG_ALLOC(ml::Mem_Temp));
	}

	if (OptionsBuffer)
	{
		mm::Construct(OptionsBuffer);
	}
	else
	{
		OptionsBuffer = mm::New<GfOptionsData>(MM_TAG_ALLOC(ml::Mem_Temp));
	}

	GfMenuManager::InitOptionsData(*OptionsBuffer);
}

void tl::TitleMain::DestroySaveBuffers()
{
	mm::SafeDelete(ml::Mem_Temp, SaveBuffer);
	mm::SafeDelete(ml::Mem_Temp, OptionsBuffer);
}

GfSaveData* tl::TitleMain::GetSaveBuffer() const
{
	return SaveBuffer;
}

GfOptionsData* tl::TitleMain::GetOptionsBuffer() const
{
	return OptionsBuffer;
}

uint32 tl::TitleMain::GetChapterIndexFromSaveData() const
{
	if (SaveBuffer->System.Magic != GF_SAVE_DATA_MAGIC)
	{
		return 0;
	}

	uint32 Scenario = GfDataUtil::GetScenario(SaveBuffer->Game);

	if (Scenario == 0)
	{
		return 0;
	}

	return mm::Math::Clamp(Scenario / 1000, GF_CHAPTER_MIN, GF_CHAPTER_MAX);
}

uint32 tl::TitleMain::GetPlayTitleEventId() const
{
	return TitleEventId;
}

tl::TitleState tl::TitleMain::GetTitleState() const
{
	return StateMachine.GetState();
}
