#include "Framework.h"

#include "AnimationManager.h"
#include "Applet.h"
#include "AssetManager.h"
#include "BdatManager.h"
#include "CameraManager.h"
#include "ColiManager.h"
#include "DynamicsManager.h"
#include "EffectManager.h"
#include "LayerManager.h"
#include "ManagerRegistry.h"
#include "MessageManager.h"
#include "ModelManager.h"
#include "MovieManager.h"
#include "NaviManager.h"
#include "PadManager.h"
#include "ResourceManager.h"
#include "ScriptManager.h"
#include "SensorManager.h"
#include "SoundManager.h"
#include "TransformManager.h"
#include "UpdatableObjManager.h"
#include "WindManager.h"

#include "ml/DeviceFile.h"
#include "ml/DrManager.h"
#include "ml/Scene.h"
#include "ml/WorkCpu.h"

#include "mm/Threading.h"
#include "mm/ThreadPool.h"

fw::Framework::Framework()
{
	mm::ThreadPoolParams ThreadPoolParams;

	ThreadPoolParams.CpuBitmap = 0x3;
	ThreadPoolParams.ThreadPriority = mm::ThreadPriority_Normal;
	ThreadPoolParams.BatchSize = 2;

	ThreadPool = mm::New<mm::ThreadPool>(MM_TAG_ALLOC(fw::Mem_Proc), ThreadPoolParams, fw::Mem_Proc);
}

fw::Framework::~Framework()
{
	Finalize();

	mm::Delete(fw::Mem_Proc, ThreadPool);
}

void fw::Framework::Initialize(const fw::FrameworkParams& InParams, ml::Scene* InScene)
{
	Params = InParams;
	Scene = InScene;

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		Layers[i] = fw::Layer();
	}

	UpdateInfo = fw::UpdateInfo(ml::FrameToTime(1.0f));

	mm::ThreadRand::Seed(mm::Time::GetNowTicks());

	CreateMemory();
	CreateManagers();

	if (ml::DeviceFile::CheckSync("bdat/jp.bin"))
	{
		fw::Language::SetVoiceLanguage(fw::LanguageType_JP);
	}

	fw::BdatManager::LoadArchive(0, fw::Mem_Proc, "common.bdat");
	fw::BdatManager::LoadArchive(1, fw::Mem_Proc, "common_ms.bdat");

	if (Params.bThreadColi)
	{
		bThreadColiExit = false;
		ColiThread = mm::Thread::Create(fw::Mem_Proc, "ColiThread", true, mm::ThreadCallback(this, &fw::Framework::ColiThreadEntry), 0x10000, mm::Threading::GetCpu(1), mm::ThreadPriority_Normal);
	}

	State = fw::FrameworkState_Initializing;
}

void fw::Framework::Finalize()
{
	if (ColiThread)
	{
		WaitColiThread();

		bThreadColiExit = true;
		ColiThreadStartEvent.SetSignaled(true);
		ColiThread->Join();

		mm::SafeRelease(ColiThread);
	}

	DestroyManagers();
	DestroyMemory();
}

void fw::Framework::BeginFrame()
{
	if (bDebugPause)
	{
		UpdateInfo = fw::UpdateInfo(0.0f, 0.0f);

		for (fw::Layer& Layer : Layers)
		{
			Layer.UpdateSpeed = 0.0f;
			Layer.bPause = true;
			Layer.GameUpdateSpeed = 0.0f;
		}
	}
	else
	{
		float ElapsedTime = DebugPauseStepCount != NO_INDEX ? ml::FrameToTime(1.0f) : ml::WorkCpu::GetFrameElapsedTime();

		UpdateInfo = fw::UpdateInfo(ElapsedTime, UpdateSpeed);

		for (fw::Layer& Layer : Layers)
		{
			Layer.UpdateSpeed = Layer.PendingUpdateSpeed;
			Layer.bPause = Layer.bPendingPause;
			Layer.GameUpdateSpeed = Layer.UpdateSpeed * UpdateInfo.GameUpdateSpeed;
		}
	}

	if (mm::OneOf(State, fw::FrameworkState_Initialized, fw::FrameworkState_Ready, fw::FrameworkState_Finalizing))
	{
		if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
		{
			SoundManager->Update(UpdateInfo);
		}
	}
}

void fw::Framework::EndFrame()
{
	if (DebugPauseStepCount != NO_INDEX)
	{
		--DebugPauseStepCount;

		SetDebugPause(DebugPauseStepCount == NO_INDEX);
	}
}

void fw::Framework::PreUpdate()
{
	if (State < fw::FrameworkState_Initialized or State > fw::FrameworkState_Finalizing)
	{
		return;
	}

	if (Applet)
	{
		Applet->PreUpdate(UpdateInfo);
	}
}

