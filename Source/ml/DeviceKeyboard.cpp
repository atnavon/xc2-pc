#include "DeviceKeyboard.h"

#include "Device.h"
#include "WorkSystem.h"

#include "mm/PlatformWindows.h"

static ml::KeyboardButton VKeyToButton(uint32 InVKey)
{
	switch (InVKey)
	{
		case 'A':
			return ml::KeyboardButton_A;
		case 'B':
			return ml::KeyboardButton_B;
		case 'C':
			return ml::KeyboardButton_C;
		case 'D':
			return ml::KeyboardButton_D;
		case 'E':
			return ml::KeyboardButton_E;
		case 'F':
			return ml::KeyboardButton_F;
		case 'G':
			return ml::KeyboardButton_G;
		case 'H':
			return ml::KeyboardButton_H;
		case 'I':
			return ml::KeyboardButton_I;
		case 'J':
			return ml::KeyboardButton_J;
		case 'K':
			return ml::KeyboardButton_K;
		case 'L':
			return ml::KeyboardButton_L;
		case 'M':
			return ml::KeyboardButton_M;
		case 'N':
			return ml::KeyboardButton_N;
		case 'O':
			return ml::KeyboardButton_O;
		case 'P':
			return ml::KeyboardButton_P;
		case 'Q':
			return ml::KeyboardButton_Q;
		case 'R':
			return ml::KeyboardButton_R;
		case 'S':
			return ml::KeyboardButton_S;
		case 'T':
			return ml::KeyboardButton_T;
		case 'U':
			return ml::KeyboardButton_U;
		case 'V':
			return ml::KeyboardButton_V;
		case 'W':
			return ml::KeyboardButton_W;
		case 'X':
			return ml::KeyboardButton_X;
		case 'Y':
			return ml::KeyboardButton_Y;
		case 'Z':
			return ml::KeyboardButton_Z;
		case '0':
		case VK_NUMPAD0:
			return ml::KeyboardButton_0;
		case '1':
		case VK_NUMPAD1:
			return ml::KeyboardButton_1;
		case '2':
		case VK_NUMPAD2:
			return ml::KeyboardButton_2;
		case '3':
		case VK_NUMPAD3:
			return ml::KeyboardButton_3;
		case '4':
		case VK_NUMPAD4:
			return ml::KeyboardButton_4;
		case '5':
		case VK_NUMPAD5:
			return ml::KeyboardButton_5;
		case '6':
		case VK_NUMPAD6:
			return ml::KeyboardButton_6;
		case '7':
		case VK_NUMPAD7:
			return ml::KeyboardButton_7;
		case '8':
		case VK_NUMPAD8:
			return ml::KeyboardButton_8;
		case '9':
		case VK_NUMPAD9:
			return ml::KeyboardButton_9;
		case VK_F1:
			return ml::KeyboardButton_F1;
		case VK_F2:
			return ml::KeyboardButton_F2;
		case VK_F3:
			return ml::KeyboardButton_F3;
		case VK_F4:
			return ml::KeyboardButton_F4;
		case VK_F5:
			return ml::KeyboardButton_F5;
		case VK_F6:
			return ml::KeyboardButton_F6;
		case VK_F7:
			return ml::KeyboardButton_F7;
		case VK_F8:
			return ml::KeyboardButton_F8;
		case VK_F9:
			return ml::KeyboardButton_F9;
		case VK_F10:
			return ml::KeyboardButton_F10;
		case VK_F11:
			return ml::KeyboardButton_F11;
		case VK_F12:
			return ml::KeyboardButton_F12;
		case VK_RETURN:
			return ml::KeyboardButton_Return;
		case VK_ESCAPE:
			return ml::KeyboardButton_Escape;
		case VK_TAB:
			return ml::KeyboardButton_Tab;
		case VK_SHIFT:
		case VK_LSHIFT:
		case VK_RSHIFT:
			return ml::KeyboardButton_Shift;
		case VK_CONTROL:
		case VK_LCONTROL:
		case VK_RCONTROL:
			return ml::KeyboardButton_Ctrl;
		case VK_MENU:
		case VK_LMENU:
		case VK_RMENU:
			return ml::KeyboardButton_Alt;
		case VK_LWIN:
		case VK_RWIN:
			return ml::KeyboardButton_Gui;
		case VK_SPACE:
			return ml::KeyboardButton_Space;
		case VK_BACK:
			return ml::KeyboardButton_Backspace;
		case VK_INSERT:
			return ml::KeyboardButton_Insert;
		case VK_DELETE:
			return ml::KeyboardButton_Delete;
		case VK_HOME:
			return ml::KeyboardButton_Home;
		case VK_END:
			return ml::KeyboardButton_End;
		case VK_PRIOR:
			return ml::KeyboardButton_PageUp;
		case VK_NEXT:
			return ml::KeyboardButton_PageDown;
		case VK_PAUSE:
			return ml::KeyboardButton_Pause;
		case VK_UP:
			return ml::KeyboardButton_Up;
		case VK_DOWN:
			return ml::KeyboardButton_Down;
		case VK_LEFT:
			return ml::KeyboardButton_Left;
		case VK_RIGHT:
			return ml::KeyboardButton_Right;
		case VK_OEM_COMMA:
			return ml::KeyboardButton_Comma;
		case VK_OEM_PERIOD:
		case VK_DECIMAL:
			return ml::KeyboardButton_Period;
		case VK_OEM_1:
			return ml::KeyboardButton_Semicolon;
		case VK_OEM_2:
			return ml::KeyboardButton_Slash;
		case VK_OEM_3:
			return ml::KeyboardButton_Tilde;
		case VK_OEM_4:
			return ml::KeyboardButton_OpenBracket;
		case VK_OEM_5:
		case VK_SEPARATOR:
			return ml::KeyboardButton_Backslash;
		case VK_OEM_6:
			return ml::KeyboardButton_CloseBracket;
		case VK_OEM_7:
			return ml::KeyboardButton_Quote;
		case VK_OEM_PLUS:
		case VK_ADD:
			return ml::KeyboardButton_Add;
		case VK_OEM_MINUS:
		case VK_SUBTRACT:
			return ml::KeyboardButton_Subtract;
		case VK_MULTIPLY:
			return ml::KeyboardButton_Multiply;
		case VK_DIVIDE:
			return ml::KeyboardButton_Divide;
	}

	return ml::KeyboardButton_COUNT;
}

