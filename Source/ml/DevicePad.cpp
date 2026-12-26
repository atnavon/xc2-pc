#include "DevicePad.h"

#include "DeviceKeyboard.h"
#include "WorkCpu.h"
#include "WorkSystem.h"

#include "mm/PlatformWindows.h"
#include "mm/Thread.h"
#include "mm/Threading.h"

#include <xinput.h>

#define ML_PAD_KEYBOARD 1

bool ml::DevicePad::IsInitialized()
{
	if (not This)
	{
		return false;
	}

	return This->IsRunning();
}

bool ml::DevicePad::IsConnected(uint32 InPadIndex)
{
	if (not This)
	{
		return false;
	}

	return This->Pads[InPadIndex].Type != ml::PadType_None;
}

void ml::DevicePad::LoadVibration(uint32 InVibrationIndex, const void* InBinData, uint32 InSize)
{
	ml::PadVibrationData& VibrationData = This->Vibrations[InVibrationIndex];

	if (not VibrationData.BinData)
	{
		VibrationData.BinData = InBinData;
		VibrationData.Size = InSize;
	}
}

void ml::DevicePad::PlayVibration(uint32 InPadIndex, uint32 InVibrationIndex)
{
	ml::PadVibrationData& VibrationData = This->Vibrations[InVibrationIndex];

	if (not VibrationData.BinData)
	{
		return;
	}

	ml::PadData& PadData = This->Pads[InPadIndex];

	if (PadData.Type != ml::PadType_Gamepad)
	{
		return;
	}

	MM_SCOPED_LOCK(PadData.VibrationLock);

	if (PadData.VibrationPlayer.IsPlaying())
	{
		PadData.VibrationPlayer.Stop();
	}

	PadData.VibrationPlayer.Load(VibrationData.BinData, VibrationData.Size);

	if (PadData.VibrationPlayer.IsLoaded())
	{
		PadData.VibrationPlayer.SetLoop(false);
		PadData.VibrationPlayer.Play();

		PadData.bVibration = true;
	}
}

void ml::DevicePad::StopVibration(uint32 InPadIndex)
{
	ml::PadData& PadData = This->Pads[InPadIndex];

	MM_SCOPED_LOCK(PadData.VibrationLock);

	if (not PadData.bVibration)
	{
		return;
	}

	if (PadData.VibrationPlayer.IsPlaying())
	{
		PadData.VibrationPlayer.Stop();
	}
}

uint32 ml::DevicePad::GetActivePadIndex()
{
	if (not This)
	{
		return NO_INDEX;
	}

	return This->ActivePadIndex;
}

ml::PadButtonBitmap ml::DevicePad::GetButton(uint32 InPadIndex)
{
	if (not This)
	{
		return ml::PadButtonBitmap();
	}

	return This->Pads[InPadIndex].Button;
}

ml::PadButtonBitmap ml::DevicePad::GetDown(uint32 InPadIndex)
{
	if (not This)
	{
		return ml::PadButtonBitmap();
	}

	return This->Pads[InPadIndex].Down;
}

ml::PadButtonBitmap ml::DevicePad::GetUp(uint32 InPadIndex)
{
	if (not This)
	{
		return ml::PadButtonBitmap();
	}

	return This->Pads[InPadIndex].Up;
}

ml::PadButtonBitmap ml::DevicePad::GetDoubleClick(uint32 InPadIndex)
{
	if (not This)
	{
		return ml::PadButtonBitmap();
	}

	return This->Pads[InPadIndex].DoubleClick;
}

float ml::DevicePad::GetALX(uint32 InPadIndex)
{
	if (not This)
	{
		return 0.0f;
	}

	return This->Pads[InPadIndex].ALX;
}

float ml::DevicePad::GetALY(uint32 InPadIndex)
{
	if (not This)
	{
		return 0.0f;
	}

	return This->Pads[InPadIndex].ALY;
}

float ml::DevicePad::GetARX(uint32 InPadIndex)
{
	if (not This)
	{
		return 0.0f;
	}

	return This->Pads[InPadIndex].ARX;
}

