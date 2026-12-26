#include "SeqManager.h"

#include "CameraManager.h"
#include "Chara.h"
#include "CharaManager.h"
#include "CutsceneSoundManager.h"
#include "DebugManager.h"
#include "EffectManager.h"
#include "EnvManager.h"
#include "FadeManager.h"
#include "FormUtil.h"
#include "FrameManager.h"
#include "LightManager.h"
#include "LipsyncManager.h"
#include "Manager.h"
#include "MemoryManager.h"
#include "ModelStreamManager.h"
#include "MotionStreamManager.h"
#include "MovieManager.h"
#include "MstxtManager.h"
#include "ObjectManager.h"
#include "RandManager.h"
#include "SelectManager.h"
#include "SeManager.h"
#include "SkipManager.h"
#include "TextManager.h"
#include "UIManager.h"
#include "VoiceManager.h"
#include "VolumeManager.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_EVT_listBf.h"
#include "gf/GfBdat_EVT_listBl.h"
#include "gf/GfDataBlade.h"
#include "gf/GfGameEvent.h"
#include "gf/GfInfo.h"
#include "gf/GfManager.h"

#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"

#include "mm/Path.h"

event::SeqManager::SeqManager()
{
}

event::SeqManager::~SeqManager()
{
}

void event::SeqManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_Login:
		{
			Login();

			break;
		}
		case event::MessageType_Logout:
		{
			Logout();
			Clear();

			break;
		}
		case event::MessageType_InitLast:
		{
			Init();

			break;
		}
		case event::MessageType_SetupScene:
		{
			SetupScene();

			break;
		}
		case event::MessageType_SetupSceneEnd:
		{
			CmdStartLoading.End();

			break;
		}
		case event::MessageType_StartScene:
		{
			StartScene();

			break;
		}
		case event::MessageType_EndPage:
		{
			CmdExec.SetEnd();

			break;
		}
		case event::MessageType_End:
		{
			End();

			break;
		}
		case event::MessageType_ClearFirst:
		{
			CmdEndWait.SetClear(true);

			break;
		}
		case event::MessageType_UpdateAlways:
		{
			Update();

			break;
		}
	}
}

void event::SeqManager::Login()
{
	Flags.Clear(event::SeqManagerFlag_VolumeReset);
}

void event::SeqManager::Logout()
{
	ml::SceneAccSystem SystemAcc(event::Manager::Get().GetScene()->GetRenderer(), 0);

	SystemAcc.SetGlassBreak(false, false);
}

