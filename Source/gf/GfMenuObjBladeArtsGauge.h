#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_BladeArtsGaugeOpen, 256);
UI_EVENT(GfMenuObjEvent_BladeArtsGaugeClose, 257);
UI_EVENT(GfMenuObjEvent_BladeArtsGaugePush, 266);
UI_EVENT1(GfMenuObjEvent_BladeArtsGaugeReverse, 267, bool, Enable);

class GfMenuObjBladeArtsGauge : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void Push();
	static void Reverse(bool bInEnable);

	explicit GfMenuObjBladeArtsGauge(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeArtsGauge() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjBladeArtsGauge>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		ui::ControlHandle ControlHandle;
	};
};

MM_NAMESPACE_END()
