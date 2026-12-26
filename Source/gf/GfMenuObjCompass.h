#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_CompassOpen, 33, uint32, QuestItemId);

struct GfMenuCompassLocatorParams
{
	GfMenuLocationType Type;
	uint32 Index;
	uint32 Range;
};

struct GfMenuCompassIconInfo
{
	ui::ObjHandle ObjHandle;
	GfMenuCompassLocatorParams LocatorParams;
	uint8 TimeoutFrameCounter = 2;
	ui::ObjPluginNumber* NumberPlugin = nullptr;
};

class GfMenuObjCompass : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void AddLocator(const GfMenuCompassLocatorParams& InParams);

	explicit GfMenuObjCompass(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjCompass() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	static inline mm::InlineVector<GfMenuCompassIconInfo, 32> IconInfos;

	ui::ObjPluginText* OutsideTextPlugin = nullptr;

	class MainListener : public GfMenuObjListener<GfMenuObjCompass>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
		ui::ControlHandle MainControlHandle;
		ui::ControlHandle FrameControlHandle;
	};
};

MM_NAMESPACE_END()