void event::SeqManager::Init()
{
	event::Manager& EventManager = event::Manager::Get();

	PhaseName.Clear();
	NextEventId = 0;
	CmdStartLoading.Start();
	Flags.Clear(event::SeqManagerFlag_ModelStream);
	Flags.Clear(event::SeqManagerFlag_MotionStream);
	Flags.Clear(event::SeqManagerFlag_CutsceneSoundPreload);
	Flags.Clear(event::SeqManagerFlag_MoviePreload);
	Flags.Clear(event::SeqManagerFlag_InitialStreaming);
	SetupReuseCounter = 0;
	StartReuseCounter = 0;

	SeqInfo.Setup(EventManager.GetEventName());

	if (not SeqInfo.IsValid())
	{
		return;
	}

	if (not SeqInfo.IsTalk())
	{
		event::ObjectManager::Get().SetCloneMode(true);
	}

	uint32 OffscreenViewIndex = EventManager.GetOffscreenViewIndex();

	if (OffscreenViewIndex != 0)
	{
		event::CharaManager::Get().SetOffscreenMode(true);
		event::CharaManager::Get().SetOffscreenViewIndex(OffscreenViewIndex);
		event::EffectManager::Get().SetOffscreenMode(true);
		event::EffectManager::Get().SetOffscreenViewIndex(OffscreenViewIndex);
		event::CameraManager::Get().SetOffscreenMode(true);
		event::CameraManager::Get().SetOffscreenViewIndex(OffscreenViewIndex);
	}

	uint32 BladeCreateId = EventManager.GetBladeCreateId();

	if (BladeCreateId)
	{
		if (GfAttribute Attribute = GfDataBlade::GetAttribute(BladeCreateId))
		{
			event::EffectManager::Get().SetReplaceMode(true, Attribute);
		}

		if (const char* Voice = GfDataBlade::GetVoice(BladeCreateId))
		{
			if (mm::Math::IsWithin(mm::String::ToInt(Voice), 61, 92))
			{
				event::TextManager::Get().SetReplaceMode(true, Voice);
			}
		}
	}

	if (SeqInfo.IsTalk())
	{
		event::CharaManager::Get().SetAutoTalkMode(true);
	}

	if (not event::FadeManager::Get().IsFadeDisable())
	{
		event::FadeManager::Get().Plan(event::FadePlannerType_StartFadeOut, SeqInfo.GetStartFadeOutEnable(), SeqInfo.GetStartFadeOutDuration(), 0, 0, SeqInfo.GetStartFadeColor());
	}

	if (SeqInfo.IsStory() or SeqInfo.IsCutscene() or SeqInfo.IsMovie() or (SeqInfo.IsField() and SeqInfo.IsVoice()))
	{
		mm::InlineArray<float, event::VolumeCategory_COUNT> ResetVolume;

		ResetVolume[event::VolumeCategory_Bgm] = 1.0f;
		ResetVolume[event::VolumeCategory_Voice] = 1.0f;
		ResetVolume[event::VolumeCategory_Battle] = 1.0f;
		ResetVolume[event::VolumeCategory_Field] = 0.6f;
		ResetVolume[event::VolumeCategory_Gimmick] = 0.6f;
		ResetVolume[event::VolumeCategory_Env] = 0.6f;
		ResetVolume[event::VolumeCategory_Weather] = 0.6f;
		ResetVolume[event::VolumeCategory_EventCutscene] = 1.0f;
		ResetVolume[event::VolumeCategory_EventVoice] = 1.0f;
		ResetVolume[event::VolumeCategory_EventSe] = 1.0f;
		ResetVolume[event::VolumeCategory_Character] = 0.6f;
		ResetVolume[event::VolumeCategory_CharacterNoSlow] = 0.6f;
		ResetVolume[event::VolumeCategory_EnemyVoice] = 1.0f;
		ResetVolume[event::VolumeCategory_NarratorVoice] = 1.0f;

		mm::InlineArray<float, event::VolumeSeamlessCategory_COUNT> SeamlessResetVolume;

		SeamlessResetVolume[event::VolumeSeamlessCategory_Bgm] = 1.0f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Voice] = 1.0f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Battle] = 1.0f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Field] = 0.6f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Gimmick] = 0.6f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Env] = 0.6f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Weather] = 0.6f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_EventVoice] = 1.0f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_EventSe] = 1.0f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_Character] = 0.6f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_CharacterNoSlow] = 0.6f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_EnemyVoice] = 1.0f;
		SeamlessResetVolume[event::VolumeSeamlessCategory_NarratorVoice] = 1.0f;

		mm::InlineArray<float, event::VolumeSkipCategory_COUNT> SkipResetVolume;

		SkipResetVolume[event::VolumeSkipCategory_Bgm] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_Voice] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_Battle] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_Field] = 0.6f;
		SkipResetVolume[event::VolumeSkipCategory_Gimmick] = 0.6f;
		SkipResetVolume[event::VolumeSkipCategory_Env] = 0.6f;
		SkipResetVolume[event::VolumeSkipCategory_Weather] = 0.6f;
		SkipResetVolume[event::VolumeSkipCategory_EventCutscene] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_EventVoice] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_EventSe] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_Character] = 0.6f;
		SkipResetVolume[event::VolumeSkipCategory_CharacterNoSlow] = 0.6f;
		SkipResetVolume[event::VolumeSkipCategory_EnemyVoice] = 1.0f;
		SkipResetVolume[event::VolumeSkipCategory_NarratorVoice] = 1.0f;

		event::VolumeManager::Get().SetResetVolume(&ResetVolume);
		event::VolumeManager::Get().SetSeamlessVolume(true, 0.0f, event::VolumeSeamlessCategoryBitmap::All(), &SeamlessResetVolume);
		event::VolumeManager::Get().SetSkipVolume(true, 0.0f, 15.0f, 15.0f, &SkipResetVolume);
	}
	else if (SeqInfo.IsField())
	{
		event::VolumeManager::Get().SetResetVolume();
		event::VolumeManager::Get().SetSeamlessVolume(true, 0.0f, { event::VolumeSeamlessCategory_Character, event::VolumeSeamlessCategory_CharacterNoSlow });
		event::VolumeManager::Get().SetSkipVolume(true, 0.0f, 15.0f, 15.0f);
	}
	else
	{
		event::VolumeManager::Get().SetResetVolume();
		event::VolumeManager::Get().SetSeamlessVolume(false, 0.0f, event::VolumeSeamlessCategoryBitmap::All());
		event::VolumeManager::Get().SetSkipVolume(false, 0.0f, 15.0f, 15.0f);
	}

	CommandQueue.Clear();

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);

	CommandQueue.Add(&CmdStart, CmdParams);

	if (not Flags.Test(event::SeqManagerFlag_SeamlessNext))
	{
		CmdParams.Args[1].SetBool(SeqInfo.GetStartBgmEnable());
		CmdParams.Args[2].SetInt(SeqInfo.GetStartFadeOutDuration());

		CommandQueue.Add(&CmdStartFadeOut, CmdParams);
	}

	if (uint32 MapJumpId = SeqInfo.GetStartMapJumpId())
	{
		CmdParams.Args[1].SetInt(MapJumpId);

		CommandQueue.Add(&CmdStartAreaJump, CmdParams);
	}

	if (not Flags.Test(event::SeqManagerFlag_SeamlessNext))
	{
		CmdParams.Args[1].SetInt(SeqInfo.GetEventId());

		CommandQueue.Add(&CmdStartNotice, CmdParams);
	}
}

