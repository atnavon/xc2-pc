#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfTime.h"

MM_NAMESPACE(gf)

class GfMenuObjSkipTime : public GfMenuObj
{
public:
	static ui::ObjPluginTime* SetupTimeChange(ui::ObjAcc InSkipTimeLayAcc, GfGameTime InBeforeGameTime, GfGameTime InAfterGameTime);
	static void RefreshSelect(ui::ObjAcc InSkipTimeLayAcc);
	static void RotateHand(ui::ObjAcc InHandImgAcc, GfGameTime InGameTime);
	static void SetTime(ui::ObjPluginTime* InTimePlugin, GfGameTime InGameTime);

	explicit GfMenuObjSkipTime(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjSkipTime() override;
	virtual void Initialize() override;

private:
	mm::Ref<ui::ObjPluginTime> TimePlugin;
	GfGameTime BeforeGameTime;
	GfGameTime AfterGameTime;

	class MainListener : public GfMenuObjListener<GfMenuObjSkipTime>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class TimeChangeListener : public GfMenuObjListener<GfMenuObjSkipTime>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
