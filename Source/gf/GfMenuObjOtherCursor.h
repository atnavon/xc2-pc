#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_OtherCursorOpen, 256, bool, bSymbol);
UI_EVENT(GfMenuObjEvent_OtherCursorClose, 257);

class GfMenuObjOtherCursor : public GfMenuObj
{
public:
	static void Disp(bool bInEnable);

	explicit GfMenuObjOtherCursor(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjOtherCursor() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	GfObjHandle AccessObjHandle;
	GfMenuPositionAdapter* PositionAdapter = nullptr;

	class MainListener : public GfMenuObjListener<GfMenuObjOtherCursor>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
