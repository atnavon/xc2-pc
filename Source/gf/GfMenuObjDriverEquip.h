#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_DriverEquipEnable, 257);
UI_EVENT(GfMenuObjEvent_DriverEquipDisable, 258);

class GfMenuObjDriverEquip : public GfMenuObj
{
public:
	explicit GfMenuObjDriverEquip(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjDriverEquip() override;
	virtual void Initialize() override;
	void UpdateEquipItemList();
	void UpdateBoxItemList();
	void SetupEquipItem(ui::ObjAcc InEquipItemLayAcc);
	void SetupItemList(ui::ObjAcc InItemListLayAcc);
	void RefreshItemList(ui::ObjAcc InItemListLayAcc, uint32 InSlotIndex);
	void EquipItem(ui::ObjAcc InItemListLayAcc, uint32 InDriverId, uint32 InSlotIndex, const GfMenuItemInfo& InItemInfo);
	void RemoveItem(ui::ObjAcc InItemListLayAcc, uint32 InDriverId, uint32 InSlotIndex);
	void SetupSlot(ui::ObjAcc InSlotLayAcc);
	void RefreshSlot(ui::ObjAcc InSlotLayAcc);
	void RefreshExpandOperation();

private:
	mm::Ref<ui::SelectObjList> BoxItemObjList;
	mm::Ref<GfMenuItemList> BoxItemList;
	mm::Ref<GfMenuItemList> SlotItemList;
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuCallContext> CallContext;
	uint32 CallContextWindowId = 0;
	uint32 SortIndex = 0;

	class MainListener : public GfMenuObjListener<GfMenuObjDriverEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SlotListener : public GfMenuObjListener<GfMenuObjDriverEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjDriverEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class EquipItemListener : public GfMenuObjListener<GfMenuObjDriverEquip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
