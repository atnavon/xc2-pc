#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfSingleton.h"

#include "mm/Function.h"
#include "mm/InlineVector.h"

#include "ui/InputSwitcher.h"

MM_NAMESPACE(gf)

#ifdef SWITCH2_EDITION
static constexpr uint32 FS_FADE_DURATION = 5;
#else
static constexpr uint32 FS_FADE_DURATION = 15;
#endif

enum GfMenuFullscreenType : uint32
{
	GfMenuFullscreenType_None,
	GfMenuFullscreenType_Main,
	GfMenuFullscreenType_MainRoot,
	GfMenuFullscreenType_Title,
	GfMenuFullscreenType_Minigame,
	GfMenuFullscreenType_LevelUp,
	GfMenuFullscreenType_EventTheater,
	GfMenuFullscreenType_Options,
};

struct GfMenuFullscreenLayer
{
	uint16 LayerId;
	mm::InlineVector<uint32, 8> StackLayerIds;
	ui::ObjHandle ObjHandle;
	bool bShadow;
};

struct GfMenuFullscreenLayerParam
{
	uint16 LayerId;
	uint32 Data[8];
};

UI_EVENT3(GfMenuGameEvent_FullscreenSwitch, 1, uint32, LayerIndex, uint16, LayerId, bool, bStackPush);
UI_EVENT2(GfMenuGameEvent_FullscreenSwitchSub, 2, uint32, LayerIndex, uint16, LayerId);
UI_EVENT1(GfMenuGameEvent_FullscreenReturn, 3, uint32, LayerIndex);
UI_EVENT2(GfMenuGameEvent_FullscreenClose, 7, bool, bFadeIn, bool, bFadeOut);
UI_EVENT1(GfMenuGameEvent_FullscreenClearStack, 12, uint32, LayerIndex);

class GfMenuFullscreen : public GfSingleton<GfMenuFullscreen>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void ReceiveUIEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle);
	static void Open(GfMenuFullscreenType InType, bool bInFadeOut, bool bInFadeIn);
	static void Close(bool bInFadeOut, bool bInFadeIn);
	static void RegisterLayerParam(uint16 InLayerId, const void* InData, uint32 InSize);
	static void RemoveLayerParam(uint16 InLayerId);
	static bool GetLayerParam(uint16 InLayerId, void* InData, uint32 InSize);
	static void RegisterLayerObj(uint16 InLayerId, ui::ObjHandle InObjHandle);
	static void EnableInput(uint32 InIndex);
	static void DisableInput();
	static bool SetInputObj(uint32 InIndex, ui::ObjHandle InObjHandle);
	static void SetShadowLayer(uint16 InLayerId, bool bInEnable);
	static ui::ObjHandle GetInputObj(uint32 InIndex);
	static void EnableSwitching();
	static void DisableSwitching();
	static bool IsSwitching();
	static bool IsOpen();
	static uint32 GetLayerIndex(uint16 InLayerId);
	static uint16 GetScreenLayerId(GfMenuFullscreenType InType);

	GfMenuFullscreen();
	virtual ~GfMenuFullscreen() override;
	void CreateLayer(uint32 InIndex, uint16 InLayerId);
	void ReleaseLayer(uint32 InIndex);
	void TerminateLayer(uint32 InIndex, bool bInRelease, bool bInStackPush);
	void ResetLayer(uint32 InIndex);
	void StartProcess();
	void ExitProcess(bool bInFinal);
	void MainLayerStart();
	void MainLayerWaitFadeOut();
	void MainLayerWaitRelease();
	void MainLayerOpen();
	void MainLayerWaitOpen();
	void MainLayerWaitFadeIn();
	void SubLayerStart();
	void SubLayerWaitRelease();
	void SubLayerOpen();
	void SubLayerWaitOpen();

private:
	static constexpr uint32 LAYER_MAX = 4;
	static constexpr uint32 INPUT_MAX = 8;

	bool bSwitchingAllowed = true;
	bool bSwitching = false;
	bool bStackEnable = true;
	GfMenuFullscreenType OpenType = GfMenuFullscreenType_None;
	GfMenuFullscreenType PendingOpenType = GfMenuFullscreenType_None;
	bool bFadeOut = true;
	bool bFadeIn = true;
	mm::Delegate<void()> MainLayerDelegate;
	mm::Delegate<void()> SubLayerDelegate;
	uint16 MainLayerId = 0;
	uint16 MainLayerOpenWaitFrameCounter = 0;
	uint16 SubLayerId = 0;
	uint32 SubLayerIndex = 0;
	ui::InputSwitcher InputSwitcher;
	GfMenuFullscreenLayer Layers[LAYER_MAX];
	mm::InlineVector<GfMenuFullscreenLayerParam, 8> LayerParams;
};

MM_NAMESPACE_END()
