#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_TargetCursorOpen, 256, uint32, Level);
UI_EVENT(GfMenuObjEvent_TargetCursorClose, 257);
UI_EVENT(GfMenuObjEvent_TargetCursorLock, 258);
UI_EVENT1(GfMenuObjEvent_TargetCursorSetBattle, 288, bool, bBattle);

class GfMenuObjTargetCursor : public GfMenuObj
{
public:
	static void Disp(bool bInEnable);

	explicit GfMenuObjTargetCursor(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjTargetCursor() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void RefreshDisp(bool bInBattle);
	void StartCursorAnimation(const char* InName);
	bool SeqCursorOpen();
	bool SeqCursorLock();
	bool SeqCursorOutScreen();
	bool SeqCursorInScreen();
	bool SeqCursorBattle();
	bool SeqCursorTarget();
	bool SeqCursorClose();

private:
	GfObjHandle TargetObjHandle;
	bool bBattle = false;
	bool bTargetLock = false;
	bool bAnimation = false;
	bool bOutScreen = false;
	GfMenuPositionAdapter* PositionAdapter = nullptr;
	GfMenuSequence<GfMenuObjTargetCursor, 8> Sequence;
	GfMenuSequence<GfMenuObjTargetCursor, 8> SequenceSub;

	class MainListener : public GfMenuObjListener<GfMenuObjTargetCursor>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bDisp = false;
	};
};

MM_NAMESPACE_END()
