#include "Manager.h"

#include "AlphaManager.h"
#include "BgmManager.h"
#include "CameraManager.h"
#include "CharaManager.h"
#include "CpuManager.h"
#include "CutsceneSoundManager.h"
#include "DataManager.h"
#include "DebugManager.h"
#include "DepthOfFieldManager.h"
#include "EffectManager.h"
#include "EnvManager.h"
#include "FadeManager.h"
#include "FrameManager.h"
#include "HideManager.h"
#include "LightManager.h"
#include "LipsyncManager.h"
#include "LodManager.h"
#include "MemoryManager.h"
#include "ModelManager.h"
#include "ModelStreamManager.h"
#include "MotionStreamManager.h"
#include "MovieManager.h"
#include "MstxtManager.h"
#include "ObjectManager.h"
#include "OffscreenManager.h"
#include "OutsiderManager.h"
#include "QuestManager.h"
#include "RandManager.h"
#include "ResourceManager.h"
#include "ScheduleManager.h"
#include "ScriptPlugin.h"
#include "ScriptPluginBgm.h"
#include "ScriptPluginCamera.h"
#include "ScriptPluginCharacter.h"
#include "ScriptPluginEffect.h"
#include "ScriptPluginEnv.h"
#include "ScriptPluginEx.h"
#include "ScriptPluginLight.h"
#include "ScriptPluginMap.h"
#include "ScriptPluginMovie.h"
#include "ScriptPluginObject.h"
#include "ScriptPluginPay.h"
#include "ScriptPluginPost.h"
#include "ScriptPluginRand.h"
#include "ScriptPluginSe.h"
#include "ScriptPluginSelect.h"
#include "ScriptPluginSetup.h"
#include "ScriptPluginStatus.h"
#include "ScriptPluginText.h"
#include "ScriptPluginUI.h"
#include "ScriptPluginVoice.h"
#include "ScriptPluginVolume.h"
#include "SeamlessManager.h"
#include "SelectManager.h"
#include "SeManager.h"
#include "SeqManager.h"
#include "ShakeManager.h"
#include "SkipManager.h"
#include "StatusManager.h"
#include "TextManager.h"
#include "UIManager.h"
#include "VoiceManager.h"
#include "VolumeManager.h"

#include "fw/Language.h"

#include "gf/GfDataEvent.h"
#include "gf/GfEventManager.h"
#include "gf/GfGameEvent.h"
#include "gf/IGfEvent.h"

#include "ml/WorkCpu.h"

void event::Manager::Create(ml::Scene* InScene)
{
	Destroy();

	mm::New<event::Manager>(MM_TAG_ALLOC(GfGameEvent::GetMem()), InScene);
}

void event::Manager::Destroy()
{
	mm::Delete(GfGameEvent::GetMem(), This);
}

event::Manager::Manager(ml::Scene* InScene)
{
	Scene = InScene;

	event::RegisterPlugin();
	event::RegisterPluginBgm();
	event::RegisterPluginCharacter();
	event::RegisterPluginCamera();
	event::RegisterPluginEffect();
	event::RegisterPluginEnv();
	event::RegisterPluginEx();
	event::RegisterPluginLight();
	event::RegisterPluginMap();
	event::RegisterPluginMovie();
	event::RegisterPluginObject();
	event::RegisterPluginPay();
	event::RegisterPluginPost();
	event::RegisterPluginRand();
	event::RegisterPluginSe();
	event::RegisterPluginSelect();
	event::RegisterPluginSetup();
	event::RegisterPluginStatus();
	event::RegisterPluginText();
	event::RegisterPluginUI();
	event::RegisterPluginVoice();
	event::RegisterPluginVolume();

	ml::WorkCpu::AddBackgroundListener(this);

	event::MemoryManager::Get().Create();
	event::ShakeManager::Get().Create();

	Managers.Add(event::MemoryManager::GetPtr());
	Managers.Add(event::DataManager::GetPtr());
	Managers.Add(event::SkipManager::GetPtr());
	Managers.Add(event::CpuManager::GetPtr());
	Managers.Add(event::FrameManager::GetPtr());
	Managers.Add(event::RandManager::GetPtr());
	Managers.Add(event::TextManager::GetPtr());
	Managers.Add(event::SelectManager::GetPtr());
	Managers.Add(event::ObjectManager::GetPtr());
	Managers.Add(event::CharaManager::GetPtr());
	Managers.Add(event::EffectManager::GetPtr());
	Managers.Add(event::CameraManager::GetPtr());
	Managers.Add(event::ShakeManager::GetPtr());
	Managers.Add(event::SeamlessManager::GetPtr());
	Managers.Add(event::LightManager::GetPtr());
	Managers.Add(event::ModelManager::GetPtr());
	Managers.Add(event::OffscreenManager::GetPtr());
	Managers.Add(event::HideManager::GetPtr());
	Managers.Add(event::LodManager::GetPtr());
	Managers.Add(event::ScheduleManager::GetPtr());
	Managers.Add(event::StatusManager::GetPtr());
	Managers.Add(event::QuestManager::GetPtr());
	Managers.Add(event::UIManager::GetPtr());
	Managers.Add(event::EnvManager::GetPtr());
	Managers.Add(event::FadeManager::GetPtr());
	Managers.Add(event::ResourceManager::GetPtr());
	Managers.Add(event::MstxtManager::GetPtr());
	Managers.Add(event::ModelStreamManager::GetPtr());
	Managers.Add(event::MotionStreamManager::GetPtr());
	Managers.Add(event::OutsiderManager::GetPtr());
	Managers.Add(event::AlphaManager::GetPtr());
	Managers.Add(event::VoiceManager::GetPtr());
	Managers.Add(event::CutsceneSoundManager::GetPtr());
	Managers.Add(event::BgmManager::GetPtr());
	Managers.Add(event::SeManager::GetPtr());
	Managers.Add(event::VolumeManager::GetPtr());
	Managers.Add(event::MovieManager::GetPtr());
	Managers.Add(event::LipsyncManager::GetPtr());
	Managers.Add(event::DebugManager::GetPtr());
	Managers.Add(event::DepthOfFieldManager::GetPtr());
	Managers.Add(event::SeqManager::GetPtr());
}

