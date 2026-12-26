#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_BladeWeaponReturn, 256);
UI_EVENT(GfMenuObjEvent_BladeWeaponDisableCharChange, 258);
UI_EVENT(GfMenuObjEvent_BladeWeaponBuyApply, 259);

enum GfMenuBladeWeaponAction : uint32
{
	GfMenuBladeWeaponAction_Apply,
	GfMenuBladeWeaponAction_SameWeapon,
	GfMenuBladeWeaponAction_NoApply,
	GfMenuBladeWeaponAction_Buy,
	GfMenuBladeWeaponAction_BuyApply,
	GfMenuBladeWeaponAction_BuyNoApply,
};

class GfMenuObjBladeWeapon : public GfMenuObj
{
public:
	static void OpenForShop(uint32 InShopId);
	static bool Attach(GfMenuCallContext* InCallContext);

	explicit GfMenuObjBladeWeapon(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeWeapon() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupWeapon(ui::ObjAcc InWeaponLayAcc);
	void SetupItemList(ui::ObjAcc InItemSelectLayAcc);
	void RefreshItemList(ui::ObjAcc InItemSelectLayAcc);
	void OpenCharChange();
	void CloseCharChange();
	void BuyWeaponChip(uint32 InChipItemId);
	bool SeqStart();
	bool SeqSrcLeave(uint32& InOutState);
	bool SeqSrcAppear(uint32& InOutState);
	bool SeqSrcEffect(uint32& InOutState);
	bool SeqDstResume(uint32& InOutState);
	bool SeqEnd();
	bool IsSameWeapon(uint32 InBladeId, uint32 InChipItemId);

private:
	uint32 ShopId = 0;
	uint32 BuyCount = 0;
	GfMenuBladeWeaponAction Action;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<GfMenuBladeList> BladeList;
	mm::Ref<GfMenuReferenceNumber> ChipItemIdRef;
	mm::Ref<GfMenuCallContext> ActionCallContext;
	GfMenuSequence<GfMenuObjBladeWeapon, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeWeapon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemSelectListener : public GfMenuObjListener<GfMenuObjBladeWeapon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint16 SortIndex = 0;
	};

	class WeaponListener : public GfMenuObjListener<GfMenuObjBladeWeapon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CharChangeListener : public GfMenuObjListener<GfMenuObjBladeWeapon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		GfMainMenuCharChangeMode OpenMode;
		uint32 OpenCount = 0;
		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
