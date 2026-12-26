#include "PadManager.h"

#include "CommonResource.h"

#include "ml/DevicePad.h"
#include "ml/WorkCpu.h"

static constexpr const char* VibrationFileNames[] =
{
	"INVALID",
	"AUDIO_BAM_1",
	"AUDIO_BAM_2",
	"AUDIO_BOOM_1",
	"AUDIO_BOOM_2",
	"AUDIO_BOOM_3",
	"AUDIO_BUBOOM",
	"AUDIO_BUBUBU",
	"AUDIO_BUBU_1",
	"AUDIO_BUBU_2",
	"AUDIO_BU_1",
	"AUDIO_BU_2",
	"AUDIO_BU_3",
	"BEAT_20",
	"BEAT_40",
	"DAMPED_1",
	"DAMPED_2",
	"DAMPED_3",
	"DAMPED_FM_1",
	"DAMPED_FM_2",
	"DAMPED_LONG",
	"SIMPLE_1",
	"SIMPLE_2",
	"SIMPLE_3",
};

const fw::PadData& fw::PadManager::GetControlPadData()
{
	if (not This)
	{
		return NullPadData;
	}

	return This->ControlPadData;
}

void fw::PadManager::PlayVibration(fw::PadVibration InVibration)
{
	if (not This)
	{
		return;
	}

	if (This->ControlPadData.bConnected and This->ControlPadData.Index != NO_INDEX)
	{
		ml::DevicePad::PlayVibration(This->ControlPadData.Index, InVibration - 1);
	}
}

void fw::PadManager::StopVibration()
{
	if (not This)
	{
		return;
	}

	if (This->ControlPadData.bConnected and This->ControlPadData.Index != NO_INDEX)
	{
		ml::DevicePad::StopVibration(This->ControlPadData.Index);
	}
}

fw::PadManager::PadManager()
{
	ml::WorkCpu::AddCallback(this);
}

fw::PadManager::~PadManager()
{
	ml::WorkCpu::RemoveCallback(this);
}

bool fw::PadManager::Initialize()
{
	if (IsInitialized())
	{
		return true;
	}

	ControlPadData = fw::PadData();

	for (uint32 i = 0; i < ml::PAD_MAX; ++i)
	{
		PadData[i] = fw::PadData();

		for (uint32 j = 0; j < ml::PadButton_COUNT; ++j)
		{
			PadButtonWork[i][j] = fw::PadButtonWork();
		}
	}

	EnabledPadBitmap = UINT32_MAX;
	RepeatFirstTime = 0.5f;
	RepeatContinueTime = 0.1f;
	LongPressTime = 0.0f;
	HoldTime = 0.4f;

	ControlPadIndex = NO_INDEX;
	ActivePadIndex = NO_INDEX;

	UpdateClock = mm::Time::GetNowTicks();

	for (uint32 i = 1; i < fw::PadVibration_COUNT; ++i)
	{
		mm::Str256 Path = mm::Str256::Format("/bnvib/%s.bnvib", VibrationFileNames[i]);

		Path.MakeLower();

		VibrationResources[i] = fw::CommonResource::Request(ml::Mem_Debug, Path, ml::FILE_PRIO_DEFAULT, false);
	}

	return true;
}

bool fw::PadManager::Finalize()
{
	for (uint32 i = 1; i < fw::PadVibration_COUNT; ++i)
	{
		mm::SafeRelease(VibrationResources[i]);
	}

	StopVibration();

	return true;
}

bool fw::PadManager::IsInitialized() const
{
	if (not ml::DevicePad::IsInitialized())
	{
		return false;
	}

	return Manager::IsInitialized();
}

void fw::PadManager::IWorkCpuCallback_BeginFrame()
{
	if (not IsInitialized())
	{
		UpdateClock = mm::Time::GetNowTicks();

		return;
	}

	uint64 PrevClock = UpdateClock;

	UpdateClock = mm::Time::GetNowTicks();

	fw::UpdateInfo UpdateInfo(mm::Time::TicksToSec(UpdateClock - PrevClock));

	Update(UpdateInfo);
}

