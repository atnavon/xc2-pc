#include "TitleMenu.h"

#include "gf/GfMenuCallContext.h"
#include "gf/GfMenuFullscreen.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMenuObjEventTheater.h"
#include "gf/GfMenuObjOptions.h"
#include "gf/GfMenuObjTitle.h"

tl::TitleMenu::TitleMenu()
{
}

tl::TitleMenu::~TitleMenu()
{
}

GfMenuCallContext* tl::TitleMenu::GetMenuCallContext()
{
	if (not CallContext)
	{
		CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
	}

	return CallContext;
}

void tl::TitleMenu::OpenTitle(bool bInFadeOut)
{
	GfMenuManager::OpenFullscreen(GfMenuFullscreenType_Title, bInFadeOut, true);
}

void tl::TitleMenu::CloseTitle(bool bInFadeOut, bool bInFadeIn)
{
	GfMenuManager::CloseFullscreen(bInFadeOut, bInFadeIn);

	ExitTitle();
}

void tl::TitleMenu::ExitTitle()
{
	if (CallContext)
	{
		while (not CallContext->IsTerm())
		{
			GfSleepTicks();
		}

		mm::SafeRelease(CallContext);
	}
}

void tl::TitleMenu::SetupTitle()
{
	GfMenuObjTitle::Attach(GetMenuCallContext());
}

bool tl::TitleMenu::IsOpenTitle() const
{
	return not GfMenuManager::IsSwitchingFullscreen();
}

bool tl::TitleMenu::IsCloseTitle() const
{
	return not GfMenuManager::IsOpenFullscreen();
}

bool tl::TitleMenu::IsResultTitle() const
{
	return CallContext and CallContext->HasResult();
}

tl::TitleMenuSelect tl::TitleMenu::GetResultTitle() const
{
	GfMenuCallContextResult CallResult;

	CallContext->PopResult(CallResult);

	if (CallResult.Value2)
	{
		return tl::TitleMenuSelect_None;
	}

	switch (GfMenuTitleEntry(CallResult.Value1))
	{
		case GfMenuTitleEntry_NewGame:
			return tl::TitleMenuSelect_NewGame;
		case GfMenuTitleEntry_Continue:
			return tl::TitleMenuSelect_Continue;
		case GfMenuTitleEntry_Options:
			return tl::TitleMenuSelect_Options;
		case GfMenuTitleEntry_EventTheater:
			return tl::TitleMenuSelect_EventTheater;
	}

	return tl::TitleMenuSelect_None;
}

void tl::TitleMenu::SetTitleSelect(tl::TitleMenuSelect InSelect)
{
	TitleSelect = InSelect;
}

tl::TitleMenuSelect tl::TitleMenu::GetTitleSelect() const
{
	return TitleSelect;
}

void tl::TitleMenu::OpenEventTheater()
{
	if (GetMenuCallContext()->IsActive())
	{
		FadeInEventTheater();
	}
	else
	{
		GfMenuManager::OpenFullscreen(GfMenuFullscreenType_EventTheater, true, true);
	}
}

void tl::TitleMenu::CloseEventTheater()
{
	if (CallContext)
	{
		CallContext->Abort();
	}
}

void tl::TitleMenu::ExitEventTheater()
{
	if (CallContext)
	{
		while (not CallContext->IsTerm())
		{
			GfSleepTicks();
		}

		mm::SafeRelease(CallContext);
	}
}

void tl::TitleMenu::FadeInEventTheater()
{
	GfMenuObjEventTheater::FadeIn(GetMenuCallContext());
}

void tl::TitleMenu::FadeOutEventTheater()
{
	GfMenuObjEventTheater::FadeOut(GetMenuCallContext());
}

void tl::TitleMenu::SetupEventTheater()
{
	GfMenuObjEventTheater::Attach(GetMenuCallContext());
}

bool tl::TitleMenu::IsOpenEventTheater() const
{
	return not GfMenuManager::IsSwitchingFullscreen();
}

bool tl::TitleMenu::IsExitEventTheater() const
{
	return CallContext and CallContext->IsTerm();
}

bool tl::TitleMenu::IsResultEventTheater() const
{
	return CallContext and CallContext->HasResult();
}

uint32 tl::TitleMenu::GetPlayEventId() const
{
	GfMenuCallContextResult CallResult;

	CallContext->PopResult(CallResult);

	if (CallResult.Value2 != 0)
	{
		return 0;
	}

	return CallResult.Value1;
}

void tl::TitleMenu::OpenOptions()
{
	GfMenuManager::OpenFullscreen(GfMenuFullscreenType_Options, false, true);
}

void tl::TitleMenu::CloseOptions()
{
	if (CallContext)
	{
		CallContext->Abort();
	}
}

void tl::TitleMenu::ExitOptions()
{
	if (CallContext)
	{
		while (not CallContext->IsTerm())
		{
			GfSleepTicks();
		}

		mm::SafeRelease(CallContext);
	}
}

void tl::TitleMenu::SetupOptions()
{
	GfMenuObjOptions::Attach(GetMenuCallContext());
}

bool tl::TitleMenu::IsOpenOptions() const
{
	return not GfMenuManager::IsSwitchingFullscreen();
}

bool tl::TitleMenu::IsCloseOptions() const
{
	return not GfMenuManager::IsOpenFullscreen();
}

bool tl::TitleMenu::IsExitOptions() const
{
	return CallContext and CallContext->IsTerm();
}

bool tl::TitleMenu::IsResultOptions() const
{
	return CallContext and CallContext->HasResult();
}