event::Manager::~Manager()
{
	event::ScheduleManager::Get().Destroy();
	event::ShakeManager::Get().Destroy();
	event::MemoryManager::Get().Destroy();

	ml::WorkCpu::RemoveBackgroundListener(this);
}

void event::Manager::IWorkBackground_SetBackground(bool bInBackground)
{
	event::CpuManager::Get().SetBackground(bInBackground);
}

void event::Manager::Update()
{
	if (StateFlags.Test(event::ManagerStateFlag_Init))
	{
		ExecMessage(event::MessageType_Update);
	}

	ExecMessage(event::MessageType_UpdateAlways);

	if (StateFlags.Test(event::ManagerStateFlag_Init))
	{
		if (event::SeqManager::Get().IsEndWait() and not event::ResourceManager::Get().IsLoading())
		{
			ExecMessage(event::MessageType_ClearFirst);
			ExecMessage(event::MessageType_ClearLast);

			Clear();
		}
	}

	if (Flags.Test(event::ManagerFlag_Play))
	{
		if (event::SeqManager::Get().IsError())
		{
			ExecMessage(event::MessageType_Logout);

			Clear();
			ClearAlways();

			Flags.Set(event::ManagerFlag_Error);
		}

		if (event::SeqManager::Get().IsEnd())
		{
			ExecMessage(event::MessageType_Logout);

			ClearAlways();
		}
	}
}

void event::Manager::Tail()
{
	if (StateFlags.Test(event::ManagerStateFlag_Init))
	{
		ExecMessage(event::MessageType_Tail);
	}

	ExecMessage(event::MessageType_TailAlways);
}

void event::Manager::Render()
{
}

void event::Manager::ExecMessage(event::MessageType InType)
{
	for (event::IManager* Manager : Managers)
	{
		Manager->IManager_OnMessage(InType);
	}
}

void event::Manager::Clear()
{
	StateFlags.Clear();
	TalkNpcObjHandle = GfObjHandle();
	TalkNpcId = 0;
	TalkNpcTurnType = 0;
	OffscreenViewIndex = 0;
	BladeCreateId = 0;
	LanguageMode = event::LanguageMode_Any;
}

void event::Manager::ClearAlways()
{
	Flags.Clear(event::ManagerFlag_Play);
}

bool event::Manager::Init(const char* InName)
{
	if (not StateFlags.Test(event::ManagerStateFlag_Init))
	{
		StateFlags.Clear();
		EventName = InName;
		SceneName = InName;

		GfEventManager::CallPlayEvent(GfEventType_EventInit, GfDataEvent::GetEventId(InName));

		if (not event::SeqManager::Get().IsPlayNext())
		{
			ExecMessage(event::MessageType_Login);
		}

		ExecMessage(event::MessageType_InitFirst);
		ExecMessage(event::MessageType_InitLast);

		Flags.Set(event::ManagerFlag_Play);
		StateFlags.Set(event::ManagerStateFlag_Init);
	}

	if (not event::SeqManager::Get().IsInitComplete())
	{
		return false;
	}

	return true;
}

bool event::Manager::SetupScene(const char* InName)
{
	SceneName = InName;

	ExecMessage(event::MessageType_SetupScene);

	return true;
}

bool event::Manager::SetupSceneEnd()
{
	if (not StateFlags.Test(event::ManagerStateFlag_SceneSetup))
	{
		ExecMessage(event::MessageType_SetupSceneEnd);

		StateFlags.Set(event::ManagerStateFlag_SceneSetup);
	}

	if (not event::SeqManager::Get().IsSetupSceneEndComplete())
	{
		return false;
	}

	StateFlags.Clear(event::ManagerStateFlag_SceneSetup);

	return true;
}

