#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_PartyGaugeDamage, 256);
UI_EVENT1(GfMenuObjEvent_PartyGaugeSetLock, 257, bool, bEnable);
UI_EVENT1(GfMenuObjEvent_PartyGaugeSetLimit, 258, uint32, Limit);

class GfMenuObjPartyGauge : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void Disp(bool bInEnable);
	static void Damage();
	static void SetLock(bool bInEnable);
	static void SetLimit(uint32 InLimit);
	static void EnableOpen();
	static void DisableOpen();

	explicit GfMenuObjPartyGauge(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjPartyGauge() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	static inline bool bOpenDisable = false;

	ui::ControlHandle SegmentFullControlHandle;

	class GaugeListener : public GfMenuObjListener<GfMenuObjPartyGauge>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		ui::ControlHandle OpenControlHandle;
	};
};

MM_NAMESPACE_END()
