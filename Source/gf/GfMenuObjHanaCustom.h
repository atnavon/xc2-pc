#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineArray.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_HanaCustomEnable, 257);
UI_EVENT(GfMenuObjEvent_HanaCustomDisable, 258);

class GfMenuObjHanaCustom : public GfMenuObj
{
public:
	explicit GfMenuObjHanaCustom(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjHanaCustom() override;
	virtual void Initialize() override;
	void SetupMain(ui::ObjAcc InMainLayAcc);
	void SetupPartsList(ui::ObjAcc InPartsLayAcc);
	void SetupItemList(ui::ObjAcc InItemListLayAcc);
	void SetupItemInfo(ui::ObjAcc InItemInfoLayAcc);
	void SetupItemInfo2(ui::ObjAcc InItemInfoLayAcc, uint32 InBladeId);
	void SetupPlan(ui::ObjAcc InPlanLayAcc);
	void RefreshPartsList(ui::ObjAcc InPartsLayAcc);
	void RefreshEquipList(ui::ObjAcc InEquipLayAcc, uint32 InBladeId);
	bool RefreshEquipListSub(ui::ObjAcc InEquipLayAcc, uint32 InPartsId, uint32 InItemId, uint32 InDisplayIndex);
	void RefreshItemInfo(ui::ObjAcc InItemInfoLayAcc, uint32 InPartsId, uint32 InDisplayIndex);
	void RefreshItemList(uint32 InPartsId);
	void UpdatePartsList(ui::ObjAcc InPartsLayAcc);
	void UpdateItemList(GfItemType InType);
	void GetEquipItem(uint32 InBladeId, uint32 InPartsId, GfMenuItemInfo& OutItemInfo);
	bool IsExpand(uint32 InBladeId, uint32 InPartsId);
	bool IsExpandParts(uint32 InPartsId);
	bool IsExpandCircuit(uint32 InBladeId, uint32 InPartsId, GfHanaResult& OutResult);
	void RemoveParts(uint32 InBladeId, uint32 InPartsId);
	void ExpandCircuit(uint32 InBladeId, uint32 InPartsId);
	void EquipParts(uint32 InBladeId, uint32 InPartsId, uint32 InItemId, GfItemHandle InItemHandle);
	uint32 GetSlotCount(uint32 InPartsId);
	uint32 GetEquipSlot(uint32 InPartsId);
	uint32 SearchIdList(uint32 InId);
	uint32 GetPartsId() const;

private:
	mm::Ref<GfMenuIdList> PartsIdList;
	mm::Ref<ui::SelectObjList> PartsObjList;
	mm::InlineArray<mm::Ref<GfMenuIdList>, 7> SlotLists;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<ui::ControlCursorColor> ItemCursorColor;
	mm::Ref<GfMenuCallContext> CallContext;
	mm::Ref<GfMenuReferenceItem> SelectedItemRef;
	mm::Ref<GfMenuReferenceNumber> SelectedPartsRef;
	uint32 SelectSlotIndex = 0;
	uint32 SortIndex = 0;
	uint32 CallContextWindowId = 0;
	bool bEquipListVisible = false;

	class MainListener : public GfMenuObjListener<GfMenuObjHanaCustom>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class PartsListListener : public GfMenuObjListener<GfMenuObjHanaCustom>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjHanaCustom>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class PlanListener : public GfMenuObjListener<GfMenuObjHanaCustom>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class EquipListListener : public GfMenuObjListener<GfMenuObjHanaCustom>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()