#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/Counter.h"
#include "mm/Function.h"
#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

#define WM_INPUT_BEGIN WM_APP + 0
#define WM_INPUT_END WM_APP + 1

using WindowMessageCallback = mm::Delegate<bool(int64&, ::HWND, uint32, uint64, int64)>;

struct WindowMessageHandler
{
	uint32 Id = 0;
	uint32 Priority = 0;
	ml::WindowMessageCallback Callback;
};

class Device : public ml::WorkObj, public mm::PtrSingleton<ml::Device>
{
public:
	static void Create();
	static bool IsInitialized();
	static int64 WndProc(::HWND InWindowHandle, uint32 InMessage, uint64 InParam1, int64 InParam2);
	static int64 RenderWndProc(::HWND InWindowHandle, uint32 InMessage, uint64 InParam1, int64 InParam2);

	explicit Device(const char* InName, ml::WorkObj* InParent);
	virtual void Update() override;
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
	bool CreateDevice();
	void Close();
	void UpdateRenderWindow();
	void UpdateFullscreen();
	void ToggleFullscreen();
	void SetFullscreen(bool bInEnable);
	bool IsFullscreen() const;
	void UpdateActivate();
	uint32 AddMessageHandler(uint32 InPriority, const ml::WindowMessageCallback& InCallback);
	void RemoveMessageHandler(uint32 InId);
	::HINSTANCE GetInstanceHandle() const;
	::HWND GetRootWindowHandle() const;
	::HWND GetWindowHandle() const;

private:
	mm::InlineVector<ml::WindowMessageHandler, 8> MessageHandlers;
	mm::FixedCounter<uint32, 1, UINT32_MAX> MessageHandlerIdCounter;
	::HINSTANCE InstanceHandle = nullptr;
	::HWND WindowHandle = nullptr;
	::HWND RenderWindowHandle = nullptr;
	uint16 WindowClassHandle = 0;
	uint16 RenderWindowClassHandle = 0;
	bool bActivate = true;
	bool bActivateApp = true;
	bool bFullscreen = false;
	bool bPendingFullscreen = false;
};

MM_NAMESPACE_END()
