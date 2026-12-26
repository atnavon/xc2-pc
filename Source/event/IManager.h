#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum MessageType : uint8
{
	MessageType_None,
	MessageType_Login,
	MessageType_Logout,
	MessageType_InitFirst,
	MessageType_InitLast,
	MessageType_SetupScene,
	MessageType_SetupSceneEnd,
	MessageType_StartScene,
	MessageType_StartPage,
	MessageType_EndPage,
	MessageType_EndScene,
	MessageType_End,
	MessageType_ClearFirst,
	MessageType_ClearLast,
	MessageType_Update,
	MessageType_UpdateAlways,
	MessageType_Tail,
	MessageType_TailAlways,
};

class IManager
{
public:
	virtual ~IManager() = default;

	virtual void IManager_OnMessage(event::MessageType InType)
	{
	}
};

MM_NAMESPACE_END()