void fw::Framework::Update()
{
	if (State < fw::FrameworkState_Initialized or State > fw::FrameworkState_Finalizing)
	{
		return;
	}

	if (fw::ResourceManager* ResourceManager = fw::ResourceManager::GetPtr())
	{
		ResourceManager->Update(UpdateInfo);
	}

	if (fw::ScriptManager* ScriptManager = fw::ScriptManager::GetPtr())
	{
		ScriptManager->Update(UpdateInfo);
	}

	if (fw::BdatManager* BdatManager = fw::BdatManager::GetPtr())
	{
		BdatManager->Update(UpdateInfo);
	}

	if (Applet and State == fw::FrameworkState_Ready)
	{
		Applet->Update(UpdateInfo);
	}

	if (fw::ColiManager* ColiManager = fw::ColiManager::GetPtr())
	{
		ColiManager->Update();
	}

	if (fw::NaviManager* NaviManager = fw::NaviManager::GetPtr())
	{
		NaviManager->Update();
	}

	if (fw::WindManager* WindManager = fw::WindManager::GetPtr())
	{
		WindManager->Update(UpdateInfo);
	}

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		fw::Layer& Layer = Layers[i];
		fw::UpdateInfo LayerUpdateInfo = fw::UpdateInfo(UpdateInfo.ElapsedRealTime, Layer.GameUpdateSpeed);
		uint32 LayerFlag = 1U << i;

		if (Layer.bPause)
		{
			if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
			{
				AnimationManager->ApplyPose(LayerFlag);
			}
		}
		else
		{
			if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
			{
				AnimationManager->UpdateControls(LayerUpdateInfo, LayerFlag);
			}

			if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
			{
				SensorManager->UpdateBeforeGame(LayerUpdateInfo, LayerFlag);
			}

			if (fw::UpdatableObjManager* UpdatableObjManager = fw::UpdatableObjManager::GetPtr())
			{
				UpdatableObjManager->Update(LayerUpdateInfo, LayerFlag);
			}

			if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
			{
				AnimationManager->SamplePose(LayerFlag);
			}

			if (fw::SensorManager* SensorManager = fw::SensorManager::GetPtr())
			{
				SensorManager->UpdateAfterAnimation(LayerUpdateInfo, LayerFlag);
			}

			if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
			{
				AnimationManager->SolveIk(LayerUpdateInfo, LayerFlag);
			}

			if (fw::DynamicsManager* DynamicsManager = fw::DynamicsManager::GetPtr())
			{
				DynamicsManager->UpdateCollision(LayerFlag);
				DynamicsManager->UpdateDynamics(LayerUpdateInfo, LayerFlag);
			}

			if (fw::AnimationManager* AnimationManager = fw::AnimationManager::GetPtr())
			{
				AnimationManager->ApplyPose(LayerFlag);
				AnimationManager->ApplyAfterModifyPose(LayerFlag);
			}

			if (fw::TransformManager* TransformManager = fw::TransformManager::GetPtr())
			{
				TransformManager->Update(LayerFlag);
			}

			if (fw::ModelManager* ModelManager = fw::ModelManager::GetPtr())
			{
				ModelManager->Update(LayerUpdateInfo, LayerFlag);
			}

			if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
			{
				EffectManager->UpdateLayer(LayerUpdateInfo, LayerFlag);
			}

			if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
			{
				SoundManager->UpdateLayer(LayerFlag);
			}
		}
	}

	if (Applet and State == fw::FrameworkState_Ready)
	{
		Applet->UpdateAfterLayer(UpdateInfo);
	}

	for (uint32 i = 0; i < fw::LAYER_MAX; ++i)
	{
		fw::Layer& Layer = Layers[i];
		fw::UpdateInfo LayerUpdateInfo = fw::UpdateInfo(UpdateInfo.ElapsedRealTime, Layer.GameUpdateSpeed);
		uint32 LayerFlag = 1U << i;

		if (Layer.bPause)
		{
			LayerUpdateInfo.GameUpdateSpeed = 0.0f;
		}

		if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
		{
			EffectManager->PostUpdateLayer(LayerUpdateInfo, LayerFlag);
		}
	}

	if (fw::UpdatableObjManager* UpdatableObjManager = fw::UpdatableObjManager::GetPtr())
	{
		UpdatableObjManager->AfterUpdate((1ULL << fw::LAYER_MAX) - 1);
	}

	if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
	{
		EffectManager->Update(UpdateInfo);
	}

	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		CameraManager->Update(UpdateInfo);
	}

	if (fw::MovieManager* MovieManager = fw::MovieManager::GetPtr())
	{
		MovieManager->Update(UpdateInfo);
	}

	if (fw::MessageManager* MessageManager = fw::MessageManager::GetPtr())
	{
		MessageManager->Update(UpdateInfo);
	}
}