void event::SeqManager::SetupScene()
{
	event::Manager& EventManager = event::Manager::Get();

	CmdStartLoading.Start();

	SeqInfo.Setup(EventManager.GetSceneName());

	if (not SeqInfo.IsValid())
	{
		return;
	}

	const char* MstxtName = SeqInfo.GetMstxtName();

	if (not mm::String::IsEmpty(MstxtName))
	{
		event::MstxtManager::Get().Load(MstxtName);
	}

	if (SeqInfo.IsStory())
	{
		event::LipsyncManager::Get().Load(mm::Path::FindFileName(MstxtName));
	}

	if (SeqInfo.IsStory() or SeqInfo.IsCutscene() or SeqInfo.IsMovie())
	{
		event::EffectManager::Get().Load(SeqInfo.GetName());
	}

	event::FrameManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::CharaManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::EffectManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::CameraManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::LightManager::Get().SetStreamMode(SeqInfo.IsCutscene());

	event::CharaManager::Get().SetUseHood(SeqInfo.IsUseHood());

	if (SeqInfo.IsCutscene())
	{
		if (not Flags.Test(event::SeqManagerFlag_ModelStream))
		{
			event::ModelStreamManager::Get().Setup();
		}

		Flags.Set(event::SeqManagerFlag_ModelStream);

		if (not Flags.Test(event::SeqManagerFlag_MotionStream))
		{
			event::MotionStreamManager::Get().Setup();
		}

		event::MotionStreamManager::Get().LoadStream(EventManager.GetSceneName());

		Flags.Set(event::SeqManagerFlag_MotionStream);
	}

	if (not event::DebugManager::Get().IsReuseDisable() and mm::String::Equals(SeqInfo.GetName(), "bf09370100"))
	{
		event::ModelStreamManager::Get().SetReuseEnable(true);
	}

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		event::ModelStreamManager::Get().SetReuseIndex(SetupReuseCounter++);
	}

	if (SeqInfo.IsCutsceneSound())
	{
		if (not Flags.Test(event::SeqManagerFlag_CutsceneSoundPreload))
		{
			event::CutsceneSoundManager::Get().PreloadAuto(SeqInfo.GetName());

			Flags.Set(event::SeqManagerFlag_CutsceneSoundPreload);
		}
	}

	if (SeqInfo.IsMovie())
	{
		if (not Flags.Test(event::SeqManagerFlag_MoviePreload))
		{
			event::MovieManager::Get().PreloadAuto(SeqInfo.GetName(), false);

			Flags.Set(event::SeqManagerFlag_MoviePreload);
		}
	}

	if (uint32 BladeCreateId = EventManager.GetBladeCreateId())
	{
		event::ModelStreamReplaceInfo ReplaceInfo;

		ReplaceInfo.Resource = GfDataBlade::GetModelResourceName(BladeCreateId);
		ReplaceInfo.GameObjType = event::ModelGameObjType_Blade;
		ReplaceInfo.GameObjId = BladeCreateId;

		event::ModelStreamManager::Get().AddReplaceInfo(ReplaceInfo);
	}

	if (EVT_listBl->IsValidRowId(SeqInfo.GetEventId()))
	{
		if (SeqInfo.GetEventId() < 19059)
		{
			event::SeManager::Get().Load("se_ev_bl_create");
		}
		else
		{
			event::SeManager::Get().Load("dlc_se_ev_bl_create");
		}
	}

	if (const char* LightName = mm::String::NullIfEmpty(SeqInfo.GetLightName()))
	{
		event::LightManager::Get().Load(LightName);
	}

	if (mm::String::Equals(SeqInfo.GetName(), "bf01010100") or mm::String::Equals(SeqInfo.GetName(), "bf01030100"))
	{
		event::UIManager::Get().StartOpeningTelop();
	}

	if (mm::String::Equals(SeqInfo.GetName(), "bf10470100"))
	{
		event::UIManager::Get().OpenStaffroll();
	}

	event::SkipManager::Get().SetSkipFast((SeqInfo.IsStory() or SeqInfo.IsCutscene() or SeqInfo.IsMovie()) and not mm::String::Equals(SeqInfo.GetName(), "bf08030100"));

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);

	CommandQueue.Add(&CmdStartLoading, CmdParams);

	if (SeqInfo.IsTalk())
	{
		CmdParams.Args[1].SetInt(9999);

		CommandQueue.Add(&CmdStartOther, CmdParams);
	}
	else if (SeqInfo.IsField())
	{
		if (uint32 FormationId = SeqInfo.GetCenterFormationId())
		{
			CmdParams.Args[1].SetInt(event::FormUtil::GetReplaceCount(FormationId));

			CommandQueue.Add(&CmdStartOther, CmdParams);
		}
	}
}

