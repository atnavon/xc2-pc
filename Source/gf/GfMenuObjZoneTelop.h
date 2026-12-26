#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_ZoneTelopOpen, 33, uint32, TextId);
UI_EVENT1(GfMenuObjEvent_ZoneTelopClose, 34, float, FadeDuration);

class GfMenuObjZoneTelop : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, uint32 InTextId);
	static void Close(float InFadeDuration);

	explicit GfMenuObjZoneTelop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjZoneTelop() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqFadeIn(uint32& InOutState);
	bool SeqFadeOut(uint32& InOutState);

private:
	float FadeDuration = 0.0f;
	GfMenuSequence<GfMenuObjZoneTelop, 4> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjZoneTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
