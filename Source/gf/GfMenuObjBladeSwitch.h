#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_BladeSwitchSetActive, 256, bool, bActive);

class GfMenuObjBladeSwitch : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void SetActive(bool bInActive);

	explicit GfMenuObjBladeSwitch(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeSwitch() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	bool bEnable = false;
	bool bOpen = false;
	bool bActive = false;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeSwitch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
