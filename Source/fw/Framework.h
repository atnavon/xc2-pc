#pragma once

#include "fw.h"

#include "Language.h"

#include "mm/Atomic.h"
#include "mm/AutoResetEvent.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

struct FrameworkParams
{
	uint32 ProcMemSize = 0x1D00000;
	uint32 ProcMemAlignment = 32;
	uint32 AssetCapacity = 1024;
	uint32 ResourceCapacity = 1536;
	uint32 ObjectCapacity = 4096;
	uint32 ScriptCapacity = 74;
	uint32 EffectCapacity = 2048;
	fw::LanguageType Language = fw::LanguageType_JP;
	bool bThreadColi = false;
};

enum FrameworkState : uint32
{
	FrameworkState_None,
	FrameworkState_Initializing,
	FrameworkState_Initialized,
	FrameworkState_Ready,
	FrameworkState_Finalizing,
	FrameworkState_Finalized,
};

struct Layer
{
	float GameUpdateSpeed = 1.0f;
	float UpdateSpeed = 1.0f;
	float PendingUpdateSpeed = 1.0f;
	bool bPause = false;
	bool bPendingPause = false;
};

class Framework : public mm::PtrSingleton<fw::Framework>
{
public:
	Framework();
	virtual ~Framework() override;
	void Initialize(const fw::FrameworkParams& InParams, ml::Scene* InScene);
	void Finalize();
	void BeginFrame();
	void EndFrame();
	void PreUpdate();
	void Update();
	void PostUpdate();
	void StartColiThread(const fw::UpdateInfo& InUpdateInfo);
	void WaitColiThread();
	void Tail();
	void SetReady();
	void SetApplet(fw::Applet* InApplet);
	void DestroyApplet();
	bool IsAppletClosed() const;
	void SetUpdateSpeed(float InSpeed);
	void SetLayerUpdateSpeed(uint32 InIndex, float InSpeed);
	void SetLayerPause(uint32 InIndex, bool bInEnable);
	void SetDebugPause(bool bInEnable);
	void StepDebugPause();
	void CreateMemory();
	void DestroyMemory();
	void CreateManagers();
	void DestroyManagers();
	bool InitializeManagers();
	bool FinalizeManagers();
	fw::Applet* GetApplet();
	ml::Scene* GetScene();
	mm::ThreadPool* GetThreadPool();
	const fw::UpdateInfo& GetUpdateInfo();
	float GetLayerSpeed(uint32 InIndex) const;
	bool IsLayerPause(uint32 InIndex) const;
	bool IsDebugPause() const;

private:
	void ColiThreadEntry();

	fw::Applet* Applet = nullptr;
	ml::Scene* Scene = nullptr;
	mm::ThreadPool* ThreadPool = nullptr;
	fw::Layer Layers[fw::LAYER_MAX];
	fw::FrameworkState State = fw::FrameworkState_None;
	fw::UpdateInfo UpdateInfo;
	fw::FrameworkParams Params;
	float UpdateSpeed = 1.0f;
	bool bDebugPause = false;
	uint32 DebugPauseStepCount = NO_INDEX;
	mm::Thread* ColiThread = nullptr;
	mm::AutoResetEvent ColiThreadStartEvent;
	mm::AutoResetEvent ColiThreadEndEvent;
	mm::Atomic<bool> bThreadColiExit = false;
	bool bColiThreadStart = false;
};

MM_NAMESPACE_END()
