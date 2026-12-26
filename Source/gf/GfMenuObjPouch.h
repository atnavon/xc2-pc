#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_PouchActivate, 257, bool, bParam);
UI_EVENT(GfMenuObjEvent_PouchDeactivate, 258);
UI_EVENT1(GfMenuObjEvent_PouchPartyInfoSetItem, 259, uint32, FavoriteItemId);
UI_EVENT(GfMenuObjEvent_PouchChangeCategory, 260);

enum GfMenuPouchFadeType : uint8
{
	GfMenuPouchFadeType_Alpha,
	GfMenuPouchFadeType_Left,
	GfMenuPouchFadeType_Right,
};

class GfMenuObjPouch : public GfMenuObj
{
public:
	explicit GfMenuObjPouch(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjPouch() override;
	virtual void Initialize() override;
	virtual void Update() override;
	ui::ControlHandle SetFadeIn(ui::ObjHandle InObjHandle, GfMenuPouchFadeType InType);
	ui::ControlHandle SetFadeOut(ui::ObjHandle InObjHandle, GfMenuPouchFadeType InType);
	void UpdateSlotList();
	void UpdateItemList();
	void UpdateCharacterList();
	void SetupSlot(ui::ObjAcc InSlotLayAcc);
	void SetupItemList(ui::ObjAcc InItemListLayAcc);
	void SetupPartyInfo(ui::ObjAcc InPartyInfoLayAcc);
	void SetupFilter(ui::ObjAcc InFilterLayAcc);
	void SetupResult(ui::ObjAcc InResultLayAcc);
	void RefreshSlot(ui::ObjAcc InSlotLayAcc, uint32 InCursorIndex);
	void RefreshItemList(ui::ObjAcc ItemListLayAcc, uint32 InSelectedItemId);
	void RefreshResult(ui::ObjAcc InResultLayAcc);
	ui::Str GetFilterText();
	bool SeqPouchOpen();
	bool SeqPouchLoop();
	bool SeqPouchClose();
	bool SeqPouchIn(uint32& InOutState);

private:
	mm::Ref<GfMenuCallContext> CallContext;
	mm::Ref<ui::ControlCursorSelect> SlotCursor;
	mm::Ref<ui::SelectObjList> ItemObjList;
	mm::Ref<GfMenuItemList> SlotItemList;
	mm::Ref<GfMenuItemList> ItemList;
	mm::Ref<GfMenuIdList> CharacterList;
	uint32 CallContextWindowId = 0;
	uint32 Filter = 0;
	uint32 SortIndex = 0;
	uint32 SlotIndex = NO_INDEX;
	uint32 AnimFavoriteItemId = 0;
	uint32 AnimFavoriteItemCategory = 0;
	uint32 AnimCharIndex = 0;
	GfFavoriteType AnimFavoriteType = GfFavoriteType_Category1;
	bool bAnimNewKnown[1 + GF_DRIVER_BLADE_SLOT_MAX][GfFavoriteType_COUNT];
	bool bSlotAnimation = false;
	GfVoiceHandle AnimVoiceHandle;
	GfMenuSequence<GfMenuObjPouch, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjPouch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SlotListener : public GfMenuObjListener<GfMenuObjPouch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ItemListListener : public GfMenuObjListener<GfMenuObjPouch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class FilterListener : public GfMenuObjListener<GfMenuObjPouch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class PartyInfoListener : public GfMenuObjListener<GfMenuObjPouch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class ResultListener : public GfMenuObjListener<GfMenuObjPouch>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bReturnItemList = false;
	};
};

MM_NAMESPACE_END()
