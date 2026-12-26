#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_ActionWindowOpen, 256, GfMenuStrHandle, StrHandle, uint32, ImageIndex);
UI_EVENT(GfMenuObjEvent_ActionWindowClose, 257);

class GfMenuObjActionWindow : public GfMenuObj
{
public:
	static void Open(GfObjHandle InObjHandle, ml::PadButton InButton);
	static void OpenRescue(ml::PadButton InButton);
	static void Close();
	static void Disp(bool bInEnable);

	explicit GfMenuObjActionWindow(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjActionWindow() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjActionWindow>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