float ml::DevicePad::GetARY(uint32 InPadIndex)
{
	if (not This)
	{
		return 0.0f;
	}

	return This->Pads[InPadIndex].ARY;
}

ml::DevicePad::DevicePad(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 0)
{
}

ml::DevicePad::~DevicePad()
{
}

bool ml::DevicePad::StandbyLogin()
{
	ml::WorkCpu::AddCallback(this);

	bStopThread = false;
	VibrationThread = mm::Thread::Create(ml::Mem_System, "Vibration thread", true, mm::ThreadCallback(this, &ml::DevicePad::VibrationThreadEntry), 0x2000, mm::CPU(), mm::ThreadPriority_Normal);

	return WorkObj::StandbyLogin();
}

bool ml::DevicePad::StandbyLogout()
{
	if (ml::WorkSystem::GetPtr())
	{
		return false;
	}

	bStopThread = true;
	VibrationThread->Join();

	mm::SafeRelease(VibrationThread);

	ml::WorkCpu::RemoveCallback(this);

	return ml::WorkObj::StandbyLogout();
}

void ml::DevicePad::IWorkCpuCallback_BeginFrame()
{
	ActivePadIndex = NO_INDEX;

	ml::PadButtonBitmap NewButtonBitmap;

	::XINPUT_STATE XInputState;

	for (uint32 i = 0; i < ml::PAD_MAX; ++i)
	{
		ml::PadData& PadData = Pads[i];

		if (::XInputGetState(i, &XInputState) == ERROR_SUCCESS)
		{
			mm::Vec2 ALRaw = mm::Vec2(XInputState.Gamepad.sThumbLX, XInputState.Gamepad.sThumbLY);
			mm::Vec2 ARRaw = mm::Vec2(XInputState.Gamepad.sThumbRX, XInputState.Gamepad.sThumbRY);
			mm::Vec2 ALNormalized = mm::Vec2::Normalize(ALRaw);
			mm::Vec2 ARNormalized = mm::Vec2::Normalize(ARRaw);
			float ALMagnitude = mm::Math::Min(mm::Vec2::Length(ALRaw), INT16_MAX);
			float ARMagnitude = mm::Math::Min(mm::Vec2::Length(ARRaw), INT16_MAX);

			if (ALMagnitude > XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE)
			{
				float Magnitude = (ALMagnitude - XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE) / (INT16_MAX - XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);

				PadData.ALX = ALNormalized.X * Magnitude;
				PadData.ALY = ALNormalized.Y * Magnitude;
			}
			else
			{
				PadData.ALX = 0.0f;
				PadData.ALY = 0.0f;
			}

			if (ARMagnitude > XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE)
			{
				float Magnitude = (ARMagnitude - XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE) / (INT16_MAX - XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);

				PadData.ARX = ARNormalized.X * Magnitude;
				PadData.ARY = ARNormalized.Y * Magnitude;
			}
			else
			{
				PadData.ARX = 0.0f;
				PadData.ARY = 0.0f;
			}

			NewButtonBitmap.Set(ml::PadButton_A, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_B);
			NewButtonBitmap.Set(ml::PadButton_B, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_A);
			NewButtonBitmap.Set(ml::PadButton_X, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_X);
			NewButtonBitmap.Set(ml::PadButton_Y, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_Y);
			NewButtonBitmap.Set(ml::PadButton_L1, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER);
			NewButtonBitmap.Set(ml::PadButton_R1, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER);
			NewButtonBitmap.Set(ml::PadButton_L2, XInputState.Gamepad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
			NewButtonBitmap.Set(ml::PadButton_R2, XInputState.Gamepad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
			NewButtonBitmap.Set(ml::PadButton_L3, XInputState.Gamepad.wButtons& XINPUT_GAMEPAD_LEFT_THUMB);
			NewButtonBitmap.Set(ml::PadButton_R3, XInputState.Gamepad.wButtons& XINPUT_GAMEPAD_RIGHT_THUMB);
			NewButtonBitmap.Set(ml::PadButton_Minus, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_BACK);
			NewButtonBitmap.Set(ml::PadButton_Plus, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_START);
			NewButtonBitmap.Set(ml::PadButton_Up, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP);
			NewButtonBitmap.Set(ml::PadButton_Down, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN);
			NewButtonBitmap.Set(ml::PadButton_Left, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT);
			NewButtonBitmap.Set(ml::PadButton_Right, XInputState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT);

			UpdatePadButtonData(PadData, NewButtonBitmap);

			PadData.Type = ml::PadType_Gamepad;

			if (ActivePadIndex == NO_INDEX)
			{
				ActivePadIndex = i;
			}
		}
		else
		{
			PadData.Type = ml::PadType_None;
		}
	}

#if ML_PAD_KEYBOARD
	if (ActivePadIndex == NO_INDEX)
	{
		auto QueryButton = [&NewButtonBitmap](ml::PadButton InPadButton, ml::KeyboardButton InKey)
		{
			bool bHold = ml::DeviceKeyboard::IsButtonHold(InKey);

			NewButtonBitmap.Set(InPadButton, bHold);
		};

		QueryButton(ml::PadButton_A, ml::KeyboardButton_Z);
		QueryButton(ml::PadButton_B, ml::KeyboardButton_X);
		QueryButton(ml::PadButton_X, ml::KeyboardButton_C);
		QueryButton(ml::PadButton_Y, ml::KeyboardButton_V);
		QueryButton(ml::PadButton_L1, ml::KeyboardButton_Q);
		QueryButton(ml::PadButton_L2, ml::KeyboardButton_1);
		QueryButton(ml::PadButton_L3, ml::KeyboardButton_R);
		QueryButton(ml::PadButton_R1, ml::KeyboardButton_E);
		QueryButton(ml::PadButton_R2, ml::KeyboardButton_3);
		QueryButton(ml::PadButton_R3, ml::KeyboardButton_O);
		QueryButton(ml::PadButton_Up, ml::KeyboardButton_Up);
		QueryButton(ml::PadButton_Down, ml::KeyboardButton_Down);
		QueryButton(ml::PadButton_Left, ml::KeyboardButton_Left);
		QueryButton(ml::PadButton_Right, ml::KeyboardButton_Right);
		QueryButton(ml::PadButton_Minus, ml::KeyboardButton_Subtract);
		QueryButton(ml::PadButton_Plus, ml::KeyboardButton_Add);

		float DeltaFrame = ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

		auto QueryAxis = [DeltaFrame](float& OutAxis, float InHoldElapsed, ml::KeyboardButton InKey1, ml::KeyboardButton InKey2)
		{
			float Speed = (InHoldElapsed > 1.0f ? 0.8f : 0.4f) * DeltaFrame;

			if (ml::DeviceKeyboard::IsButtonHold(InKey1))
			{
				OutAxis -= Speed;
			}
			else if (ml::DeviceKeyboard::IsButtonHold(InKey2))
			{
				OutAxis += Speed;
			}
			else
			{
				if (OutAxis < 0.0f)
				{
					OutAxis = mm::Math::Min(OutAxis + (0.4f * DeltaFrame), 0.0f);
				}
				else if (OutAxis > 0.0f)
				{
					OutAxis = mm::Math::Max(OutAxis - (0.4f * DeltaFrame), 0.0f);
				}
			}
		};

		static float ALHoldElapsed = 0.0f;
		static float ARHoldElapsed = 0.0f;
		static mm::Vec2 ALTarget = mm::Vec2::Zero;
		static mm::Vec2 ARTarget = mm::Vec2::Zero;

		QueryAxis(ALTarget.X, ALHoldElapsed, ml::KeyboardButton_A, ml::KeyboardButton_D);
		QueryAxis(ALTarget.Y, ALHoldElapsed, ml::KeyboardButton_S, ml::KeyboardButton_W);
		QueryAxis(ARTarget.X, ARHoldElapsed, ml::KeyboardButton_J, ml::KeyboardButton_L);
		QueryAxis(ARTarget.Y, ARHoldElapsed, ml::KeyboardButton_K, ml::KeyboardButton_I);

		if (ALTarget.X != 0.0f or ALTarget.Y != 0.0f)
		{
			ALHoldElapsed += DeltaFrame;
		}
		else
		{
			ALHoldElapsed = 0.0f;
		}

		if (ARTarget.X != 0.0f or ARTarget.Y != 0.0f)
		{
			ARHoldElapsed += DeltaFrame;
		}
		else
		{
			ARHoldElapsed = 0.0f;
		}

		if (mm::Vec2::Length(ALTarget) > 1.0f)
		{
			ALTarget = mm::Vec2::Normalize(ALTarget);
		}

		if (mm::Vec2::Length(ARTarget) > 1.0f)
		{
			ARTarget = mm::Vec2::Normalize(ARTarget);
		}

		float AxisScale = ml::DeviceKeyboard::IsButtonHold(ml::KeyboardButton_Ctrl) ? 0.5f : 1.0f;

		ml::PadData& PadData = Pads[0];

		PadData.ALX = ALTarget.X * AxisScale;
		PadData.ALY = ALTarget.Y * AxisScale;
		PadData.ARX = ARTarget.X * AxisScale;
		PadData.ARY = ARTarget.Y * AxisScale;

		UpdatePadButtonData(PadData, NewButtonBitmap);

		PadData.Type = ml::PadType_Emulated;

		ActivePadIndex = 0;
	}
#endif
}

void ml::DevicePad::UpdatePadButtonData(ml::PadData& InPadData, ml::PadButtonBitmap InBitmap)
{
	ml::PadButtonBitmap NewDown = InBitmap;

	NewDown.Clear(InPadData.Button);

	ml::PadButtonBitmap NewUp = InPadData.Button;

	NewUp.Clear(InBitmap);

	InPadData.Button = InBitmap;
	InPadData.Up = NewUp;
	InPadData.Down = NewDown;
	InPadData.DoubleClick.Clear();

	float DeltaFrame = ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());

	for (uint32 i = 0; i < ml::PadButton_COUNT; ++i)
	{
		float& DoubleClickRemaining = InPadData.DoubleClickRemaining[i];

		if (InPadData.Down.Test(ml::PadButton(i)))
		{
			InPadData.DoubleClick.Set(ml::PadButton(i), DoubleClickRemaining > 0.0f);

			DoubleClickRemaining = DOUBLE_CLICK_FRAME;
		}
		else
		{
			DoubleClickRemaining = mm::Math::Max(DoubleClickRemaining - DeltaFrame, 0.0f);
		}
	}
}

void ml::DevicePad::VibrationThreadEntry()
{
	double VibrationSampleTime = 1.0 / 200.0;

	while (not bStopThread)
	{
		uint64 Clock = mm::Time::GetNowTicks();

		for (uint32 i = 0; i < ml::PAD_MAX; ++i)
		{
			ml::PadData& PadData = Pads[i];

			MM_SCOPED_LOCK(PadData.VibrationLock);

			if (PadData.bVibration)
			{
				ml::VibrationValue Value;

				PadData.VibrationPlayer.Update(Value);

				if (not PadData.VibrationPlayer.IsPlaying())
				{
					PadData.bVibration = false;
				}

				::XINPUT_VIBRATION Vibration;

				Vibration.wLeftMotorSpeed = mm::Math::Trunc(Value.AmplitudeLow * UINT16_MAX);
				Vibration.wRightMotorSpeed = mm::Math::Trunc(Value.AmplitudeHigh * UINT16_MAX);

				::XInputSetState(i, &Vibration);
			}
		}

		double ElapsedTimeSec = mm::Time::GetElapsedSec(Clock);

		while (ElapsedTimeSec <= VibrationSampleTime)
		{
			mm::Threading::Yield();

			ElapsedTimeSec = mm::Time::GetElapsedSec(Clock);
		}
	}
}
