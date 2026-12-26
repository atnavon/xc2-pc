#include "FrameworkLauncherApp.h"

#include "Applet.h"
#include "ResourceManager.h"

#include "ml/DeviceKeyboard.h"
#include "ml/MicroThread.h"
#include "ml/Scene.h"
#include "ml/SceneAccSystem.h"
#include "ml/WorkControl.h"
#include "ml/WorkUtil.h"

bool fw::FrameworkLauncherApp::Create(const fw::FrameworkLauncherParams& InParams)
{
	if (not This)
	{
		This = ml::WorkUtil::CreateWork<fw::FrameworkLauncherApp>("FrameworkLauncher", ml::WorkControl::GetPtr(), false);
		This->Params = InParams;
	}

	return This->CreateImpl();
}

bool fw::FrameworkLauncherApp::Destroy()
{
	if (not This)
	{
		return true;
	}

	return This->DestroyImpl();
}

fw::FrameworkLauncherApp::FrameworkLauncherApp(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent)
{
	UpdateMicroGroup = ml::MicroThread::CreateGroup();
	TailMicroGroup = ml::MicroThread::CreateGroup();

	SetEvent(ml::WorkEventType_SetNoUpdateWhenPaused);

	WorkFlags.Set(ml::WorkFlag_UpdateWhenShuttingDown);
}

void fw::FrameworkLauncherApp::Update()
{
	if (not Flags.TestAny(fw::FrameworkLauncherFlag_Initializing, fw::FrameworkLauncherFlag_Finalized))
	{
		if (Framework)
		{
			Framework->BeginFrame();
			Framework->PreUpdate();
		}

		if (Scene)
		{
			Scene->Update();
		}

		if (Framework)
		{
			Framework->Update();
			Framework->PostUpdate();

			if (not Flags.Test(fw::FrameworkLauncherFlag_Finalizing) and Framework->IsAppletClosed())
			{
				Flags.Set(fw::FrameworkLauncherFlag_Finalizing);
				Framework->SetDebugPause(false);

				SetEvent(ml::WorkEventType_Shutdown);
			}

			Framework->EndFrame();
		}
	}

	ml::MicroThread::UpdateGroup(UpdateMicroGroup);
}

void fw::FrameworkLauncherApp::Render()
{
	if (Scene)
	{
		Scene->Render();
	}
}

void fw::FrameworkLauncherApp::Tail()
{
	if (not Flags.TestAny(fw::FrameworkLauncherFlag_Initializing, fw::FrameworkLauncherFlag_Finalized))
	{
		if (Framework)
		{
			Framework->Tail();
		}
	}

	if (Scene)
	{
		Scene->Tail();
	}

	ml::MicroThread::UpdateGroup(TailMicroGroup);
}

bool fw::FrameworkLauncherApp::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (not DestroyImpl())
	{
		return false;
	}

	return WorkObj::StandbyLogout();
}

bool fw::FrameworkLauncherApp::CreateImpl()
{
	if (Flags.Test(fw::FrameworkLauncherFlag_Finalized))
	{
		return true;
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_InitializeDispatched))
	{
		Flags.Set(fw::FrameworkLauncherFlag_InitializeDispatched);
		InitializeMicroThread = ml::MicroThread::CreateThread(UpdateMicroGroup, ml::MicroThreadCallback(this, &fw::FrameworkLauncherApp::InitializeMicroThreadEntry), "Framework initialize");
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_Initialized))
	{
		return false;
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_AppletCreated))
	{
		Applet = Params.CreateAppletDelegate(fw::Mem_Proc, Scene);

		if (not Applet)
		{
			return false;
		}

		Framework->SetApplet(Applet);
		Flags.Set(fw::FrameworkLauncherFlag_AppletCreated);
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_ResourceLoadDispatched))
	{
		Flags.Set(fw::FrameworkLauncherFlag_ResourceLoadDispatched);
		ResourceLoadMicroThread = ml::MicroThread::CreateThread(UpdateMicroGroup, ml::MicroThreadCallback(this, &fw::FrameworkLauncherApp::ResourceLoadMicroThreadEntry), "Framework load");

		return false;
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_ResourcesLoaded))
	{
		return false;
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_AppletInitializeDispatched))
	{
		Flags.Set(fw::FrameworkLauncherFlag_AppletInitializeDispatched);
		AppletInitializeMicroThread = ml::MicroThread::CreateThread(UpdateMicroGroup, ml::MicroThreadCallback(this, &fw::FrameworkLauncherApp::AppletInitializeMicroThreadEntry), "Framework initialize applet");

		return false;
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_AppletInitialized))
	{
		return false;
	}

	return true;
}