void event::SeqManager::StartScene()
{
	event::Manager& EventManager = event::Manager::Get();

	CmdExec.SetStart();
	CmdExec.SetFadeOut(false, 0.0f);

	SeqInfo.Setup(EventManager.GetSceneName());

	if (not SeqInfo.IsValid())
	{
		return;
	}

	if (event::ModelStreamManager::Get().IsReuseEnable())
	{
		event::ModelStreamManager::Get().SetReuseIndex(StartReuseCounter++);
	}

	bool bFadeOut = (SeqInfo.IsTalk() or SeqInfo.IsField()) and SeqInfo.GetEndFadeOutEnable();
	bool bGlassBreak = false;
	bool bGlassBreakWait = false;
	uint32 GlassBreakDuration = 0;

	if (mm::String::Equals(SeqInfo.GetName(), "bf03260100"))
	{
		bGlassBreak = true;
		bGlassBreakWait = false;
		GlassBreakDuration = 32;
	}
	else if (mm::String::Equals(SeqInfo.GetName(), "bf04280100"))
	{
		bGlassBreak = true;
		bGlassBreakWait = true;
		GlassBreakDuration = 62;
	}

	bool bWaitStreaming = false;

	if (SeqInfo.IsField() or SeqInfo.IsStory() or SeqInfo.IsCutscene())
	{
		if (not Flags.Test(event::SeqManagerFlag_InitialStreaming))
		{
			bWaitStreaming = true;
		}
	}

	Flags.Set(event::SeqManagerFlag_InitialStreaming);

	bool bWaitPause = SeqInfo.GetLinkEventId() == 0 and EventManager.GetOffscreenViewIndex() == 0;
	bool bSkipClear = IsSkipClear();
	bool bSyncBgm = false;

	if (not GfManager::IsExecModeTheater())
	{
		if (SeqInfo.GetNextEventId())
		{
			bSyncBgm = bSkipClear;
		}
	}

	bool bResetVolume = false;

	if (Flags.Test(event::SeqManagerFlag_VolumeReset))
	{
		bResetVolume = true;
	}

	Flags.Set(event::SeqManagerFlag_VolumeReset);

	bool bCapture = false;
	uint32 LinkEventId = SeqInfo.GetLinkEventId();

	if (LinkEventId > 0)
	{
		event::SeqInfo LinkSeqInfo;

		LinkSeqInfo.Setup(LinkEventId);

		bCapture = LinkSeqInfo.IsMovie();
	}

	bool bCutsceneSoundFrameAccel = false;
	bool bCpuFrameAccel = false;

	if (SeqInfo.IsCutscene() or event::CutsceneSoundManager::Get().IsPlay())
	{
		bCutsceneSoundFrameAccel = true;
	}

	if (SeqInfo.IsMovie() and not mm::String::Equals(SeqInfo.GetName(), "bf00015001"))
	{
		bCpuFrameAccel = true;
	}

	event::FrameManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::CharaManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::EffectManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::CameraManager::Get().SetStreamMode(SeqInfo.IsCutscene());
	event::LightManager::Get().SetStreamMode(SeqInfo.IsCutscene());

	event::FrameManager::Get().SetCutsceneSoundAccel(bCutsceneSoundFrameAccel);
	event::FrameManager::Get().SetCpuAccel(bCpuFrameAccel);

	event::CharaManager::Get().SetUseHood(SeqInfo.IsUseHood());

	if (SeqInfo.IsCutscene())
	{
		event::MotionStreamManager::Get().ChangeStream(EventManager.GetSceneName());
	}

	event::TextManager::Get().Setup(SeqInfo.IsText());

	const char* MstxtName = SeqInfo.GetMstxtName();

	if (not mm::String::IsEmpty(MstxtName))
	{
		event::MstxtManager::Get().Setup(MstxtName);
	}

	if (SeqInfo.IsTalk())
	{
		event::TextManager::Get().SetAutoTalkMode(true);
	}

	event::CharaManager::Get().SetSeamlessAction(SeqInfo.IsTalk() or SeqInfo.IsField());

	if (SeqInfo.IsStory())
	{
		event::LipsyncManager::Get().SetEvent(mm::Path::FindFileName(MstxtName));
	}

	if (SeqInfo.IsStory() or SeqInfo.IsCutscene() or SeqInfo.IsMovie())
	{
		event::EffectManager::Get().SetEvent(SeqInfo.GetName());
	}

	if (not GfManager::IsExecModeTheater() and EventManager.GetOffscreenViewIndex() != 0)
	{
		event::TextManager::Get().SetBladeNameMode(true);
	}

	if (SeqInfo.IsVoice())
	{
		mm::Str128 Type;
		mm::Str128 Name;

		if (not mm::String::IsEmpty(MstxtName))
		{
			Type = MstxtName;
			Name = MstxtName;

			mm::Path::RemoveFileName(Type);
			mm::Path::RemovePath(Name);
		}

		event::TextManager::Get().SetAutoVoiceMode(true);

		if (Type.Equals("story") or Type.Equals("quest"))
		{
			Type = "sev";
		}

		event::VoiceManager::Get().SetAutoVoiceMode(true, Type, Name);
	}
	else
	{
		event::TextManager::Get().SetAutoVoiceMode(false);
		event::VoiceManager::Get().SetAutoVoiceMode(false, nullptr, nullptr);
	}

	if (not event::FadeManager::Get().IsFadeDisable())
	{
		event::FadeManager::Get().Plan(event::FadePlannerType_StartFadeIn, SeqInfo.GetStartFadeInEnable(), SeqInfo.GetStartFadeInDuration(), SeqInfo.GetStartFadeWait(), 0, mm::Col4::Black);

		uint32 EndFadePriority = 0;

		if (GfManager::IsExecModeTheater() and event::Manager::Get().GetBladeCreateId())
		{
			EndFadePriority = 2;
		}

		event::FadeManager::Get().Plan(event::FadePlannerType_EndFadeOut, SeqInfo.GetEndFadeOutEnable(), SeqInfo.GetEndFadeOutDuration(), 0, EndFadePriority, SeqInfo.GetEndFadeColor());
	}

	if (SeqInfo.IsStory() or SeqInfo.IsCutscene() or SeqInfo.IsMovie())
	{
		if (not bGlassBreak and SeqInfo.GetEndFadeOutEnable())
		{
			CmdExec.SetFadeOut(true, SeqInfo.GetEndFadeOutDuration());
		}
	}

	event::SelectManager::Get().SetTalkMode(SeqInfo.IsTalk());
	event::RandManager::Get().SetTalkMode(SeqInfo.IsTalk());
	event::FrameManager::Get().SetUseStop3D(SeqInfo.IsCutscene() or SeqInfo.IsMovie());

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);

	if (SeqInfo.IsField())
	{
		if (uint32 CenterFormationId = SeqInfo.GetCenterFormationId())
		{
			CmdParams.Args[1].SetInt(CenterFormationId);
			CmdParams.Args[2].SetInt(SeqInfo.GetCenterNpcId());
			CmdParams.Args[3].SetFloat(SeqInfo.GetCenterX());
			CmdParams.Args[4].SetFloat(SeqInfo.GetCenterY());
			CmdParams.Args[5].SetFloat(SeqInfo.GetCenterZ());
			CmdParams.Args[6].SetFloat(SeqInfo.GetCenterRot());

			CommandQueue.Add(&CmdStartFormation, CmdParams);
		}
	}

	if (SeqInfo.GetStartChangeId() >= 1)
	{
		CmdParams.Args[1].SetInt(SeqInfo.GetStartChangeId());

		CommandQueue.Add(&CmdStartChange, CmdParams);
	}

	if (event::EnvManager::Get().HasTransferEnvironment(SeqInfo.GetEventId()))
	{
		CmdParams.Args[1].SetInt(SeqInfo.GetEventId());

		CommandQueue.Add(&CmdStartEnvSeam, CmdParams);
	}

	bool bWaitGimmickPop = bWaitStreaming;

	const char* Clock = SeqInfo.GetClock();
	bool bClockStop = SeqInfo.IsClockStop();
	uint32 Weather = SeqInfo.GetWeather();
	uint32 CloudSea = SeqInfo.GetCloudSea();

	if (not mm::String::IsEmpty(Clock) or bClockStop or Weather or CloudSea)
	{
		CmdParams.Args[1].SetString(Clock);
		CmdParams.Args[2].SetBool(bClockStop);
		CmdParams.Args[3].SetInt(Weather);
		CmdParams.Args[4].SetInt(CloudSea);

		CommandQueue.Add(&CmdStartWeather, CmdParams);
	}
	else
	{
		bWaitGimmickPop = false;
	}

	CmdParams.Args[1].SetBool(bWaitStreaming);
	CmdParams.Args[2].SetBool(bWaitGimmickPop);

	if (SeqInfo.IsMovie())
	{
		CmdParams.Args[3].SetString(SeqInfo.GetName());
	}
	else
	{
		CmdParams.Args[3].SetString("");
	}

	CommandQueue.Add(&CmdStartStreaming, CmdParams);

	CommandQueue.Add(&CmdStartStreamingWait, CmdParams);

	CmdParams.Args[1].SetBool(bWaitPause);
	CmdParams.Args[2].SetBool(bSkipClear and not bFadeOut);
	CmdParams.Args[3].SetBool(bSyncBgm);
	CmdParams.Args[4].SetBool(bResetVolume);
	CmdParams.Args[5].SetBool(bCapture);

	CommandQueue.Add(&CmdExec, CmdParams);

	if (bFadeOut)
	{
		CmdParams.Args[1].SetBool(bSkipClear);

		CommandQueue.Add(&CmdEndFadeOut, CmdParams);
	}

	if (bGlassBreak)
	{
		CmdParams.Args[1].SetBool(bGlassBreakWait);
		CmdParams.Args[2].SetInt(GlassBreakDuration);

		CommandQueue.Add(&CmdEndGlassBreak, CmdParams);
	}

	if (SeqInfo.GetEndChangeId() >= 1)
	{
		CmdParams.Args[1].SetInt(SeqInfo.GetEndChangeId());

		CommandQueue.Add(&CmdEndChange, CmdParams);
	}
}

