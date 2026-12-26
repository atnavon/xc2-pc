#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

constexpr inline uint32 PAD_MAX = 4;
constexpr inline uint32 PAD_VIBRATION_MAX = 64;

enum PadButton : uint32
{
	PadButton_Y,
	PadButton_B,
	PadButton_A,
	PadButton_X,
	PadButton_L1,
	PadButton_R1,
	PadButton_L2,
	PadButton_R2,
	PadButton_Minus,
	PadButton_Plus,
	PadButton_L3,
	PadButton_R3,
	PadButton_Up,
	PadButton_Right,
	PadButton_Down,
	PadButton_Left,
	PadButton_Home,
	PadButton_LThumbUp,
	PadButton_LThumbRight,
	PadButton_LThumbDown,
	PadButton_LThumbLeft,
	PadButton_RThumbUp,
	PadButton_RThumbRight,
	PadButton_RThumbDown,
	PadButton_RThumbLeft,
	PadButton_COUNT,
};

MM_ENUM_BITMAP(PadButton, PadButtonBitmap);

enum KeyboardButton : uint32
{
	KeyboardButton_A,
	KeyboardButton_B,
	KeyboardButton_C,
	KeyboardButton_D,
	KeyboardButton_E,
	KeyboardButton_F,
	KeyboardButton_G,
	KeyboardButton_H,
	KeyboardButton_I,
	KeyboardButton_J,
	KeyboardButton_K,
	KeyboardButton_L,
	KeyboardButton_M,
	KeyboardButton_N,
	KeyboardButton_O,
	KeyboardButton_P,
	KeyboardButton_Q,
	KeyboardButton_R,
	KeyboardButton_S,
	KeyboardButton_T,
	KeyboardButton_U,
	KeyboardButton_V,
	KeyboardButton_W,
	KeyboardButton_X,
	KeyboardButton_Y,
	KeyboardButton_Z,
	KeyboardButton_0,
	KeyboardButton_1,
	KeyboardButton_2,
	KeyboardButton_3,
	KeyboardButton_4,
	KeyboardButton_5,
	KeyboardButton_6,
	KeyboardButton_7,
	KeyboardButton_8,
	KeyboardButton_9,
	KeyboardButton_F1,
	KeyboardButton_F2,
	KeyboardButton_F3,
	KeyboardButton_F4,
	KeyboardButton_F5,
	KeyboardButton_F6,
	KeyboardButton_F7,
	KeyboardButton_F8,
	KeyboardButton_F9,
	KeyboardButton_F10,
	KeyboardButton_F11,
	KeyboardButton_F12,
	KeyboardButton_Return,
	KeyboardButton_Escape,
	KeyboardButton_Tab,
	KeyboardButton_Shift,
	KeyboardButton_Ctrl,
	KeyboardButton_Alt,
	KeyboardButton_Gui,
	KeyboardButton_Space,
	KeyboardButton_Backspace,
	KeyboardButton_Insert,
	KeyboardButton_Delete,
	KeyboardButton_Home,
	KeyboardButton_End,
	KeyboardButton_PageUp,
	KeyboardButton_PageDown,
	KeyboardButton_Pause,
	KeyboardButton_Up,
	KeyboardButton_Down,
	KeyboardButton_Left,
	KeyboardButton_Right,
	KeyboardButton_Comma,
	KeyboardButton_Period,
	KeyboardButton_Semicolon,
	KeyboardButton_Slash,
	KeyboardButton_OpenBracket,
	KeyboardButton_Tilde,
	KeyboardButton_CloseBracket,
	KeyboardButton_Backslash,
	KeyboardButton_Quote,
	KeyboardButton_Add,
	KeyboardButton_Subtract,
	KeyboardButton_Multiply,
	KeyboardButton_Divide,
	KeyboardButton_COUNT,
};

MM_ENUM_BITMAP(KeyboardButton, KeyboardButtonBitmap);

enum MouseButton : uint32
{
	MouseButton_Left,
	MouseButton_Middle,
	MouseButton_Right,
	MouseButton_COUNT,
};

MM_ENUM_BITMAP(MouseButton, MouseButtonBitmap);

MM_NAMESPACE_END()
