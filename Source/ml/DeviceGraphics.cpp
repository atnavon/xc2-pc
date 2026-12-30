#include "DeviceGraphics.h"

#include "Device.h"
#include "DeviceFile.h"
#include "DrManager.h"
#include "WorkCpu.h"
#include "WorkSystem.h"
#include "WorkUtil.h"

#include "grlib/ColorTarget.h"
#include "grlib/Device.h"
#include "grlib/Display.h"
#include "grlib/ShaderCompiler.h"
#include "grlib/State.h"

#include "mm/PlatformWindows.h"
#include "mm/Threading.h"
#include "mm/Vector.h"

void ml::DeviceGraphics::SetCreateDeviceCallback(ml::CreateDeviceCallback InCallback)
{
	CreateDeviceCallback = InCallback;
}

void ml::DeviceGraphics::SetMaxFrameRate(uint32 InFrameRate)
{
	MaxFrameRate = InFrameRate;
}

uint32 ml::DeviceGraphics::GetMaxFrameRate()
{
	return MaxFrameRate;
}

uint32 ml::DeviceGraphics::GetScreenWidth()
{
	return grlib::Display::Get().GetWidth();
}

uint32 ml::DeviceGraphics::GetScreenHeight()
{
	return grlib::Display::Get().GetHeight();
}

void ml::DeviceGraphics::RenderBegin()
{
	if (not This)
	{
		return;
	}

	if (not This->IsRunning() or This->IsShuttingDown())
	{
		return;
	}

	grlib::Device::Get().Begin();
	grlib::State::GetMainColorTarget()->ClearColor(This->ClearColor.V);
	grlib::State::SetMainColorTarget();
}

void ml::DeviceGraphics::RenderEnd()
{
	if (not This)
	{
		return;
	}

	if (not This->IsRunning() or This->IsShuttingDown())
	{
		return;
	}

	grlib::Device::Get().End();
}

void ml::DeviceGraphics::RenderSync()
{
	if (not This)
	{
		return;
	}

	if (not This->IsRunning() or This->IsShuttingDown())
	{
		return;
	}

	ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), SyncThreadEntry, This, nullptr, ml::WorkRootState::IsThreadedRender() ? UINT32_MAX : 1);

	uint64 FrameStartClock = ml::WorkCpu::GetFrameStartClock();
	uint32 MaxFrameRate = GetMaxFrameRate();

	if (MaxFrameRate != 0)
	{
		double MaxFrameTime = 1.0 / MaxFrameRate;
		double ElapsedTimeSec = mm::Time::GetElapsedSec(FrameStartClock);

		while (ElapsedTimeSec <= MaxFrameTime)
		{
			mm::Threading::Yield();

			ElapsedTimeSec = mm::Time::GetElapsedSec(FrameStartClock);
		}
	}
}

uint32 ml::DeviceGraphics::InitializeThreadEntry(void* InParam1, void* InParam2)
{
	const grlib::DeviceParams* DeviceParams = mm::Cast<grlib::DeviceParams>(InParam1);

	grlib::Device::Get().Initialize(*DeviceParams);

	return 0;
}

uint32 ml::DeviceGraphics::FinalizeThreadEntry(void* InParam1, void* InParam2)
{
	mm::Delete(ml::WorkUtil::GetWorkMem(), grlib::Device::GetPtr());

	return 0;
}

uint32 ml::DeviceGraphics::SyncThreadEntry(void* InParam1, void* InParam2)
{
	grlib::Display::Get().SetUnlimitedFrameRate(GetMaxFrameRate() == 0);
	grlib::Device::Get().Swap();

	return 0;
}