void event::SeqManager::End()
{
	CmdEndWait.SetClear(false);

	if (not SeqInfo.IsValid())
	{
		return;
	}

	GfGameEvent::SetEndFadeIn(ml::FrameToTime(SeqInfo.GetEndFadeWait()), ml::FrameToTime(SeqInfo.GetEndFadeInDuration()));

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);

	CmdExec.SetEnd();

	CommandQueue.Add(&CmdEndEffect, CmdParams);
	CommandQueue.Add(&CmdEndStream, CmdParams);

	CmdParams.Args[1].SetInt(SeqInfo.GetEventId());

	CommandQueue.Add(&CmdEndWait, CmdParams);

	if (uint32 MapJumpId = SeqInfo.GetEndMapJumpId())
	{
		CmdParams.Args[1].SetInt(MapJumpId);

		CommandQueue.Add(&CmdEndAreaJump, CmdParams);
	}

	uint32 NextId = 0;
	bool bSeamlessNext = false;

	if (not event::DebugManager::Get().IsPlayCancel())
	{
		if (not GfManager::IsExecModeTheater() and NextEventId > 0)
		{
			NextId = NextEventId;
			bSeamlessNext = false;
		}
		else if (GfManager::IsExecModeTheater())
		{
			NextId = SeqInfo.GetNextEventIdTheater();
			bSeamlessNext = true;
		}
		else
		{
			NextId = SeqInfo.GetNextEventId();
			bSeamlessNext = true;
		}
	}

	if (NextId > 0)
	{
		event::SeqInfo NextSeqInfo(NextId);

		mm::Str64 NextName = NextSeqInfo.GetName();

		if (NextSeqInfo.GetLinkEventId() > 0)
		{
			NextName.Append("_link");
		}

		CmdParams.Args[1].SetString(event::MemoryManager::Get().CreatePinnedString(NextName));
		CmdParams.Args[2].SetBool(bSeamlessNext);

		CommandQueue.Add(&CmdPlayNext, CmdParams);
	}

	if (event::EnvManager::Get().HasTransferEnvironment(1))
	{
		CommandQueue.Add(&CmdEndEnvSeam, CmdParams);
	}

	CommandQueue.Add(&CmdEndFadeWait, CmdParams);

	CommandQueue.Add(&CmdEndFadeIn, CmdParams);

	CmdParams.Args[1].SetInt(SeqInfo.GetEventId());

	CommandQueue.Add(&CmdEndNotice, CmdParams);

	CommandQueue.Add(&CmdEnd, CmdParams);
}

