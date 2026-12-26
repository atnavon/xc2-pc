#include "Device.h"

#include "DeviceFile.h"
#include "DeviceGraphics.h"
#include "DeviceKeyboard.h"
#include "DeviceMouse.h"
#include "DevicePad.h"
#include "WorkControl.h"
#include "WorkCpu.h"
#include "WorkSystem.h"
#include "WorkUtil.h"

#include "mm/PlatformWindows.h"

void ml::Device::Create()
{
	ml::WorkUtil::CreateWork<ml::Device>("Device", ml::WorkControl::GetPtr());
}

bool ml::Device::IsInitialized()
{
	if (not This)
	{
		return false;
	}

	return This->IsRunning();
}

int64 ml::Device::WndProc(::HWND InWindowHandle, uint32 InMessage, uint64 InParam1, int64 InParam2)
{
	switch (InMessage)
	{
		case WM_CLOSE:
		{
#if MM_DEBUG
			ml::WorkRootState::ShutdownApp();
#else
			TerminateProcess(GetCurrentProcess(), 0);
#endif

			return 0;
		}
		case WM_SETFOCUS:
		{
			::SetFocus(This->RenderWindowHandle);

			break;
		}
		case WM_ACTIVATE:
		{
			This->bActivate = InParam1 != WA_INACTIVE;

			This->UpdateActivate();

			for (const ml::WindowMessageHandler& Handler : This->MessageHandlers)
			{
				int64 Result = 0;

				if (Handler.Callback(Result, This->RenderWindowHandle, InMessage, InParam1, InParam2))
				{
					return Result;
				}
			}

			break;
		}
		case WM_ACTIVATEAPP:
		{
			This->bActivateApp = InParam1 != FALSE;

			This->UpdateActivate();

			for (const ml::WindowMessageHandler& Handler : This->MessageHandlers)
			{
				int64 Result = 0;

				if (Handler.Callback(Result, This->RenderWindowHandle, InMessage, InParam1, InParam2))
				{
					return Result;
				}
			}

			break;
		}
	}

	return ::DefWindowProcA(InWindowHandle, InMessage, InParam1, InParam2);
}

int64 ml::Device::RenderWndProc(HWND InWindowHandle, uint32 InMessage, uint64 InParam1, int64 InParam2)
{
	switch (InMessage)
	{
		case WM_KEYUP:
		{
			if (InParam1 == VK_SNAPSHOT and (::GetKeyState(VK_CONTROL) & 0x8000))
			{
				ml::DeviceGraphics::Get().TakeScreenshot();

				return 0;
			}

			break;
		}
		case WM_SYSKEYDOWN:
		{
			if (InParam1 == VK_RETURN)
			{
				This->ToggleFullscreen();

				return 0;
			}
			else if (InParam1 == VK_F4)
			{
				This->Close();

				return 0;
			}

			break;
		}
		case WM_SYSKEYUP:
		{
			if (InParam1 == VK_RETURN)
			{
				return 0;
			}

			break;
		}
		case WM_SETCURSOR:
		{
			if (LOWORD(InParam2) == HTCLIENT)
			{
				::SetCursor(This->bFullscreen ? nullptr : ::LoadCursorA(nullptr, IDC_ARROW));

				return TRUE;
			}

			break;
		}
	}

	for (const ml::WindowMessageHandler& Handler : This->MessageHandlers)
	{
		int64 Result = 0;

		if (Handler.Callback(Result, InWindowHandle, InMessage, InParam1, InParam2))
		{
			return Result;
		}
	}

	return ::DefWindowProcA(InWindowHandle, InMessage, InParam1, InParam2);
}

ml::Device::Device(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 32)
{
}

void ml::Device::Update()
{
	UpdateFullscreen();
	UpdateRenderWindow();

	for (const ml::WindowMessageHandler& Handler : This->MessageHandlers)
	{
		int64 Result = 0;

		Handler.Callback(Result, RenderWindowHandle, WM_INPUT_BEGIN, 0, 0);
	}

	::MSG Message;

	while (::PeekMessageW(&Message, nullptr, 0, 0, PM_REMOVE))
	{
		::TranslateMessage(&Message);
		::DispatchMessageW(&Message);
	}

	for (const ml::WindowMessageHandler& Handler : This->MessageHandlers)
	{
		int64 Result = 0;

		Handler.Callback(Result, RenderWindowHandle, WM_INPUT_END, 0, 0);
	}
}

