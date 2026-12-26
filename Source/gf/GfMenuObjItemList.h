#pragma once

#include "gf.h"

#include "GfItemCommon.h"
#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_ItemListEnableInput, 257);
UI_EVENT(GfMenuObjEvent_ItemListDisableInput, 258);
UI_EVENT(GfMenuObjEvent_ItemListFilter, 259);
UI_EVENT(GfMenuObjEvent_ItemListResetSelection, 260);

class GfMenuObjItemList : public GfMenuObj
{
public:
	static ui::ControlHandle SetFadeIn(ui::ObjAcc InObjAcc);
	static ui::ControlHandle SetFadeOut(ui::ObjAcc InObjAcc);

	explicit GfMenuObjItemList(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjItemList() override;
	virtual void Initialize() override;
	void SetupItemList(ui::ObjAcc InItemListLayAcc);
	void SetupFilter(ui::ObjAcc InItemListLayAcc, uint32 InFilter);
	void UpdateItemList();
	void RefreshItemList(ui::ObjAcc InItemListLayAcc);
	void RefreshFilterIcon();

private:
	bool bFadeOut = true;
	uint32 FilterIndex = 0;
	mm::InlineVector<uint32, GfItemType_COUNT> Filters;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<ui::SelectObjList> ItemObjList;

	class MainListener : public GfMenuObjListener<GfMenuObjItemList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjItemList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint16 SortIndex = 0;
	};

	class FilterListener : public GfMenuObjListener<GfMenuObjItemList>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