void ml::DeviceGraphics::ShaderCacheEnumCallback(const char* InPath, grlib::ShaderCompilerFormat InFormat, mm::Vector<mm::Str256>& InFiles)
{
	static constexpr char CachePath[] = "/shadercache/";

	mm::Str256 Path;

	switch (InFormat)
	{
		case grlib::ShaderCompilerFormat_Binary:
			Path.Append("user:");
			break;
		case grlib::ShaderCompilerFormat_SpirV:
			Path.Append("rom:");
			break;
	}

	Path.Append(CachePath);
	Path.Append(InPath);

	uint32 PrevCount = InFiles.GetSize();
	ml::DeviceFileEnumParams Params;

	Params.bRecursive = false;
	Params.bPrefix = false;

	ml::DeviceFile::EnumFiles(Path, Params, InFiles);

	for (uint32 i = PrevCount; i < InFiles.GetSize(); ++i)
	{
		InFiles[i].Remove(0, mm::CountOf(CachePath) - 1);
	}
}

void* ml::DeviceGraphics::ShaderCacheReadCallback(const char* InPath, grlib::ShaderCompilerFormat InFormat, mm::MemHandle InMemHandle)
{
	mm::Str256 Path;

	switch (InFormat)
	{
		case grlib::ShaderCompilerFormat_Binary:
			Path.Append("user:/shadercache/");
			break;
		case grlib::ShaderCompilerFormat_SpirV:
			Path.Append("rom:/shadercache/");
			break;
	}

	Path.Append(InPath);

	ml::DeviceFileReadParams Params;

	Params.MemHandle = InMemHandle;

	void* Data = nullptr;

	if (not ml::DeviceFile::ReadSync(Path, Params, &Data))
	{
		return Data;
	}

	return Data;
}

void ml::DeviceGraphics::ShaderCacheWriteCallback(const char* InPath, const void* InData, uint32 InSize)
{
	mm::Str256 Path;

	Path.Append("user://shadercache/");
	Path.Append(InPath);

	ml::DeviceFileWriteParams Params;

	Params.Buffer = InData;
	Params.WriteSize = InSize;

	ml::DeviceFile::WriteSync(Path, Params);
}

void ml::DeviceGraphics::TakeScreenshot()
{
	ml::DrManager::Get().TakeScreenshot();
}

void ml::DeviceGraphics::SaveScreenshot(const void* InData, uint32 InWidth, uint32 InHeight)
{
	BITMAPFILEHEADER FileHeader = {};
	BITMAPINFOHEADER InfoHeader = {};

	InfoHeader.biSize = sizeof(BITMAPINFOHEADER);
	InfoHeader.biWidth = InWidth;
	InfoHeader.biHeight = mm::Math::Neg(InHeight);
	InfoHeader.biPlanes = 1;
	InfoHeader.biBitCount = 32;
	InfoHeader.biCompression = BI_BITFIELDS;
	InfoHeader.biSizeImage = InWidth * InHeight * sizeof(uint32);

	constexpr DWORD Bitfields[4] =
	{
		0x000000FF,
		0x0000FF00,
		0x00FF0000,
		0xFF000000,
	};

	FileHeader.bfType = 'MB';
	FileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + sizeof(Bitfields);
	FileHeader.bfSize = FileHeader.bfOffBits + InfoHeader.biSizeImage;

	This->ScreenshotIndex++;

	mm::Str256 Path;

	Path.Append("screenshot:/");
	Path.AppendFormat("%d", This->ScreenshotIndex);
	Path.Append(".bmp");

	if (ml::DeviceFileHandle* FileHandle = ml::DeviceFile::OpenWriteSync(Path))
	{
		ml::DeviceFileWriteParams WriteParams;

		WriteParams.Buffer = &FileHeader;
		WriteParams.WriteSize = sizeof(FileHeader);

		ml::DeviceFile::WriteSync(FileHandle, WriteParams);

		WriteParams.WriteOffset += WriteParams.WriteSize;
		WriteParams.Buffer = &InfoHeader;
		WriteParams.WriteSize = sizeof(InfoHeader);

		ml::DeviceFile::WriteSync(FileHandle, WriteParams);

		WriteParams.WriteOffset += WriteParams.WriteSize;
		WriteParams.Buffer = &Bitfields;
		WriteParams.WriteSize = sizeof(Bitfields);

		ml::DeviceFile::WriteSync(FileHandle, WriteParams);

		WriteParams.WriteOffset += WriteParams.WriteSize;
		WriteParams.Buffer = InData;
		WriteParams.WriteSize = InfoHeader.biSizeImage;

		ml::DeviceFile::WriteSync(FileHandle, WriteParams);

		ml::DeviceFile::CloseSync(FileHandle);
	}
}

