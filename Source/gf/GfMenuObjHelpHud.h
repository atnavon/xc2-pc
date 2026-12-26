#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_HelpHudEnable, 257);
UI_EVENT(GfMenuObjEvent_HelpHudDisable, 258);

class GfMenuObjHelpHud : public GfMenuObj
{
public:
	static void Enable();
	static void Disable();

	explicit GfMenuObjHelpHud(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjHelpHud() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqPageLoad(uint32& InOutState);
	bool SeqPageFadeIn(uint32& InOutState);
	bool SeqPageFadeOut(uint32& InOutState);

private:
	uint32 ImageIndex = 0;
	GfMenuSequence<GfMenuObjHelpHud, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjHelpHud>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