void event::SeqManager::Update()
{
	CommandQueue.Update();
}

void event::SeqManager::Clear()
{
	Flags.Clear();
	PhaseName.Clear();
	CommandQueue.Clear();
}

void event::SeqManager::Play(const char* InName)
{
	Clear();

	event::CmdParams CmdParams;

	CmdParams.Args[0].SetPtr(this);
	CmdParams.Args[1].SetString(event::MemoryManager::Get().CreatePinnedString(InName));

	CommandQueue.Add(&CmdPlayStart, CmdParams);
}

void event::SeqManager::SetPhaseName(const char* InName)
{
	PhaseName = InName;
}

void event::SeqManager::SetError()
{
	Flags.Set(event::SeqManagerFlag_Error);
}

void event::SeqManager::SetEnd()
{
	Flags.Set(event::SeqManagerFlag_End);
}

void event::SeqManager::SetStartNewGameWait(bool bInStart)
{
	if (bInStart)
	{
		Flags.Set(event::SeqManagerFlag_StartNewGameWait);
	}
	else
	{
		Flags.Clear(event::SeqManagerFlag_StartNewGameWait);
	}
}

void event::SeqManager::SetSeamlessNext(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::SeqManagerFlag_SeamlessNext);
	}
	else
	{
		Flags.Clear(event::SeqManagerFlag_SeamlessNext);
	}
}