ml::DeviceGraphics::DeviceGraphics(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 8)
{
}

bool ml::DeviceGraphics::StandbyLogin()
{
	if (not ml::WorkCpu::IsInitialized())
	{
		return false;
	}

	grlib::ShaderCompilerParams ShaderCompilerParams;

#if MM_DEBUG
	ShaderCompilerParams.Mode = grlib::ShaderCompilerMode_Cache;
#else
	ShaderCompilerParams.Mode = grlib::ShaderCompilerMode_PreloadAll;
#endif
	ShaderCompilerParams.ThreadCount = 4;
	ShaderCompilerParams.CacheEnumCallback = ShaderCacheEnumCallback;
	ShaderCompilerParams.CacheReadCallback = ShaderCacheReadCallback;
	ShaderCompilerParams.CacheWriteCallback = ShaderCacheWriteCallback;

	grlib::DeviceParams DeviceParams;

	DeviceParams.MemHandle = ml::Mem_Graphics;
	DeviceParams.InstanceHandle = ml::Device::Get().GetInstanceHandle();
	DeviceParams.WindowHandle = ml::Device::Get().GetWindowHandle();
	DeviceParams.ApplicationName = ml::WorkRootState::GetParam().ApplicationName;
	DeviceParams.ShaderCompiler = &ShaderCompilerParams;

#if GRLIB_STREAMLINE
	DISPLAY_DEVICEW DisplayDevice = { .cb = sizeof(DisplayDevice) };

	for (DWORD i = 0; EnumDisplayDevicesW(nullptr, i, &DisplayDevice, 0); ++i)
	{
		if (DisplayDevice.StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE
			and wcsstr(DisplayDevice.DeviceID, L"VEN_10DE"))
		{
			DeviceParams.bStreamline = true;

			break;
		}
	}
#endif

#if GRLIB_FIDELITYFX
	DeviceParams.bFidelityFX = true;
#endif

	if (CreateDeviceCallback)
	{
		CreateDeviceCallback(DeviceParams);
	}

	grlib::Device::Create(ml::WorkUtil::GetWorkMem());

	ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), InitializeThreadEntry, &DeviceParams, nullptr);

	mm::Vector<mm::Str256> ScreenshotFiles;

	ScreenshotFiles.Initialize(ml::Mem_Temp);

	ml::DeviceFile::EnumFiles("screenshot:/", ml::DeviceFileEnumParams(), ScreenshotFiles);

	ScreenshotIndex = 0;

	for (mm::Str256& ExistingScreenshot : ScreenshotFiles)
	{
		if (ExistingScreenshot.EndsWith(".bmp"))
		{
			ExistingScreenshot.Remove(ExistingScreenshot.GetLength() - 4, 4);

			ScreenshotIndex = mm::Math::Max(mm::String::ToInt(&ExistingScreenshot[1]), ScreenshotIndex);
		}
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::DeviceGraphics::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::WorkSystem::GetPtr())
	{
		return false;
	}

	if (grlib::Device::GetPtr())
	{
		ml::WorkCpu::RunSingle(ml::WorkCpu::GetRenderCpu(), FinalizeThreadEntry, nullptr, nullptr);

		return false;
	}

	return ml::WorkObj::StandbyLogout();
}

void ml::DeviceGraphics::SetClearColor(const mm::Col4& InColor)
{
	ClearColor = InColor;
}

const mm::Col4& ml::DeviceGraphics::GetClearColor() const
{
	return ClearColor;
}