void fw::PadManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < ml::PAD_MAX; ++i)
	{
		if (mm::Bit::Test(EnabledPadBitmap, i))
		{
			ml::PadButtonBitmap PrevButtonBitmap = PadData[i].Button;

			QueryPadData(i);
			UpdatePadData(i, PrevButtonBitmap, InUpdateInfo.ElapsedRealTime);
		}
		else
		{
			PadData[i] = fw::PadData();
		}
	}

	UpdateControlPad();

	if (ControlPadIndex == NO_INDEX)
	{
		ControlPadData = fw::PadData();
	}
	else
	{
		ControlPadData = PadData[ControlPadIndex];
	}
}

bool fw::PadManager::IsVibrationLoaded()
{
	for (uint32 i = 1; i < fw::PadVibration_COUNT; ++i)
	{
		if (not VibrationResources[i]->IsLoaded())
		{
			return false;
		}
	}

	for (uint32 i = 1; i < fw::PadVibration_COUNT; ++i)
	{
		ml::DevicePad::LoadVibration(i - 1, VibrationResources[i]->GetAssetData(), VibrationResources[i]->GetAssetSize());
	}

	return true;
}

void fw::PadManager::QueryPadData(uint32 InIndex)
{
	fw::PadData& Data = PadData[InIndex];

	Data.Button = ml::DevicePad::GetButton(InIndex);
	Data.Down = ml::DevicePad::GetDown(InIndex);
	Data.Up = ml::DevicePad::GetUp(InIndex);
	Data.DoubleClick = ml::DevicePad::GetDoubleClick(InIndex);
	Data.ALX = ml::DevicePad::GetALX(InIndex);
	Data.ALY = ml::DevicePad::GetALY(InIndex);
	Data.ARX = ml::DevicePad::GetARX(InIndex);
	Data.ARY = ml::DevicePad::GetARY(InIndex);
}

void fw::PadManager::UpdatePadData(uint32 InIndex, ml::PadButtonBitmap InPrevButtonBitmap, float InDeltaTime)
{
	fw::PadData& Data = PadData[InIndex];

	Data.bConnected = ml::DevicePad::IsConnected(InIndex);
	Data.Index = InIndex;

	UpdateThumbAxisButton(InIndex, InPrevButtonBitmap, Data.ALX, ml::PadButton_LThumbLeft, ml::PadButton_LThumbRight);
	UpdateThumbAxisButton(InIndex, InPrevButtonBitmap, Data.ALY, ml::PadButton_LThumbDown, ml::PadButton_LThumbUp);
	UpdateThumbAxisButton(InIndex, InPrevButtonBitmap, Data.ARX, ml::PadButton_RThumbLeft, ml::PadButton_RThumbRight);
	UpdateThumbAxisButton(InIndex, InPrevButtonBitmap, Data.ARY, ml::PadButton_RThumbDown, ml::PadButton_RThumbUp);

	UpdateRepeat(InIndex, InDeltaTime);
	UpdateLongPress(InIndex);
	UpdateHold(InIndex, InDeltaTime);

	if (mm::Vec2::LengthSqr(mm::Vec2(Data.ALX, Data.ALY)) < mm::Vec2::LengthSqr(mm::Vec2(Data.ALXThreshold, Data.ALYThreshold)))
	{
		Data.ALX = 0.0f;
		Data.ALY = 0.0f;
	}

	if (mm::Vec2::LengthSqr(mm::Vec2(Data.ARX, Data.ARY)) < mm::Vec2::LengthSqr(mm::Vec2(Data.ARXThreshold, Data.ARYThreshold)))
	{
		Data.ARX = 0.0f;
		Data.ARY = 0.0f;
	}
}

void fw::PadManager::UpdateControlPad()
{
	uint32 NewActivePadIndex = ml::DevicePad::GetActivePadIndex();

	if (NewActivePadIndex == NO_INDEX)
	{
		ActivePadIndex = NewActivePadIndex;
	}
	else
	{
		uint32 PrevActivePadIndex = ActivePadIndex;

		if (PadData[NewActivePadIndex].bConnected)
		{
			ActivePadIndex = NewActivePadIndex;
		}
		else
		{
			ActivePadIndex = NO_INDEX;
		}

		if (PrevActivePadIndex != ActivePadIndex and ActivePadIndex != NO_INDEX)
		{
			ControlPadIndex = ActivePadIndex;

			return;
		}
	}
}

