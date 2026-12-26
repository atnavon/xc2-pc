#pragma once

#include "fw.h"

#include "Manager.h"
#include "PadResEventManager.h"

#include "ml/Input.h"
#include "ml/IWorkCpuCallback.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(fw)

enum PadVibration : uint32
{
	PadVibration_INVALID = 0,
	PadVibration_AUDIO_BAM_1 = 1,
	PadVibration_AUDIO_BAM_2 = 2,
	PadVibration_AUDIO_BOOM_1 = 3,
	PadVibration_AUDIO_BOOM_2 = 4,
	PadVibration_AUDIO_BOOM_3 = 5,
	PadVibration_AUDIO_BUBOOM = 6,
	PadVibration_AUDIO_BUBUBU = 7,
	PadVibration_AUDIO_BUBU_1 = 8,
	PadVibration_AUDIO_BUBU_2 = 9,
	PadVibration_AUDIO_BU_1 = 10,
	PadVibration_AUDIO_BU_2 = 11,
	PadVibration_AUDIO_BU_3 = 12,
	PadVibration_BEAT_20 = 13,
	PadVibration_BEAT_40 = 14,
	PadVibration_DAMPED_1 = 15,
	PadVibration_DAMPED_2 = 16,
	PadVibration_DAMPED_3 = 17,
	PadVibration_DAMPED_FM_1 = 18,
	PadVibration_DAMPED_FM_2 = 19,
	PadVibration_DAMPED_LONG = 20,
	PadVibration_SIMPLE_1 = 21,
	PadVibration_SIMPLE_2 = 22,
	PadVibration_SIMPLE_3 = 23,
	PadVibration_COUNT = 24,
};

struct PadData
{
	ml::PadButtonBitmap Button;
	ml::PadButtonBitmap Down;
	ml::PadButtonBitmap Up;
	ml::PadButtonBitmap Repeat;
	ml::PadButtonBitmap DoubleClick;
	ml::PadButtonBitmap Hold;
	ml::PadButtonBitmap LongPress;
	float ALX = 0.0f;
	float ALY = 0.0f;
	float ARX = 0.0f;
	float ARY = 0.0f;
	float ALXThreshold = 0.2f;
	float ALYThreshold = 0.2f;
	float ARXThreshold = 0.2f;
	float ARYThreshold = 0.2f;
	uint32 Index = NO_INDEX;
	bool bConnected = false;
};

struct PadButtonWork
{
	float HoldElapsedTime = 0.0f;
	float RepeatElapsedTime = 0.0f;
	bool bRepeatContinue = false;
};

class PadManager : public fw::Manager, public mm::PtrSingleton<fw::PadManager>, public ml::IWorkCpuCallback
{
public:
	static const fw::PadData& GetControlPadData();
	static void PlayVibration(fw::PadVibration InVibration);
	static void StopVibration();

	PadManager();
	virtual ~PadManager() override;
	virtual bool Initialize() override;
	virtual bool Finalize() override;
	virtual bool IsInitialized() const override;
	virtual void IWorkCpuCallback_BeginFrame() override;
	void Update(const fw::UpdateInfo& InUpdateInfo);
	bool IsVibrationLoaded();
	void QueryPadData(uint32 InIndex);
	void UpdatePadData(uint32 InIndex, ml::PadButtonBitmap InPrevButtonBitmap, float InDeltaTime);
	void UpdateControlPad();
	void UpdateThumbAxisButton(uint32 InIndex, ml::PadButtonBitmap InPrevButtonBitmap, float InAxisValue, ml::PadButton InLowButton, ml::PadButton InHighButton);
	void UpdateRepeat(uint32 InIndex, float InDeltaTime);
	void UpdateHold(uint32 InIndex, float InDeltaTime);
	void UpdateLongPress(uint32 InIndex);

private:
	static inline fw::PadData NullPadData;

	uint64 UpdateClock = 0;
	uint32 ControlPadIndex = NO_INDEX;
	uint32 ActivePadIndex = NO_INDEX;
	uint32 EnabledPadBitmap = 0;
	float RepeatFirstTime = 0.0f;
	float RepeatContinueTime = 0.0f;
	float LongPressTime = 0.0f;
	float HoldTime = 0.0f;
	fw::PadData ControlPadData;
	fw::PadData PadData[ml::PAD_MAX];
	fw::PadButtonWork PadButtonWork[ml::PAD_MAX][ml::PadButton_COUNT];
	fw::PadResEventManager ResEventManager;
	fw::CommonResource* VibrationResources[fw::PadVibration_COUNT] = {};
};

MM_NAMESPACE_END()
