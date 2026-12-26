#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_LevelUpMainSelectDriver, 256);

class GfMenuObjLevelUpMain : public GfMenuObj
{
public:
	static bool IsEnableLevelDown(uint32 InDriverId);

	explicit GfMenuObjLevelUpMain(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjLevelUpMain() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void RefreshLevelUpInfo();
	bool SeqExecLevelUp();
	bool SeqEndLevelUp();
	bool SeqLevelDownWaitFade();
	bool SeqLevelDownNotice(uint32& InOutState);
	bool SeqClose();
	bool SeqPlayJingle();
	bool SeqWaitJingle();

private:
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<ui::SelectObjList> DriverObjList;
	mm::Ref<ui::ControlCursorSelect> DriverCursor;
	mm::Ref<GfMenuCallContext> ConfirmCallContext;
	mm::Ref<GfMenuCallContext> LevelSelectCallContext;
	bool bLevelUp = false;
	GfSoundHandle JingleSoundHandle;
	GfMenuSequence<GfMenuObjLevelUpMain, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjLevelUpMain>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SelectListener : public GfMenuObjListener<GfMenuObjLevelUpMain>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
