#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_BladeEquipEnable, 257);
UI_EVENT(GfMenuObjEvent_BladeEquipDisable, 258);

class GfMenuObjBladeEquip : public GfMenuObj
{
public:
	explicit GfMenuObjBladeEquip(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeEquip() override;
	virtual void Initialize() override;
	void UpdateSlotItemList();
	void UpdateBoxItemList();
	void SetupSlot(ui::ObjAcc InSlotLayAcc);
	void SetupItemList(ui::ObjAcc InItemListLayAcc);
	void RefreshSlot(ui::ObjAcc InSlotLayAcc);
	void RefreshItemList(ui::ObjAcc InItemListLayAcc, uint32 InSlotIndex);
	void EquipItem(ui::ObjAcc InItemListLayAcc, uint32 InBladeId, uint32 InSlotIndex, const GfMenuItemInfo& InItemInfo);
	void RemoveItem(ui::ObjAcc InItemListLayAcc, uint32 InBladeId, uint32 InSlotIndex);
	void SortItemList(uint32 InSortId);

private:
	mm::Ref<ui::ControlCursorSelect> SlotCursor;
	mm::Ref<ui::SelectObjList> BoxItemObjList;
	mm::Ref<GfMenuItemList> BoxItemList;
	mm::Ref<GfMenuItemList> SlotItemList;
	mm::Ref<GfMenuCallContext> CallContext;
	uint32 CallContextWindowId = 0;
	uint32 SortIndex = 0;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SlotListener : public GfMenuObjListener<GfMenuObjBladeEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjBladeEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
