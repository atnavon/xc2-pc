#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_ChapterTelopOpen, 33, uint8, Chapter, uint8, TelopType);
UI_EVENT1(GfMenuObjEvent_ChapterTelopClose, 34, float, FadeDuration);

class GfMenuObjChapterTelop : public GfMenuObj
{
public:
	static void OpenAvantTitle(GfMenuCallContext* InCallContext, uint32 InChapter);
	static void OpenBeginTelop(GfMenuCallContext* InCallContext, uint32 InChapter);
	static void OpenEndTelop(GfMenuCallContext* InCallContext, uint32 InChapter);
	static void Close(float InFadeDuration);

	explicit GfMenuObjChapterTelop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjChapterTelop() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqWaitStreamBegin();
	bool SeqOutChapterEnd();
	bool SeqWaitChapterEnd();

private:
	GfMenuSequence<GfMenuObjChapterTelop, 4> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjChapterTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
