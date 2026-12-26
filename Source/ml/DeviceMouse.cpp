#include "DeviceMouse.h"

#include "Device.h"
#include "WorkSystem.h"

#include "mm/PlatformWindows.h"

#include <windowsx.h>

static bool MouseMessageHandler(int64& OutResult, ::HWND InWindowHandle, uint32 InMessage, uint64 InParam1, int64 InParam2)
{
	ml::DeviceMouse& Mouse = ml::DeviceMouse::Get();

	if (not Mouse.IsEnable())
	{
		return false;
	}

	switch (InMessage)
	{
		case WM_INPUT_BEGIN:
		{
			Mouse.Begin();

			return true;
		}
		case WM_INPUT_END:
		{
			Mouse.End();

			return true;
		}
		case WM_ACTIVATEAPP:
		{
			if (InParam1 == FALSE)
			{
				Mouse.Deactivate();
			}

			return false;
		}
		case WM_ACTIVATE:
		{
			if (InParam1 == WA_INACTIVE)
			{
				Mouse.Deactivate();
			}

			return false;
		}
		case WM_MOUSEMOVE:
		{
			Mouse.SetPosition(GET_X_LPARAM(InParam2), GET_Y_LPARAM(InParam2));

			return true;
		}
		case WM_LBUTTONDOWN:
		{
			Mouse.SetButtonDown(ml::MouseButton_Left);

			return true;
		}
		case WM_LBUTTONUP:
		case WM_NCLBUTTONUP:
		{
			Mouse.SetButtonUp(ml::MouseButton_Left);

			return true;
		}
		case WM_RBUTTONDOWN:
		{
			Mouse.SetButtonDown(ml::MouseButton_Right);

			return true;
		}
		case WM_RBUTTONUP:
		case WM_NCRBUTTONUP:
		{
			Mouse.SetButtonUp(ml::MouseButton_Right);

			return true;
		}
		case WM_MBUTTONDOWN:
		{
			Mouse.SetButtonDown(ml::MouseButton_Middle);

			return true;
		}
		case WM_MBUTTONUP:
		case WM_NCMBUTTONUP:
		{
			Mouse.SetButtonUp(ml::MouseButton_Middle);

			return true;
		}
	}

	return false;
}

bool ml::DeviceMouse::IsInitialized()
{
	if (not This)
	{
		return false;
	}

	return This->IsRunning();
}

bool ml::DeviceMouse::IsButtonDown(ml::MouseButton InButton)
{
	if (not This)
	{
		return false;
	}

	return This->ButtonDown.Test(InButton);
}

bool ml::DeviceMouse::IsButtonUp(ml::MouseButton InButton)
{
	if (not This)
	{
		return false;
	}

	return This->ButtonUp.Test(InButton);
}

bool ml::DeviceMouse::IsButtonHold(ml::MouseButton InButton)
{
	if (not This)
	{
		return false;
	}

	return This->ButtonHold.Test(InButton);
}

void ml::DeviceMouse::SetLock(bool bInEnable)
{
	if (not This)
	{
		return;
	}

	This->bLock = bInEnable;

	if (bInEnable)
	{
		This->LockPosition = This->Position;
	}
}

void ml::DeviceMouse::SetDisp(bool bInEnable)
{
	if (not This)
	{
		return;
	}

	if (This->bDisp != bInEnable)
	{
		This->bDisp = bInEnable;

		::ShowCursor(bInEnable);
	}
}

ml::DeviceMouse::DeviceMouse(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent)
{
}

ml::DeviceMouse::~DeviceMouse()
{
}

bool ml::DeviceMouse::StandbyLogin()
{
	MessageHandlerId = ml::Device::Get().AddMessageHandler(0, MouseMessageHandler);

	return WorkObj::StandbyLogin();
}

bool ml::DeviceMouse::StandbyLogout()
{
	if (ml::WorkSystem::GetPtr())
	{
		return false;
	}

	ml::Device::Get().RemoveMessageHandler(MessageHandlerId);

	return WorkObj::StandbyLogout();
}

void ml::DeviceMouse::Begin()
{
	ButtonDown.Clear();
	ButtonUp.Clear();
	Move = mm::Vec2i32::Zero;
}

void ml::DeviceMouse::End()
{
	if (bLock)
	{
		Position = LockPosition;

		::POINT ClientPoint;

		ClientPoint.x = LockPosition.X;
		ClientPoint.y = LockPosition.Y;

		::ClientToScreen(ml::Device::Get().GetWindowHandle(), &ClientPoint);
		::SetCursorPos(ClientPoint.x, ClientPoint.y);
	}
}

void ml::DeviceMouse::Deactivate()
{
	ButtonHold.Clear();
}

void ml::DeviceMouse::SetPosition(int32 InX, int32 InY)
{
	mm::Vec2i32 PrevPosition = bLock ? LockPosition : Position;

	Position = mm::Vec2i32(InX, InY);
	Move += Position - PrevPosition;
}

void ml::DeviceMouse::SetButtonDown(ml::MouseButton InButton)
{
	if (not ButtonHold.Test(InButton))
	{
		ButtonDown.Set(InButton);
		ButtonHold.Set(InButton);
	}
}

void ml::DeviceMouse::SetButtonUp(ml::MouseButton InButton)
{
	if (ButtonHold.Test(InButton))
	{
		ButtonUp.Set(InButton);
		ButtonHold.Clear(InButton);
	}
}

void ml::DeviceMouse::SetEnable(bool bInEnable)
{
	bEnable = bInEnable;

	if (not bEnable)
	{
		ButtonUp.Clear();
		ButtonDown.Clear();
		ButtonHold.Clear();
	}
}

const mm::Vec2i32& ml::DeviceMouse::GetPosition() const
{
	return Position;
}

const mm::Vec2i32& ml::DeviceMouse::GetMove() const
{
	return Move;
}

mm::Vec2 ml::DeviceMouse::GetMoveNDC() const
{
	::RECT ClientRect;

	::GetClientRect(ml::Device::Get().GetWindowHandle(), &ClientRect);

	return mm::Vec2(Move.X / float(ClientRect.right - ClientRect.left), -(Move.Y / float(ClientRect.bottom - ClientRect.top)));
}

bool ml::DeviceMouse::IsEnable() const
{
	return bEnable;
}
