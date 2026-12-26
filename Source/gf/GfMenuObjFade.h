#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

struct GfMenuFadeParams
{
	uint8 Priority = 0;
	uint16 Duration = 0;
	mm::Col4 Color = mm::Col4::Transparent;
};

UI_EVENT1(GfMenuObjEvent_FadeOpen, 33, float, Duration);
UI_EVENT1(GfMenuObjEvent_FadeClose, 34, float, Duration);
UI_EVENT3(GfMenuObjEvent_FadeStart, 256, uint8, Priority, uint16, Duration, mm::Col4b, Color);

class GfMenuObjFade : public GfMenuObj
{
public:
	static void Start(const GfMenuFadeParams& InParams);
	static void DispLoading(bool bInEnable, uint16 InFadeDuration);
	static void DispSaving(bool bInEnable, uint16 InFadeDuration);
	static mm::Col4 GetFadeColor(uint8 InPriority);

	explicit GfMenuObjFade(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjFade() override;
	virtual void Initialize() override;

private:
	int8 LoadSaveCount = 0;

	class FadeListener : public GfMenuObjListener<GfMenuObjFade>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint8 Priority = 0;
		ui::ControlHandle ControlHandle;
	};

	class LoadSaveListener : public GfMenuObjListener<GfMenuObjFade>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