void fw::PadManager::UpdateThumbAxisButton(uint32 InIndex, ml::PadButtonBitmap InPrevButtonBitmap, float InAxisValue, ml::PadButton InLowButton, ml::PadButton InHighButton)
{
	fw::PadData& Data = PadData[InIndex];

	Data.Button.Clear(InLowButton);
	Data.Button.Clear(InHighButton);
	Data.Down.Clear(InLowButton);
	Data.Down.Clear(InHighButton);
	Data.Up.Clear(InLowButton);
	Data.Up.Clear(InHighButton);

	if (mm::Math::Abs(InAxisValue) <= 0.6f)
	{
		if (InPrevButtonBitmap.Test(InHighButton))
		{
			Data.Up.Set(InHighButton);
		}
		else if (InPrevButtonBitmap.Test(InLowButton))
		{
			Data.Up.Set(InLowButton);
		}
	}
	else if (InAxisValue > 0.0f)
	{
		Data.Button.Set(InHighButton);

		if (not InPrevButtonBitmap.Test(InHighButton))
		{
			Data.Down.Set(InHighButton);
		}
	}
	else
	{
		Data.Button.Set(InLowButton);

		if (not InPrevButtonBitmap.Test(InLowButton))
		{
			Data.Down.Set(InLowButton);
		}
	}
}

void fw::PadManager::UpdateRepeat(uint32 InIndex, float InDeltaTime)
{
	fw::PadData& Data = PadData[InIndex];

	Data.Repeat = Data.Down;

	for (uint32 i = 0; i < ml::PadButton_COUNT; ++i)
	{
		ml::PadButton Button = (ml::PadButton)i;
		fw::PadButtonWork& Work = PadButtonWork[InIndex][i];

		if (Data.Button.Test(Button))
		{
			Work.RepeatElapsedTime += InDeltaTime;

			float RepeatTime;

			if (Work.bRepeatContinue)
			{
				RepeatTime = RepeatContinueTime;
			}
			else
			{
				RepeatTime = RepeatFirstTime;
			}

			if (Work.RepeatElapsedTime >= RepeatTime)
			{
				Data.Repeat.Set(Button);

				Work.RepeatElapsedTime = 0.0f;
				Work.bRepeatContinue = true;
			}
		}
		else
		{
			Work.RepeatElapsedTime = 0.0f;
			Work.bRepeatContinue = false;
		}
	}
}

void fw::PadManager::UpdateHold(uint32 InIndex, float InDeltaTime)
{
	fw::PadData& Data = PadData[InIndex];

	Data.Hold.Clear();

	for (uint32 i = 0; i < ml::PadButton_COUNT; ++i)
	{
		ml::PadButton Button = (ml::PadButton)i;
		fw::PadButtonWork& Work = PadButtonWork[InIndex][i];

		if (Data.Button.Test(Button))
		{
			if (Work.HoldElapsedTime <= HoldTime)
			{
				Work.HoldElapsedTime += InDeltaTime;
			}
			else
			{
				Data.Hold.Set(Button);
			}
		}
		else
		{
			Work.HoldElapsedTime = 0.0f;
		}
	}
}

void fw::PadManager::UpdateLongPress(uint32 InIndex)
{
	fw::PadData& Data = PadData[InIndex];

	Data.LongPress.Clear();

	for (uint32 i = 0; i < ml::PadButton_COUNT; ++i)
	{
		ml::PadButton Button = (ml::PadButton)i;
		fw::PadButtonWork& Work = PadButtonWork[InIndex][i];

		if (not Data.Button.Test(Button))
		{
			if (Work.HoldElapsedTime > LongPressTime and Work.HoldElapsedTime < HoldTime)
			{
				Data.LongPress.Set(Button);
			}
		}
	}
}
