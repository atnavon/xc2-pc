#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_TutorialOpenText, 257, uint32, Index, uint32, TextId);
UI_EVENT3(GfMenuObjEvent_TutorialOpenFocus, 258, uint32, Index, mm::Vec2i16, Pos, uint32, Dir);
UI_EVENT2(GfMenuObjEvent_TutorialOpenIcon, 259, uint32, Index, mm::Vec2i16, Pos);
UI_EVENT1(GfMenuObjEvent_TutorialCloseText, 260, uint32, Index);
UI_EVENT1(GfMenuObjEvent_TutorialCloseFocus, 261, uint32, Index);
UI_EVENT1(GfMenuObjEvent_TutorialCloseIcon, 262, uint32, Index);
UI_EVENT(GfMenuObjEvent_TutorialStart, 263);
UI_EVENT(GfMenuObjEvent_TutorialEnd, 264);

class GfMenuObjTutorial : public GfMenuObj
{
public:
	static void Start();
	static void OpenText(uint32 InIndex, uint32 InTextId);
	static void OpenFocus(uint32 InIndex, const mm::Vec2i16& InPos, uint32 InAnchor);
	static void OpenIcon(uint32 InIndex, const mm::Vec2i16& InPos);
	static void CloseText(uint32 InIndex);
	static void CloseFocus(uint32 InIndex);
	static void CloseIcon(uint32 InIndex);
	static void CloseAll();
	static bool IsWaiting();

	explicit GfMenuObjTutorial(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjTutorial() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqTelopStart(uint32& InOutState);
	bool SeqTelopEnd(uint32& InOutState);
	bool SeqEnd();

private:
	static inline GfMenuCallContext* CallContext = nullptr;

	GfMenuSequence<GfMenuObjTutorial, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjTutorial>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
