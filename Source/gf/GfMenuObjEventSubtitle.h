#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_EventSubtitleClearText, 69);
UI_EVENT2(GfMenuObjEvent_EventSubtitleDispText, 256, GfMenuStrHandle, StrHandle, uint8, DispType);
UI_EVENT(GfMenuObjEvent_EventSubtitleHideText, 257);

class GfMenuObjEventSubtitle : public GfMenuObj
{
public:
	static void DispText(const bdat::Sheet* InTextSheet, uint32 InTextId, uint32 InType);
	static void HideText();
	static void ClearText();

	explicit GfMenuObjEventSubtitle(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjEventSubtitle() override;
	virtual void Initialize() override;
	virtual void Finalize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjEventSubtitle>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