void fw::Framework::PostUpdate()
{
	if (State < fw::FrameworkState_Initialized or State > fw::FrameworkState_Finalizing)
	{
		return;
	}

	if (Applet)
	{
		Applet->PostUpdate(UpdateInfo);
	}

	if (not Params.bThreadColi)
	{
		if (fw::ColiManager* ColiManager = fw::ColiManager::GetPtr())
		{
			ColiManager->PostUpdate();
		}
	}
}

void fw::Framework::StartColiThread(const fw::UpdateInfo& InUpdateInfo)
{
	if (ColiThread)
	{
		MM_ASSERT(not bColiThreadStart);

		bColiThreadStart = true;
		ColiThreadStartEvent.SetSignaled(true);
	}
}

void fw::Framework::WaitColiThread()
{
	if (bColiThreadStart)
	{
		ColiThreadEndEvent.WaitSignal();
		bColiThreadStart = false;
	}
}

void fw::Framework::Tail()
{
	if (State < fw::FrameworkState_Initialized or State > fw::FrameworkState_Finalizing)
	{
		return;
	}

	if (Applet and State == fw::FrameworkState_Ready)
	{
		Applet->Tail(UpdateInfo);
	}

	if (fw::UpdatableObjManager* UpdatableObjManager = fw::UpdatableObjManager::GetPtr())
	{
		UpdatableObjManager->Tail();
	}

	if (fw::ColiManager* ColiManager = fw::ColiManager::GetPtr())
	{
		ColiManager->Tail();
	}

	if (fw::NaviManager* NaviManager = fw::NaviManager::GetPtr())
	{
		NaviManager->Tail();
	}

	if (fw::LayerManager* LayerManager = fw::LayerManager::GetPtr())
	{
		LayerManager->Tail();
	}

	if (fw::EffectManager* EffectManager = fw::EffectManager::GetPtr())
	{
		EffectManager->Tail(UpdateInfo);
	}
}

void fw::Framework::SetReady()
{
	MM_ASSERT(State == fw::FrameworkState_Initialized);

	State = fw::FrameworkState_Ready;
}

void fw::Framework::SetApplet(fw::Applet* InApplet)
{
	MM_ASSERT(not Applet);

	Applet = InApplet;
}

void fw::Framework::DestroyApplet()
{
	if (not Applet)
	{
		return;
	}

	Applet->Finalize();

	mm::SafeDelete(fw::Mem_Proc, Applet);
}

bool fw::Framework::IsAppletClosed() const
{
	return Applet and Applet->IsClosed();
}

void fw::Framework::SetUpdateSpeed(float InSpeed)
{
	UpdateSpeed = InSpeed;
}

void fw::Framework::SetLayerUpdateSpeed(uint32 InIndex, float InSpeed)
{
	Layers[InIndex].PendingUpdateSpeed = InSpeed;
}

void fw::Framework::SetLayerPause(uint32 InIndex, bool bInEnable)
{
	Layers[InIndex].bPendingPause = bInEnable;
}

void fw::Framework::SetDebugPause(bool bInEnable)
{
	bDebugPause = bInEnable;

	fw::EffectManager::Get().SetMasterPause(bInEnable);
	ml::DrManager::Get().SetDebugPause(bInEnable);
}

void fw::Framework::StepDebugPause()
{
	DebugPauseStepCount = 1;
}

void fw::Framework::CreateMemory()
{
	fw::Mem_SoundWave = mm::CreateMemSection(ml::Mem_System, 0x20000000, "fw::SoundWave", mm::MemSectionFlag_None);
	fw::Mem_SoundCommon = mm::CreateMemSection(ml::Mem_System, 0x2600000, "fw::SoundCommon", mm::MemSectionFlag_Multithread);
	fw::Mem_SoundPool = mm::CreateMemSection(ml::Mem_System, 0x2800000, "fw::SoundPool", mm::MemSectionFlag_Multithread);
	fw::Mem_SoundProc = mm::CreateMemSection(ml::Mem_System, 0x4900000, "fw::SoundProc", mm::MemSectionFlag_Multithread);
	fw::Mem_Movie = mm::CreateMemSection(ml::Mem_System, 0x4400000, "fw::Movie", mm::MemSectionFlag_Multithread);
}

void fw::Framework::DestroyMemory()
{
	mm::SafeDeleteMemSection(fw::Mem_Movie);
	mm::SafeDeleteMemSection(fw::Mem_SoundProc);
	mm::SafeDeleteMemSection(fw::Mem_SoundPool);
	mm::SafeDeleteMemSection(fw::Mem_SoundCommon);
	mm::SafeDeleteMemSection(fw::Mem_SoundWave);
}