bool ml::Device::StandbyLogin()
{
	if (not WindowHandle)
	{
		static ::LPCSTR WindowClassName = "ml::Window";
		static ::LPCSTR RenderWindowClassName = "ml::RenderWindow";

		::SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

		InstanceHandle = ::GetModuleHandleA(nullptr);

		::WNDCLASSA WindowClass = {};

		WindowClass.lpfnWndProc = WndProc;
		WindowClass.hInstance = InstanceHandle;
		WindowClass.hIcon = ::LoadIconA(InstanceHandle, MAKEINTRESOURCEA(1));
		WindowClass.lpszClassName = WindowClassName;
		WindowClass.hbrBackground = (HBRUSH)::GetStockObject(BLACK_BRUSH);

		WindowClassHandle = ::RegisterClassA(&WindowClass);

		uint32 Width = 1280;
		uint32 Height = 720;
		uint32 ScreenWidth = ::GetSystemMetrics(SM_CXSCREEN);
		uint32 ScreenHeight = ::GetSystemMetrics(SM_CYSCREEN);

		if (ScreenWidth > Width * 2 and ScreenHeight > Height * 2)
		{
			Width *= 2;
			Height *= 2;
		}

		::RECT ClientRect;

		ClientRect.left = 200;
		ClientRect.right = 200 + Width;
		ClientRect.bottom = 200 + Height;
		ClientRect.top = 200;

		::AdjustWindowRectEx(&ClientRect, WS_OVERLAPPEDWINDOW, false, 0);

		WindowHandle = ::CreateWindowExA(
			0,
			WindowClassName,
			ml::WorkRootState::GetParam().ApplicationName,
			WS_OVERLAPPEDWINDOW,
			ClientRect.left,
			ClientRect.top,
			ClientRect.right - ClientRect.left,
			ClientRect.bottom - ClientRect.top,
			nullptr,
			nullptr,
			InstanceHandle,
			nullptr);

		::GetClientRect(WindowHandle, &ClientRect);

		MM_ASSERT(ClientRect.left == 0 and ClientRect.right == Width and ClientRect.top == 0 and ClientRect.bottom == Height);

		::ShowWindow(WindowHandle, SW_SHOWNORMAL);

		::WNDCLASSA RenderWindowClass = {};

		RenderWindowClass.lpfnWndProc = RenderWndProc;
		RenderWindowClass.hInstance = InstanceHandle;
		RenderWindowClass.lpszClassName = RenderWindowClassName;
		RenderWindowClass.hbrBackground = (HBRUSH)::GetStockObject(BLACK_BRUSH);

		RenderWindowClassHandle = ::RegisterClassA(&RenderWindowClass);

		float Aspect = mm::Math::FDiv(Width, Height);
		float IdealAspect = mm::Math::FDiv(16, 9);
		uint32 RenderWidth = Width;
		uint32 RenderHeight = Height;

		if (Aspect > IdealAspect)
		{
			RenderWidth = mm::Math::Ceil(Height * IdealAspect);
		}
		else if (Aspect < IdealAspect)
		{
			RenderHeight = mm::Math::Ceil(Width / IdealAspect);
		}

		uint32 RenderX = (Width - RenderWidth) / 2;
		uint32 RenderY = (Height - RenderHeight) / 2;

		RenderWindowHandle = ::CreateWindowExA(
			WS_EX_NOACTIVATE,
			RenderWindowClassName,
			"",
			WS_CHILD | WS_VISIBLE,
			RenderX,
			RenderY,
			RenderWidth,
			RenderHeight,
			WindowHandle,
			nullptr,
			InstanceHandle,
			nullptr);

		::ShowWindow(RenderWindowHandle, SW_SHOWNORMAL);
		::UpdateWindow(RenderWindowHandle);
		::SetFocus(RenderWindowHandle);
	}

	if (not CreateDevice())
	{
		return false;
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::Device::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::WorkSystem::GetPtr())
	{
		return false;
	}

	::DestroyWindow(RenderWindowHandle);
	::DestroyWindow(WindowHandle);
	::UnregisterClassA((::LPCSTR)RenderWindowClassHandle, InstanceHandle);
	::UnregisterClassA((::LPCSTR)WindowClassHandle, InstanceHandle);

	WindowHandle = nullptr;
	RenderWindowHandle = nullptr;

	return ml::WorkObj::StandbyLogout();
}

bool ml::Device::CreateDevice()
{
	if (not ml::DeviceFile::GetPtr())
	{
		ml::WorkUtil::CreateWork<ml::DeviceFile>("DeviceFile", this);
	}

	if (not ml::DeviceFile::Get().IsRunning())
	{
		return false;
	}

	if (not ml::DeviceGraphics::GetPtr())
	{
		ml::WorkUtil::CreateWork<ml::DeviceGraphics>("DeviceGraphics", this);
	}

	if (not ml::DeviceGraphics::Get().IsRunning())
	{
		return false;
	}

	if (not ml::DeviceKeyboard::GetPtr())
	{
		ml::WorkUtil::CreateWork<ml::DeviceKeyboard>("DeviceKeyboard", this);
	}

	if (not ml::DeviceKeyboard::Get().IsRunning())
	{
		return false;
	}

	if (not ml::DeviceMouse::GetPtr())
	{
		ml::WorkUtil::CreateWork<ml::DeviceMouse>("DeviceMouse", this);
	}

	if (not ml::DeviceMouse::Get().IsRunning())
	{
		return false;
	}

	if (not ml::DevicePad::GetPtr())
	{
		ml::WorkUtil::CreateWork<ml::DevicePad>("DevicePad", this);
	}

	if (not ml::DevicePad::Get().IsRunning())
	{
		return false;
	}

	return true;
}

