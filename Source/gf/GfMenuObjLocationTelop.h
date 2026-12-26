#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_LocationTelopOpen, 256, uint32, TextId, gmk::LandmarkCategory, Category);
UI_EVENT(GfMenuObjEvent_LocationTelopClose, 257);

class GfMenuObjLocationTelop : public GfMenuObj
{
public:
	static void Open(uint32 InTextId, gmk::LandmarkCategory InCategory);
	static void Close();

	explicit GfMenuObjLocationTelop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjLocationTelop() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjLocationTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