bool fw::FrameworkLauncherApp::DestroyImpl()
{
	if (not Flags.Test(fw::FrameworkLauncherFlag_FinalizeDispatched))
	{
		Flags.Set(fw::FrameworkLauncherFlag_FinalizeDispatched);
		FinalizeMicroThread = ml::MicroThread::CreateThread(TailMicroGroup, ml::MicroThreadCallback(this, &fw::FrameworkLauncherApp::FinalizeMicroThreadEntry), "Framework finalize");

		return false;
	}

	if (not Flags.Test(fw::FrameworkLauncherFlag_Finalized))
	{
		return false;
	}

	if (ml::DeviceKeyboard* Keyboard = ml::DeviceKeyboard::GetPtr())
	{
		Keyboard->Begin();
		Keyboard->Deactivate();
	}

	return true;
}

void fw::FrameworkLauncherApp::InitializeMicroThreadEntry()
{
	Flags.Set(fw::FrameworkLauncherFlag_Initializing);

	fw::Mem_System = ml::Mem_System;
	fw::Mem_Debug = ml::Mem_Debug;
	fw::Mem_Temp = ml::Mem_Temp;
	fw::Mem_Proc = mm::CreateMemSection(ml::Mem_System, Params.Framework.ProcMemSize, Params.Framework.ProcMemAlignment, "fw::Proc", mm::MemSectionFlag_Multithread);

	Scene = ml::Scene::Create(Params.Scene);
	Scene->CreateRenderer();

	ml::MicroThread::SleepTicks(3);

	ml::SceneAccSystem SystemAcc(Scene->GetRenderer(), 0);

	Framework = mm::New<fw::Framework>(MM_TAG_ALLOC(ml::Mem_System));
	Framework->Initialize(Params.Framework, Scene);

	while (not Framework->InitializeManagers())
	{
		ml::MicroThread::Yield();
	}

	Flags.Clear(fw::FrameworkLauncherFlag_Initializing);
	Flags.Set(fw::FrameworkLauncherFlag_Initialized);
	InitializeMicroThread = ml::MICROTHREAD();
}

void fw::FrameworkLauncherApp::ResourceLoadMicroThreadEntry()
{
	if (Framework and Applet)
	{
		Applet->InitializeResource();
	}

	if (fw::ResourceManager* ResourceManager = fw::ResourceManager::GetPtr())
	{
		while (not ResourceManager->IsLoaded())
		{
			ml::MicroThread::Yield();
		}
	}

	Flags.Set(fw::FrameworkLauncherFlag_ResourcesLoaded);
	ResourceLoadMicroThread = ml::MICROTHREAD();
}

void fw::FrameworkLauncherApp::AppletInitializeMicroThreadEntry()
{
	if (not Framework)
	{
		return;
	}

	if (not Applet)
	{
		return;
	}

	Applet->Initialize();

	while (not Applet->IsInitialized())
	{
		ml::MicroThread::Yield();
	}

	Framework->SetReady();

	Flags.Set(fw::FrameworkLauncherFlag_AppletInitialized);
	AppletInitializeMicroThread = ml::MICROTHREAD();
}

void fw::FrameworkLauncherApp::FinalizeMicroThreadEntry()
{
	while (not Flags.Test(fw::FrameworkLauncherFlag_Initialized))
	{
		ml::MicroThread::Yield();
	}

	Flags.Set(fw::FrameworkLauncherFlag_Finalizing);
	Flags.Clear(fw::FrameworkLauncherFlag_Initialized);

	if (Framework)
	{
		Framework->SetDebugPause(false);
	}

	ml::MicroThread::SleepTicks(2);

	if (Framework)
	{
		Framework->DestroyApplet();
		Applet = nullptr;

		while (not Framework->FinalizeManagers())
		{
			ml::MicroThread::SleepTicks(2);
		}

		mm::SafeDelete(ml::Mem_System, Framework);
	}

	ml::MicroThread::SleepTicks(2);

	mm::SafeDeleteMemSection(fw::Mem_Proc);

	fw::Mem_System = mm::MemHandle();
	fw::Mem_Debug = mm::MemHandle();
	fw::Mem_Temp = mm::MemHandle();

	ml::MicroThread::SleepTicks(2);

	mm::SafeRelease(Scene);

	Flags.Clear(fw::FrameworkLauncherFlag_Finalizing);
	Flags.Set(fw::FrameworkLauncherFlag_Finalized);
	FinalizeMicroThread = ml::MICROTHREAD();

	SetEvent(ml::WorkEventType_Shutdown);
}