void ml::Device::Close()
{
	::PostMessageA(WindowHandle, WM_CLOSE, 0, 0);
}

void ml::Device::UpdateRenderWindow()
{
	::RECT ClientRect;

	::GetClientRect(WindowHandle, &ClientRect);

	uint32 Width = ClientRect.right - ClientRect.left;
	uint32 Height = ClientRect.bottom - ClientRect.top;
	float Aspect = mm::Math::FDiv(Width, Height);
	float IdealAspect = mm::Math::FDiv(16, 9);
	uint32 RenderWidth = Width;
	uint32 RenderHeight = Height;

	if (Aspect > IdealAspect)
	{
		RenderWidth = mm::Math::Ceil(Height * IdealAspect);
	}
	else if (Aspect < IdealAspect)
	{
		RenderHeight = mm::Math::Ceil(Width / IdealAspect);
	}

	uint32 RenderX = (Width - RenderWidth) / 2;
	uint32 RenderY = (Height - RenderHeight) / 2;

	::MoveWindow(RenderWindowHandle, RenderX, RenderY, RenderWidth, RenderHeight, TRUE);
}

void ml::Device::UpdateFullscreen()
{
	if (bFullscreen == bPendingFullscreen)
	{
		return;
	}

	bFullscreen = bPendingFullscreen;

	static ::WINDOWPLACEMENT WindowPlacement = { sizeof(WindowPlacement) };
	::DWORD WindowStyle = ::GetWindowLongA(WindowHandle, GWL_STYLE);

	if (bFullscreen)
	{
		::MONITORINFO MonitorInfo = { sizeof(MonitorInfo) };

		if (::GetWindowPlacement(WindowHandle, &WindowPlacement) and ::GetMonitorInfoA(::MonitorFromWindow(WindowHandle, MONITOR_DEFAULTTOPRIMARY), &MonitorInfo))
		{
			::SetWindowLongA(WindowHandle, GWL_STYLE, WindowStyle & ~WS_OVERLAPPEDWINDOW);
			::SetWindowPos(WindowHandle, HWND_TOP, MonitorInfo.rcMonitor.left, MonitorInfo.rcMonitor.top, MonitorInfo.rcMonitor.right - MonitorInfo.rcMonitor.left, MonitorInfo.rcMonitor.bottom - MonitorInfo.rcMonitor.top, SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
		}
	}
	else
	{
		::SetWindowLongA(WindowHandle, GWL_STYLE, WindowStyle | WS_OVERLAPPEDWINDOW);
		::SetWindowPlacement(WindowHandle, &WindowPlacement);
		::SetWindowPos(WindowHandle, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
	}
}

void ml::Device::ToggleFullscreen()
{
	SetFullscreen(not IsFullscreen());
}

void ml::Device::SetFullscreen(bool bInEnable)
{
	bPendingFullscreen = bInEnable;
}

bool ml::Device::IsFullscreen() const
{
	return bPendingFullscreen;
}

void ml::Device::UpdateActivate()
{
	ml::WorkCpu::Get().SetBackground(not bActivate or not bActivateApp);
}

uint32 ml::Device::AddMessageHandler(uint32 InPriority, const ml::WindowMessageCallback& InCallback)
{
	ml::WindowMessageHandler& Handler = MessageHandlers.InsertWhere([InPriority](const ml::WindowMessageHandler& IterHandler)
	{
		return InPriority >= IterHandler.Priority;
	});

	Handler.Id = MessageHandlerIdCounter.Next();
	Handler.Priority = InPriority;
	Handler.Callback = InCallback;

	return Handler.Id;
}

void ml::Device::RemoveMessageHandler(uint32 InId)
{
	MessageHandlers.RemoveWhere([InId](const ml::WindowMessageHandler& IterHandler)
	{
		return IterHandler.Id == InId;
	});
}

::HINSTANCE ml::Device::GetInstanceHandle() const
{
	return InstanceHandle;
}

HWND ml::Device::GetRootWindowHandle() const
{
	return WindowHandle;
}

::HWND ml::Device::GetWindowHandle() const
{
	return RenderWindowHandle;
}
