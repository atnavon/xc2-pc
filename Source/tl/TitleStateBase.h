#pragma once

#include "tl.h"

#include "ai/State.h"

MM_NAMESPACE(tl)

enum TitleState : uint32
{
	TitleState_Load,
	TitleState_MainScreen,
	TitleState_SelectEvent,
	TitleState_SelectOption,
	TitleState_PlayGame,
	TitleState_PlayEvent,
	TitleState_ReturnToTitle,
	TitleState_Destroy,
	TitleState_COUNT,
};

class TitleStateBase : public ai::State<tl::TitleStateBase, tl::TitleState, tl::TitleMain*, const fw::UpdateInfo&, void*>
{
};

MM_NAMESPACE_END()
