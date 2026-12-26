#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_BladeSetFocusGain, 257, bool, bRefresh, bool, bActivate);
UI_EVENT(GfMenuObjEvent_BladeSetFocusLose, 258);
UI_EVENT(GfMenuObjEvent_BladeSetEngage, 259);

enum GfMenuBladeSetCloseMode : uint8
{
	GfMenuBladeSetCloseMode_Default,
	GfMenuBladeSetCloseMode_Return,
	GfMenuBladeSetCloseMode_FSClose,
};

class GfMenuObjBladeSet : public GfMenuObj
{
public:
	static void SetCloseToReturn();
	static void SetCloseToFSClose();
	static ui::ControlHandle SetFadeIn(ui::ObjAcc InObjAcc);
	static ui::ControlHandle SetFadeOut(ui::ObjAcc InObjAcc);

	explicit GfMenuObjBladeSet(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeSet() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupBladeSlot(ui::ObjAcc BladeSlotLayAcc);
	void SetupBladeList(ui::ObjAcc BladeListLayAcc);
	void RefreshBladeSlot();
	void RefreshBladeList();
	void UpdateFavoriteOperation(ui::ObjAcc InLayAcc, uint32 InBladeId);
	void CreateBladeList(uint32 InDriverId);
	void SortBladeList();
	void CreateDriverList();
	void UpdateBladeId(uint32 InBladeId);
	void OpenBladeImage();
	bool CheckBladeSet(uint32 InBladeId);
	bool CheckInSlot(uint32 InBladeId);
	bool SeqReturnBladeSlot();
	bool SeqOpenImage();

private:
	mm::Ref<GfMenuBladeList> BladeSlotList;
	mm::Ref<ui::ControlCursorSelect> BladeSlotCursor;
	mm::Ref<GfMenuBladeList> BladeList;
	mm::Ref<ui::ControlCursorSelect> BladeListCursor;
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuCallContext> ConfirmCallContext;
	uint32 ConfirmWindowId = 0;
	uint32 SortIndex = 0;
	uint32 BladeListCount = 0;
	GfMenuBladeSetCloseMode CloseMode = GfMenuBladeSetCloseMode_Default;
	GfSmallComHandle SetBladeCommandHandle;
	GfMenuSequence<GfMenuObjBladeSet, 8> Sequence;
	GfMenuSequence<GfMenuObjBladeSet, 4> ImageSequence;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class BladeSlotListener : public GfMenuObjListener<GfMenuObjBladeSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class BladeListListener : public GfMenuObjListener<GfMenuObjBladeSet>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		int32 SelectIndex = 0;
	};
};

MM_NAMESPACE_END()