bool event::Manager::StartScene(const char* InName, uint32 InPageCount)
{
	if (not StateFlags.Test(event::ManagerStateFlag_SceneStart))
	{
		SceneName = InName;
		PageCount = InPageCount;

		ExecMessage(event::MessageType_StartScene);

		StateFlags.Set(event::ManagerStateFlag_SceneStart);
	}

	if (not event::SeqManager::Get().IsStartSceneComplete())
	{
		return false;
	}

	StateFlags.Clear(event::ManagerStateFlag_SceneStart);

	return true;
}

bool event::Manager::StartPage(const char* InName, uint32 InIndex, float InMaxFrame)
{
	if (not StateFlags.Test(event::ManagerStateFlag_PageStart))
	{
		ExecMessage(event::MessageType_StartPage);

		event::FrameManager::Get().SetPageInfo(InName, InIndex, InMaxFrame);

		StateFlags.Set(event::ManagerStateFlag_PageStart);
	}

	if (not event::SeqManager::Get().IsStartPageComplete())
	{
		return false;
	}

	StateFlags.Clear(event::ManagerStateFlag_PageStart);

	return true;
}

bool event::Manager::EndScene()
{
	if (not StateFlags.Test(event::ManagerStateFlag_PageEnd))
	{
		ExecMessage(event::MessageType_EndPage);

		StateFlags.Set(event::ManagerStateFlag_PageEnd);
	}

	if (not event::SeqManager::Get().IsEndPageComplete())
	{
		return false;
	}

	ExecMessage(event::MessageType_EndScene);

	StateFlags.Clear(event::ManagerStateFlag_PageEnd);

	return true;
}

bool event::Manager::End()
{
	if (not Flags.Test(event::ManagerFlag_Play))
	{
		return true;
	}

	if (not StateFlags.Test(event::ManagerStateFlag_End))
	{
		ExecMessage(event::MessageType_End);

		StateFlags.Set(event::ManagerStateFlag_End);
	}

	if (not StateFlags.Test(event::ManagerStateFlag_Init))
	{
		StateFlags.Clear(event::ManagerStateFlag_End);

		return true;
	}

	return false;
}

void event::Manager::Play(const char* InName, GfObjHandle InTalkNpcObjHandle, uint32 InTalkNpcId, uint32 InTalkNpcTurnType, uint32 InOffscreenViewIndex, uint32 InBladeCreateId)
{
	TalkNpcObjHandle = InTalkNpcObjHandle;
	TalkNpcId = InTalkNpcId;
	TalkNpcTurnType = InTalkNpcTurnType;
	OffscreenViewIndex = InOffscreenViewIndex;
	BladeCreateId = InBladeCreateId;
	LanguageMode = event::LanguageMode_Any;

	if (not Flags.Test(event::ManagerFlag_Play))
	{
		event::SeqManager::Get().Play(InName);
	}

	Flags.Clear(event::ManagerFlag_Error);
	Flags.Set(event::ManagerFlag_Play);
}

void event::Manager::Stop()
{
	if (not Flags.Test(event::ManagerFlag_Play))
	{
		return;
	}

	event::DebugManager::Get().PlayCancel();

	End();
}

void event::Manager::FinishNewGameWait()
{
	event::UIManager::Get().FinishNewGameWait();
}

void event::Manager::SetLanguageMode(event::LanguageMode InMode)
{
	LanguageMode = InMode;
}

bool event::Manager::CheckLanguageMode() const
{
	switch (LanguageMode)
	{
		case event::LanguageMode_Japanese:
			return fw::Language::GetVoiceLanguage() == fw::LanguageType_JP;
		case event::LanguageMode_English:
			return fw::Language::GetVoiceLanguage() == fw::LanguageType_GB;
	}

	return true;
}

bool event::Manager::IsPlay() const
{
	return Flags.Test(event::ManagerFlag_Play);
}

ml::Scene* event::Manager::GetScene() const
{
	return Scene;
}

const char* event::Manager::GetEventName() const
{
	return EventName;
}

const char* event::Manager::GetSceneName() const
{
	return SceneName;
}

uint32 event::Manager::GetPageCount() const
{
	return PageCount;
}

uint32 event::Manager::GetOffscreenViewIndex() const
{
	return OffscreenViewIndex;
}

uint32 event::Manager::GetBladeCreateId() const
{
	return BladeCreateId;
}

GfObjHandle event::Manager::GetTalkNpcObjHandle() const
{
	return TalkNpcObjHandle;
}

uint32 event::Manager::GetTalkNpcTurnType() const
{
	return TalkNpcTurnType;
}

uint32 event::Manager::GetTalkNpcId() const
{
	return TalkNpcId;
}