void event::SeqManager::SetNextEvent(uint32 InEventId)
{
	NextEventId = InEventId;
}

bool event::SeqManager::IsError() const
{
	return Flags.Test(event::SeqManagerFlag_Error);
}

bool event::SeqManager::IsEnd() const
{
	return Flags.Test(event::SeqManagerFlag_End);
}

bool event::SeqManager::IsSeamlessNext() const
{
	return Flags.Test(event::SeqManagerFlag_SeamlessNext);
}

bool event::SeqManager::IsStartNewGameWait() const
{
	return Flags.Test(event::SeqManagerFlag_StartNewGameWait);
}

bool event::SeqManager::IsEndWait()
{
	return CommandQueue.GetActiveCommand() == &CmdEndWait;
}

bool event::SeqManager::IsPlayNext() const
{
	return CommandQueue.GetActiveCommand() == &CmdPlayNext;
}

bool event::SeqManager::IsSkipClear() const
{
	if (SeqInfo.GetLinkEventId())
	{
		return false;
	}

	if (GfManager::IsExecModeTheater())
	{
		if (SeqInfo.GetNextEventIdTheater())
		{
			return false;
		}
	}
	else
	{
		if (EVT_listBf->IsValidRowId(SeqInfo.GetEventId()))
		{
			if (SeqInfo.GetNextEventId())
			{
				return false;
			}
		}
		else
		{
			if (mm::String::Equals(SeqInfo.GetName(), "qst202609"))
			{
				return false;
			}
		}
	}

	return true;
}

