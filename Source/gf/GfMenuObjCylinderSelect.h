#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_CylinderSelectOpen, 33, uint32, QuestItemId);

class GfMenuObjCylinderSelect : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, uint32 InQuestItemId);
	static void Close(GfMenuCallContext* InCallContext);

	explicit GfMenuObjCylinderSelect(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjCylinderSelect() override;
	virtual void Initialize() override;

private:
	mm::Ref<GfMenuItemList> CylinderList;
	mm::Ref<ui::SelectObjList> CylinderObjList;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	mm::Ref<GfMenuCallContext> NoCylindersDialogCallContext;

	class MainListener : public GfMenuObjListener<GfMenuObjCylinderSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
