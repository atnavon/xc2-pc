#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_NamedListRefresh, 257);

class GfMenuObjNamedList : public GfMenuObj
{
public:
	explicit GfMenuObjNamedList(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjNamedList() override;
	virtual void Initialize() override;
	void UpdateNamedIdList();
	void RefreshDifficulty();
	void ControlHeader(bool bInOut);
	void ControlList(bool bInOut);
	void RefreshFilterIcon();

private:
	mm::Ref<GfMenuIdList> NamedIdList;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	mm::InlineVector<uint32, 11> Filters;
	uint32 FilterIndex = 0;
	uint32 DifficultyIndex = 0;
	uint32 DifficultyCount = 0;

	class ListListener : public GfMenuObjListener<GfMenuObjNamedList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class FilterListener : public GfMenuObjListener<GfMenuObjNamedList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