bool event::SeqManager::IsInitComplete() const
{
	if (CommandQueue.HasCommand(&CmdStartAreaJump))
	{
		return false;
	}

	return true;
}

bool event::SeqManager::IsSetupSceneEndComplete() const
{
	if (CommandQueue.HasCommand(&CmdStartLoading))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdStartOther))
	{
		return false;
	}

	if (event::MstxtManager::Get().IsLoading())
	{
		return false;
	}

	return true;
}

bool event::SeqManager::IsStartSceneComplete() const
{
	if (CommandQueue.HasCommand(&CmdStartFormation))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdStartChange))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdStartEnvSeam))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdStartWeather))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdStartStreaming))
	{
		return false;
	}

	return true;
}

bool event::SeqManager::IsStartPageComplete() const
{
	if (CommandQueue.HasCommand(&CmdStartStreamingWait))
	{
		return false;
	}

	return true;
}

bool event::SeqManager::IsEndPageComplete() const
{
	if (CommandQueue.HasCommand(&CmdExec))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdEndFadeOut))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdEndGlassBreak))
	{
		return false;
	}

	if (CommandQueue.HasCommand(&CmdEndChange))
	{
		return false;
	}

	return true;
}

const event::SeqInfo& event::SeqManager::GetSeqInfo() const
{
	return SeqInfo;
}

void event::SeqManager::SetPrevCategory(event::SeqCategory InCategory)
{
	PrevCategory = InCategory;
}

event::SeqCategory event::SeqManager::GetPrevCategory() const
{
	return PrevCategory;
}
