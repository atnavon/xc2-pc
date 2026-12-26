#pragma once

#include "tl.h"

MM_NAMESPACE(tl)

enum TitleMenuSelect : uint32
{
	TitleMenuSelect_None,
	TitleMenuSelect_NewGame,
	TitleMenuSelect_Continue,
	TitleMenuSelect_Options,
	TitleMenuSelect_EventTheater,
};

class TitleMenu : public mm::NoCopy
{
public:
	TitleMenu();
	~TitleMenu();
	GfMenuCallContext* GetMenuCallContext();
	void OpenTitle(bool bInFadeOut);
	void CloseTitle(bool bInFadeOut, bool bInFadeIn);
	void ExitTitle();
	void SetupTitle();
	bool IsOpenTitle() const;
	bool IsCloseTitle() const;
	bool IsResultTitle() const;
	tl::TitleMenuSelect GetResultTitle() const;
	void SetTitleSelect(tl::TitleMenuSelect InSelect);
	tl::TitleMenuSelect GetTitleSelect() const;
	void OpenEventTheater();
	void CloseEventTheater();
	void ExitEventTheater();
	void FadeInEventTheater();
	void FadeOutEventTheater();
	void SetupEventTheater();
	bool IsOpenEventTheater() const;
	bool IsExitEventTheater() const;
	bool IsResultEventTheater() const;
	uint32 GetPlayEventId() const;
	void OpenOptions();
	void CloseOptions();
	void ExitOptions();
	void SetupOptions();
	bool IsOpenOptions() const;
	bool IsCloseOptions() const;
	bool IsExitOptions() const;
	bool IsResultOptions() const;

private:
	mm::Ref<GfMenuCallContext> CallContext;
	tl::TitleMenuSelect TitleSelect = tl::TitleMenuSelect_None;
};

MM_NAMESPACE_END()
