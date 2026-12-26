#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfMenuObj.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

enum GfMenuCommonTextWindowType : uint8
{
	GfMenuCommonTextWindowType_Dialog,
	GfMenuCommonTextWindowType_Error,
	GfMenuCommonTextWindowType_Mercenary,
	GfMenuCommonTextWindowType_Affinity,
	GfMenuCommonTextWindowType_GetItem,
	GfMenuCommonTextWindowType_Select,
	GfMenuCommonTextWindowType_DriverChange,
	GfMenuCommonTextWindowType_OwnerChange,
	GfMenuCommonTextWindowType_BuySell,
	GfMenuCommonTextWindowType_INVALID = UINT8_MAX,
};

enum GfMenuCommonTextDialogType : uint8
{
	GfMenuCommonTextDialogType_Ok,
	GfMenuCommonTextDialogType_OkCancel,
	GfMenuCommonTextDialogType_OkCancelLong,
};

enum GfMenuCommonTextSelectType : uint8
{
	GfMenuCommonTextSelectType_SubMenu,
	GfMenuCommonTextSelectType_WeaponManualItem,
	GfMenuCommonTextSelectType_IdeaGrowItem,
};

struct GfMenuCommonTextWindowParams
{
	GfMenuCommonTextWindowType WindowType = GfMenuCommonTextWindowType_Dialog;
	GfMenuCommonTextDialogType DialogType = GfMenuCommonTextDialogType_Ok;
	ui::Str Title;
	ui::Str Text;
	ui::Str OkText;
	ui::Str CancelText;
	bool bBottom = false;
	uint8 InitialIndex = 0;
};

struct GfMenuCommonTextSelectParams
{
	GfMenuCommonTextSelectType SelectType = GfMenuCommonTextSelectType_SubMenu;
	uint32 TitleId = GfMenuSelectTitleMsgId_SubMenu;
	uint32 InitialIndex = 0;
	bool bCanCancel = true;
	uint16 HeightOffset = 0;
};

struct GfMenuCommonTextKizunaTalkParams
{
	const bdat::Sheet* TitleTextSheet = nullptr;
	uint32 TitleTextId = 0;
	uint32 ConditionId = 0;
};

struct GfMenuCommonTextBuySellParams
{
	uint16 Min = 0;
	uint16 Max = 0;
	uint16 Price = 0;
	bool bSell = false;
};

struct GfMenuCommonTextOpenParams
{
	union
	{
		struct
		{
			GfMenuStrHandle TitleStrHandle;
			GfMenuStrHandle TextStrHandle;
			GfMenuStrHandle OkStrHandle;
			GfMenuStrHandle CancelStrHandle;
			GfMenuCommonTextDialogType Type;
			bool bBottom;
			uint8 InitialSelect;
		} Dialog;
		struct
		{
			GfMenuCommonTextSelectType Type;
			uint32 TitleId;
			bool bCanCancel;
			uint16 HeightOffset;
		} Select;
		struct
		{
			uint32 BladeId;
			GfMenuStrHandle TextStrHandle;
			GfMenuCommonTextDialogType Type;
			uint8 InitialSelect;
		} Mercenary;
		struct
		{
			GfMenuStrHandle TitleStrHandle;
			uint32 ConditionId;
		} KizunaTalk;
		struct
		{
			uint16 Min;
			uint16 Max;
			uint16 Price;
			bool bSell;
		} BuySell;
	};

	GfMenuCommonTextOpenParams()
	{
	}
};

UI_EVENT2(GfMenuObjEvent_CommonTextOpen, 33, GfMenuCommonTextWindowType, WindowType, GfMenuCommonTextOpenParams, Params);
UI_EVENT1(GfMenuObjEvent_CommonTextOpenDialog, 257, bool, bBottom);

class GfMenuObjCommonText : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, const GfMenuCommonTextWindowParams& InParams);
	static void Open(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, bool bInBottom);
	static void OpenError(GfMenuCallContext* InCallContext, uint32 InErrorId, bool bInBottom);
	static void OpenSubMenu(GfMenuCallContext* InCallContext, GfMenuIdList* InList, const GfMenuCommonTextSelectParams& InParams);
	static void OpenSelectItem(GfMenuCallContext* InCallContext, GfMenuItemList* InList, GfMenuCommonTextSelectType InType);
	static void OpenKizunaTalk(GfMenuCallContext* InCallContext, const GfMenuCommonTextKizunaTalkParams& InParams);
	static void OpenWithNamed(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, uint32 InArrangeId);
	static void OpenMissionStop(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, uint32 InBladeId);
	static void OpenItem(GfMenuCallContext* InCallContext, uint32 InCommonWindowId, uint32 InItemId);
	static void OpenGetItem(GfMenuCallContext* InCallContext, GfMenuItemList* InItemList);
	static void OpenDriverChange(GfMenuCallContext* InCallContext, uint32 InPrevDriverId, GfMenuDriverList* InDriverList);
	static void OpenOwnerChange(GfMenuCallContext* InCallContext, uint32 InPrevDriverId, uint32 InNewDriverId);
	static void OpenBuySell(GfMenuCallContext* InCallContext, const GfMenuCommonTextBuySellParams& InParams);
	static void Close();
	static void SetupDialog(ui::ObjAcc InObjAcc);

	explicit GfMenuObjCommonText(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjCommonText() override;
	virtual void Initialize() override;

private:
	static inline GfMenuIdList* SubMenuIdList = nullptr;
	static inline GfMenuItemList* ItemList = nullptr;
	static inline GfMenuDriverList* DriverChangeList = nullptr;
	static inline bool bOpenNamedDialog = false;

	uint32 PrevPriorityMin = 0;
	uint32 BuySellPrice = 0;
	GfMenuCommonTextWindowType WindowType = GfMenuCommonTextWindowType_INVALID;
	mm::Ref<ui::ControlCursorSelect> DialogCursor;
	mm::Ref<ui::ControlCursorSelect> DriverChangeCursor;
	mm::Ref<ui::SelectObjList> MercenaryObjList;
	mm::Ref<ui::ControlCursorSelect> MercenaryCursor;
	mm::Ref<GfMenuReferenceNumber> MercenaryMissionIdRef;
	mm::Ref<GfMenuReferenceNumber> MercenaryZoneIdRef;
	mm::Ref<GfMenuBladeList> KizunaTalkBladeList;
	mm::Ref<GfMenuDriverList> KizunaTalkDriverList;
	mm::Ref<ui::SelectObjList> KizunaTalkObjList;
	mm::Ref<ui::SelectObjList> DriverChangeObjList;
	mm::Ref<GfMenuReferenceNumber> BuySellCountRef;
	mm::Ref<GfMenuReferenceNumber> BuySellTotalPriceRef;

	class MainListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DialogListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		GfMenuCommonTextDialogType Type = GfMenuCommonTextDialogType_Ok;
		bool bOpen = false;
	};

	class ErrorListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class MercenaryListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class KizunaTalkListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class GetItemListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class SelectListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bSubMenu = false;
		bool bOpen = false;
		uint16 BaseWindowHeight = 0;
	};

	class DriverChangeListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class OwnerChangeListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class NumSelectListener : public GfMenuObjListener<GfMenuObjCommonText>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
