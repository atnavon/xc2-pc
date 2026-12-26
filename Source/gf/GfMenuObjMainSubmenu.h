#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_MainSubmenuClose, 34, bool, bTerm);

class GfMenuObjMainSubmenu : public GfMenuObj
{
public:
	static bool IsEnableSkipTime();

	explicit GfMenuObjMainSubmenu(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMainSubmenu() override;
	virtual void Initialize() override;

private:
	bool bFadeOut = true;
	uint32 Type = 0;
	uint16 GuideTextId = 0;
	uint16 SubContentsId = 0;
	mm::InlineVector<uint32, 8> ItemIndices;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<GfMenuCallContext> DialogCallContext;
	ui::ControlHandle ItemControlHandles[4];

	class MainListener : public GfMenuObjListener<GfMenuObjMainSubmenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ListListener : public GfMenuObjListener<GfMenuObjMainSubmenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