void fw::Framework::CreateManagers()
{
	mm::New<fw::ManagerRegistry>(MM_TAG_ALLOC(fw::Mem_Proc));

	fw::Language::Initialize(Params.Language);

	mm::New<fw::AssetManager>(MM_TAG_ALLOC(fw::Mem_Proc), Params.AssetCapacity);
	mm::New<fw::CameraManager>(MM_TAG_ALLOC(fw::Mem_Proc), Scene);
	mm::New<fw::ModelManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::AnimationManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::DynamicsManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::TransformManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::MessageManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::UpdatableObjManager>(MM_TAG_ALLOC(fw::Mem_Proc), Params.ObjectCapacity);
	mm::New<fw::ResourceManager>(MM_TAG_ALLOC(fw::Mem_Proc), Params.ResourceCapacity);
	mm::New<fw::PadManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::BdatManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::ScriptManager>(MM_TAG_ALLOC(fw::Mem_Proc), Params.ScriptCapacity);
	mm::New<fw::ColiManager>(MM_TAG_ALLOC(fw::Mem_Proc), 4096);
	mm::New<fw::NaviManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::LayerManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::SoundManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::EffectManager>(MM_TAG_ALLOC(fw::Mem_Proc), Params.EffectCapacity, Scene);
	mm::New<fw::MovieManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::WindManager>(MM_TAG_ALLOC(fw::Mem_Proc));
	mm::New<fw::SensorManager>(MM_TAG_ALLOC(fw::Mem_Proc));
}

void fw::Framework::DestroyManagers()
{
	mm::Delete(fw::Mem_Proc, fw::SensorManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::WindManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::MovieManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::EffectManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::ScriptManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::UpdatableObjManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::MessageManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::ResourceManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::ColiManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::LayerManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::DynamicsManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::AnimationManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::ModelManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::NaviManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::CameraManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::AssetManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::TransformManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::PadManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::BdatManager::GetPtr());
	mm::Delete(fw::Mem_Proc, fw::SoundManager::GetPtr());

	mm::Delete(fw::Mem_Proc, fw::ManagerRegistry::GetPtr());

	Scene->RenderStop();
}

bool fw::Framework::InitializeManagers()
{
	fw::UpdateInfo DummyUpdateInfo(0.0f, 0.0f);

	fw::BdatManager::Get().Update(DummyUpdateInfo);
	fw::ResourceManager::Get().Update(DummyUpdateInfo);
	fw::EffectManager::Get().UpdateResourceLoad();

	if (not fw::ManagerRegistry::Get().Initialize())
	{
		return false;
	}

	if (not fw::BdatManager::IsArchiveLoaded(0))
	{
		return false;
	}

	if (not fw::BdatManager::IsArchiveLoaded(1))
	{
		return false;
	}

	if (not fw::EffectManager::Get().IsResourceLoaded())
	{
		return false;
	}

	if (not fw::SoundManager::Get().IsCommonSeLoaded())
	{
		return false;
	}

	if (not fw::SoundManager::Get().IsBattleSeLoaded())
	{
		return false;
	}

	if (not fw::PadManager::Get().IsVibrationLoaded())
	{
		return false;
	}

	State = fw::FrameworkState_Initialized;

	return true;
}

bool fw::Framework::FinalizeManagers()
{
	if (fw::ManagerRegistry::Get().Finalize())
	{
		State = fw::FrameworkState_Finalized;

		return true;
	}
	else
	{
		State = fw::FrameworkState_Finalizing;

		return false;
	}
}

fw::Applet* fw::Framework::GetApplet()
{
	return Applet;
}

ml::Scene* fw::Framework::GetScene()
{
	return Scene;
}

mm::ThreadPool* fw::Framework::GetThreadPool()
{
	return ThreadPool;
}

const fw::UpdateInfo& fw::Framework::GetUpdateInfo()
{
	return UpdateInfo;
}

float fw::Framework::GetLayerSpeed(uint32 InIndex) const
{
	return Layers[InIndex].UpdateSpeed;
}

bool fw::Framework::IsLayerPause(uint32 InIndex) const
{
	return Layers[InIndex].bPause;
}

bool fw::Framework::IsDebugPause() const
{
	return bDebugPause;
}

void fw::Framework::ColiThreadEntry()
{
	while (true)
	{
		ColiThreadStartEvent.WaitSignal();

		if (bThreadColiExit)
		{
			return;
		}

		if (fw::ColiManager* ColiManager = fw::ColiManager::GetPtr())
		{
			ColiManager->PostUpdate();
		}

		ColiThreadEndEvent.SetSignaled(true);
	}
}
