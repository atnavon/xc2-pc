#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_HanaPartsMakeEnable, 257);
UI_EVENT(GfMenuObjEvent_HanaPartsMakeDisable, 258);
UI_EVENT(GfMenuObjEvent_HanaPartsMakeMode, 259);
UI_EVENT(GfMenuObjEvent_HanaPartsMakeCrystalMode, 260);

class GfMenuObjHanaPartsMake : public GfMenuObj
{
public:
	static void UpdateItemList();

	explicit GfMenuObjHanaPartsMake(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjHanaPartsMake() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupMain(ui::ObjAcc InMainLayAcc);
	void SetupPartsList(ui::ObjAcc InPartsLayAcc);
	void SetupItemList(ui::ObjAcc InItemListLayAcc);
	void SetupItemInfo(ui::ObjAcc InItemInfoLayAcc);
	void SetupNumSelect(ui::ObjAcc InNumSelectLayAcc);
	void RefreshItemList(ui::ObjAcc InItemListLayAcc);
	void RefreshItemInfo(ui::ObjAcc InItemInfoLayAcc);
	void UpdatePartsList();
	void MakePartsItemList();
	void UpdateItemList(GfItemType InType);
	uint32 GetFirstSortGroupId();
	void ExecMakeParts(uint32 InPartsId, uint32 InItemId);
	void ExecConvertToCrystal(uint32 InPartsId, uint32 InItemId);
	uint32 GetMakeItemCount(uint32 InItemId);

private:
	static inline bool bUpdateItemList = false;

	mm::Ref<GfMenuIdList> PartsIdList;
	mm::Ref<ui::SelectObjList> PartsObjList;
	mm::Ref<ui::ControlCursorSelect> PartsIdCursor;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<ui::ControlCursorColor> ItemCursor;
	mm::Ref<GfMenuCallContext> CallContext;
	mm::Ref<GfMenuReferenceNumber> QuantityRef;
	mm::Ref<GfMenuReferenceNumber> TotalCrystalRef;
	bool bCrystalMode = false;
	uint32 SortIndex = 0;

	class MainListener : public GfMenuObjListener<GfMenuObjHanaPartsMake>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class PartsListListener : public GfMenuObjListener<GfMenuObjHanaPartsMake>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjHanaPartsMake>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class NumSelectListener : public GfMenuObjListener<GfMenuObjHanaPartsMake>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
