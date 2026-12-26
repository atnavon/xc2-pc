#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

enum GfMenuVisionCloseType : uint32
{
	GfMenuVisionCloseType_None,
	GfMenuVisionCloseType_Success,
	GfMenuVisionCloseType_Failed,
	GfMenuVisionCloseType_Force,
};

UI_EVENT3(GfMenuObjEvent_VisionOpen, 33, uint32, GameObjId, uint16, ArtsNameId, const bdat::Sheet*, ArtsNameSheet);
UI_EVENT1(GfMenuObjEvent_VisionClose, 256, GfMenuVisionCloseType, Type);

class GfMenuObjVision : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, uint32 InGameObjId, const bdat::Sheet* InArtsNameSheet, uint32 InArtsNameId);
	static void Close(GfMenuVisionCloseType InType);

	explicit GfMenuObjVision(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjVision() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void UndispAll();
	bool SeqStart();
	bool SeqEnFadeIn();
	bool SeqArtsFadeIn();
	bool SeqCharFadeIn();
	bool SeqFadeInEnd();
	bool SeqWait();
	bool SeqSuccess();
	bool SeqSuccess2();
	bool SeqFailed();
	bool SeqEnd();
	bool SeqWaitAnimation();
	bool SeqWaitControl();

private:
	GfMenuSequence<GfMenuObjVision, 16> Sequence;
	ui::ControlHandle WaitControlHandle;
	ui::ObjHandle WaitAnimationObjHandle;
	GfMenuVisionCloseType Result = GfMenuVisionCloseType_None;
	mm::Ref<GfMenuDriverList> DriverList;

	class MainListener : public GfMenuObjListener<GfMenuObjVision>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
