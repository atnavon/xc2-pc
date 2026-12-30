#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

using CreateDeviceCallback = void(*)(grlib::DeviceParams& OutParams);

class DeviceGraphics : public ml::WorkObj, public mm::PtrSingleton<ml::DeviceGraphics>
{
public:
	static void SetCreateDeviceCallback(ml::CreateDeviceCallback InCallback);
	static void SetMaxFrameRate(uint32 InFrameRate);
	static uint32 GetMaxFrameRate();
	static uint32 GetScreenWidth();
	static uint32 GetScreenHeight();
	static void RenderBegin();
	static void RenderEnd();
	static void RenderSync();
	static uint32 InitializeThreadEntry(void* InParam1, void* InParam2);
	static uint32 FinalizeThreadEntry(void* InParam1, void* InParam2);
	static uint32 SyncThreadEntry(void* InParam1, void* InParam2);
	static void ShaderCacheEnumCallback(const char* InPath, grlib::ShaderCompilerFormat InFormat, mm::Vector<mm::Str256>& InFiles);
	static void* ShaderCacheReadCallback(const char* InPath, grlib::ShaderCompilerFormat InFormat, mm::MemHandle InMemHandle);
	static void ShaderCacheWriteCallback(const char* InPath, const void* InData, uint32 InSize);
	static void TakeScreenshot();
	static void SaveScreenshot(const void* InData, uint32 InWidth, uint32 InHeight);

	explicit DeviceGraphics(const char* InName, ml::WorkObj* InParent);
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	void SetClearColor(const mm::Col4& InColor);
	const mm::Col4& GetClearColor() const;

private:
	static inline ml::CreateDeviceCallback CreateDeviceCallback = nullptr;
	static inline uint32 MaxFrameRate = 0;

	mm::Col4 ClearColor = mm::Col4::Black;
	uint32 ScreenshotIndex = 0;
};

MM_NAMESPACE_END()