static bool KeyboardMessageHandler(int64& OutResult, ::HWND InWindowHandle, uint32 InMessage, uint64 InParam1, int64 InParam2)
{
	ml::DeviceKeyboard& Keyboard = ml::DeviceKeyboard::Get();

	if (not Keyboard.IsEnable())
	{
		return false;
	}

	switch (InMessage)
	{
		case WM_INPUT_BEGIN:
		{
			Keyboard.Begin();

			return true;
		}
		case WM_ACTIVATEAPP:
		{
			if (InParam1 == FALSE)
			{
				Keyboard.Deactivate();
			}

			return false;
		}
		case WM_ACTIVATE:
		{
			if (InParam1 == WA_INACTIVE)
			{
				Keyboard.Deactivate();
			}

			return false;
		}
		case WM_SYSCHAR:
		case WM_CHAR:
		{
			if (InParam1 < UINT8_MAX)
			{
				Keyboard.AddCharDown(char(InParam1));
			}

			return true;
		}
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
		{
			ml::KeyboardButton Button = VKeyToButton(InParam1);

			if (Button != ml::KeyboardButton_COUNT)
			{
				Keyboard.SetButtonDown(Button);
			}

			return true;
		}
		case WM_SYSKEYUP:
		case WM_KEYUP:
		{
			ml::KeyboardButton Button = VKeyToButton(InParam1);

			if (Button != ml::KeyboardButton_COUNT)
			{
				Keyboard.SetButtonUp(Button);
			}

			return true;
		}
	}

	return false;
}

bool ml::DeviceKeyboard::IsInitialized()
{
	if (not This)
	{
		return false;
	}

	return This->IsRunning();
}

bool ml::DeviceKeyboard::IsButtonDown(ml::KeyboardButton InButton)
{
	if (not This)
	{
		return false;
	}

	return This->ButtonDown.Test(InButton);
}

bool ml::DeviceKeyboard::IsButtonUp(ml::KeyboardButton InButton)
{
	if (not This)
	{
		return false;
	}

	return This->ButtonUp.Test(InButton);
}

bool ml::DeviceKeyboard::IsButtonHold(ml::KeyboardButton InButton)
{
	if (not This)
	{
		return false;
	}

	return This->ButtonHold.Test(InButton);
}

uint32 ml::DeviceKeyboard::GetCharDownCount()
{
	if (not This)
	{
		return false;
	}

	return This->CharDown.GetSize();
}

char ml::DeviceKeyboard::GetCharDown(uint32 InIndex)
{
	if (not This)
	{
		return false;
	}

	return This->CharDown[InIndex];
}

ml::DeviceKeyboard::DeviceKeyboard(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent)
{
}

ml::DeviceKeyboard::~DeviceKeyboard()
{
}

bool ml::DeviceKeyboard::StandbyLogin()
{
	MessageHandlerId = ml::Device::Get().AddMessageHandler(0, KeyboardMessageHandler);

	return WorkObj::StandbyLogin();
}

bool ml::DeviceKeyboard::StandbyLogout()
{
	if (ml::WorkSystem::GetPtr())
	{
		return false;
	}

	ml::Device::Get().RemoveMessageHandler(MessageHandlerId);

	return WorkObj::StandbyLogout();
}

void ml::DeviceKeyboard::Begin()
{
	CharDown.Clear();
	ButtonDown.Clear();
	ButtonUp.Clear();
}

void ml::DeviceKeyboard::Deactivate()
{
	ButtonHold.Clear();
}

void ml::DeviceKeyboard::AddCharDown(char InChar)
{
	CharDown.Add(InChar);
}

void ml::DeviceKeyboard::SetButtonDown(ml::KeyboardButton InButton)
{
	if (not ButtonHold.Test(InButton))
	{
		ButtonDown.Set(InButton);
		ButtonHold.Set(InButton);
	}
}

void ml::DeviceKeyboard::SetButtonUp(ml::KeyboardButton InButton)
{
	if (ButtonHold.Test(InButton))
	{
		ButtonUp.Set(InButton);
		ButtonHold.Clear(InButton);
	}
}

void ml::DeviceKeyboard::SetEnable(bool bInEnable)
{
	bEnable = bInEnable;

	if (not bEnable)
	{
		ButtonUp.Clear();
		ButtonDown.Clear();
		ButtonHold.Clear();
	}
}

bool ml::DeviceKeyboard::IsEnable() const
{
	return bEnable;
}
