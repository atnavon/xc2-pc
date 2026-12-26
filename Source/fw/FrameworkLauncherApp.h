#pragma once

#include "fw.h"

#include "Framework.h"

#include "ml/Scene.h"
#include "ml/WorkObj.h"

#include "mm/Function.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

enum FrameworkLauncherFlag : uint8
{
	FrameworkLauncherFlag_InitializeDispatched,
	FrameworkLauncherFlag_Initialized,
	FrameworkLauncherFlag_Finalized,
	FrameworkLauncherFlag_Initializing,
	FrameworkLauncherFlag_AppletCreated,
	FrameworkLauncherFlag_AppletInitialized,
	FrameworkLauncherFlag_ResourcesLoaded,
	FrameworkLauncherFlag_ResourceLoadDispatched,
	FrameworkLauncherFlag_AppletInitializeDispatched,
	FrameworkLauncherFlag_FinalizeDispatched,
	FrameworkLauncherFlag_Finalizing,
	FrameworkLauncherFlag_COUNT,
};

MM_ENUM_BITMAP(FrameworkLauncherFlag, FrameworkLauncherFlags);

struct FrameworkLauncherParams
{
	fw::FrameworkParams Framework;
	ml::SceneParams Scene;
	mm::Delegate<fw::Applet* (mm::MemHandle, ml::Scene*)> CreateAppletDelegate;
};

class FrameworkLauncherApp : public ml::WorkObj, public mm::PtrSingleton<fw::FrameworkLauncherApp>
{
public:
	static bool Create(const fw::FrameworkLauncherParams& InParams);
	static bool Destroy();
	explicit FrameworkLauncherApp(const char* InName, ml::WorkObj* InParent);
	virtual void Update() override;
	virtual void Render() override;
	virtual void Tail() override;
	virtual bool StandbyLogout() override;
	bool CreateImpl();
	bool DestroyImpl();
	void InitializeMicroThreadEntry();
	void ResourceLoadMicroThreadEntry();
	void AppletInitializeMicroThreadEntry();
	void FinalizeMicroThreadEntry();

private:
	fw::FrameworkLauncherFlags Flags;
	ml::MICROGROUP UpdateMicroGroup;
	ml::MICROGROUP TailMicroGroup;
	ml::MICROTHREAD InitializeMicroThread;
	ml::MICROTHREAD ResourceLoadMicroThread;
	ml::MICROTHREAD AppletInitializeMicroThread;
	ml::MICROTHREAD FinalizeMicroThread;
	ml::Scene* Scene = nullptr;
	fw::Framework* Framework = nullptr;
	fw::Applet* Applet = nullptr;
	fw::FrameworkLauncherParams Params;
};

MM_NAMESPACE_END()
