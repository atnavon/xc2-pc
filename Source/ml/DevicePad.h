#pragma once

#include "ml.h"

#include "Input.h"
#include "IWorkCpuCallback.h"
#include "VibrationPlayer.h"
#include "WorkObj.h"

#include "mm/Atomic.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

static constexpr float DOUBLE_CLICK_FRAME = 10.0f;

enum PadType : uint8
{
	PadType_None,
	PadType_Gamepad,
	PadType_Emulated,
};

struct PadData
{
	ml::PadType Type = ml::PadType_None;
	bool bVibration = false;
	ml::PadButtonBitmap Button;
	ml::PadButtonBitmap Down;
	ml::PadButtonBitmap Up;
	ml::PadButtonBitmap DoubleClick;
	float ALX = 0.0f;
	float ALY = 0.0f;
	float ARX = 0.0f;
	float ARY = 0.0f;
	float DoubleClickRemaining[ml::PadButton_COUNT] = {};
	ml::VibrationPlayer VibrationPlayer;
	mm::Lock VibrationLock;
};

struct PadVibrationData
{
	const void* BinData = nullptr;
	uint32 Size = 0;
};

class DevicePad : public ml::WorkObj, public mm::PtrSingleton<ml::DevicePad>, public ml::IWorkCpuCallback
{
public:
	static bool IsInitialized();
	static bool IsConnected(uint32 InPadIndex);
	static void LoadVibration(uint32 InVibrationIndex, const void* InBinData, uint32 InSize);
	static void PlayVibration(uint32 InPadIndex, uint32 InVibrationIndex);
	static void StopVibration(uint32 InPadIndex);
	static uint32 GetActivePadIndex();
	static ml::PadButtonBitmap GetButton(uint32 InPadIndex);
	static ml::PadButtonBitmap GetDown(uint32 InPadIndex);
	static ml::PadButtonBitmap GetUp(uint32 InPadIndex);
	static ml::PadButtonBitmap GetDoubleClick(uint32 InPadIndex);
	static float GetALX(uint32 InPadIndex);
	static float GetALY(uint32 InPadIndex);
	static float GetARX(uint32 InPadIndex);
	static float GetARY(uint32 InPadIndex);

	explicit DevicePad(const char* InName, ml::WorkObj* InParent);
	virtual ~DevicePad() override;
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	virtual void IWorkCpuCallback_BeginFrame() override;
	void UpdatePadButtonData(ml::PadData& InPadData, ml::PadButtonBitmap InBitmap);
	void VibrationThreadEntry();

private:
	uint32 ActivePadIndex = NO_INDEX;
	ml::PadData Pads[ml::PAD_MAX];
	ml::PadVibrationData Vibrations[ml::PAD_VIBRATION_MAX];
	mm::Thread* VibrationThread = nullptr;
	mm::Atomic<bool> bStopThread = false;
};

MM_NAMESPACE_END()
