#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "ui/IInputSelectChecker.h"

MM_NAMESPACE(gf)

enum GfMainMenuCategory : uint8
{
	GfMainMenuCategory_Characters,
	GfMainMenuCategory_SkipTravel,
	GfMainMenuCategory_Quests,
	GfMainMenuCategory_Blades,
	GfMainMenuCategory_Mercs,
	GfMainMenuCategory_Items,
	GfMainMenuCategory_System,
};

enum GfMainMenuMoveType : uint8
{
	GfMainMenuMoveType_Expand,
	GfMainMenuMoveType_Collapse,
	GfMainMenuMoveType_SetCollapsed,
	GfMainMenuMoveType_SetExpanded,
};

enum GfMainMenuCharChangeMode : uint8
{
	GfMainMenuCharChangeMode_Driver,
	GfMainMenuCharChangeMode_Blade,
	GfMainMenuCharChangeMode_BladeNoHana,
	GfMainMenuCharChangeMode_DriverIncludeGuest,
};

struct GfMainMenuCharChangeParams
{
	GfMainMenuCharChangeMode Mode = GfMainMenuCharChangeMode_Driver;
	GfMainMenuCharChangeMode PrevMode = GfMainMenuCharChangeMode_Driver;
	uint32 PrevCount = 0;
	uint32 DriverId = 0;
	ui::ObjHandle InputListenerObjHandle;
	GfMenuDriverList* DriverList = nullptr;
	GfMenuBladeList* BladeList = nullptr;
	bool bRefresh = false;
	bool bPrevOpen = false;
	bool bExcludeTemp = true;
};

UI_EVENT3(GfMenuObjEvent_MainMenuCharChangeOpen, GfMenuObjEvent_Open::EventType, GfMainMenuCharChangeMode, Mode, ui::ObjHandle, InputListenerObjHandle, bool, bRefresh);
UI_EVENT1(GfMenuObjEvent_MainMenuIndexSetItem, 257, int32, Index);
UI_EVENT1(GfMenuObjEvent_MainMenuIndexSetIndexText, 258, uint16, SubContentsId);
UI_EVENT1(GfMenuObjEvent_MainMenuDispCursor, 259, bool, bEnable);
UI_EVENT(GfMenuObjEvent_MainMenuReturn, 261);
UI_EVENT1(GfMenuObjEvent_MainMenuSetCancelEnable, 262, bool, bEnable);
UI_EVENT(GfMenuObjEvent_MainMenuClose, 263);
UI_EVENT1(GfMenuObjEvent_MainMenuSetSubLayer, 264, uint16, SubLayerId);
UI_EVENT(GfMenuObjEvent_MainMenuCharChangeDisable, 265);
UI_EVENT1(GfMenuObjEvent_MainMenuSetGuideText, 266, uint16, GuideId);
UI_EVENT1(GfMenuObjEvent_MainMenuSetDispGuide, 267, bool, bEnable);
UI_EVENT(GfMenuObjEvent_MainMenuCharChangePlace, 268);
UI_EVENT(GfMenuObjEvent_MainMenuDispCloseButton, 269);
UI_EVENT(GfMenuObjEvent_MainMenuMapJump, 270);

class GfMenuObjMainMenu : public GfMenuObj, ui::IInputSelectChecker
{
public:
	static void SetOpenCategory(GfMainMenuCategory InCategory);
	static void Return();
	static void SetSubIndexText(uint16 InSubContentsId);
	static void SetCloseKeyEnable(bool bInEnable);
	static void SetCancelKeyEnable(bool bInEnable);
	static void SetSubLayer(uint16 InLayerId);
	static void SetGuideText(uint16 InGuideId);
	static void SetDispGuide(bool bInEnable);
	static void SetDispGold(bool bInEnable);
	static void DispCloseButton();
	static void OpenCharChange(ui::ObjHandle InInputObjHandle, GfMainMenuCharChangeMode InMode, bool bInRefresh);
	static void CloseCharChange();
	static void DisableCharChange();
	static bool CharChangeOpenSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams, uint32& OutCount);
	static void CharChangePlaceSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams);
	static void CharChangeCloseSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams);
	static void CharChangeInputSub(ui::ObjAcc InCharChangeLayAcc, GfMainMenuCharChangeParams& InParams, int32 InIndex);
	static void CharChangeInitDriver(ui::ObjAcc InRootAcc, GfMenuDriverList* InDriverList);
	static void CharChangeInitBlade(ui::ObjAcc InRootAcc, GfMenuBladeList* InBladeList);
	static void CharChangeRefreshDriver(ui::ObjAcc InCharChangeLayAcc, GfMenuDriverList* InDriverList);
	static void CharChangeRefreshBlade(ui::ObjAcc InCharChangeLayAcc, GfMenuBladeList* InBladeList);
	static void ExecMapJump();
	static void SetupMainMenu(ui::ObjAcc InMainLayAcc, const mm::InlineVector<uint32, 8>& InItemIds);
	static ui::ControlHandle MoveMainMenu(ui::ObjAcc InRootAcc, GfMainMenuMoveType InType, ui::ObjHandle InEventObjHandle = ui::ObjHandle());
	static ui::Str GetContentsText(uint32 InItemId);
	static bool IsOpenDirect();
	static bool IsOpenCharMenu();

	explicit GfMenuObjMainMenu(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMainMenu() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	virtual bool IInputSelectChecker_IsEnableSelect(ui::ObjHandle InObjHandle, int32 InIndex) override;
	bool SeqTerminate();
	bool SeqConfirmQuit(uint32& InOutState);

private:
	static inline bool bCancelEnable = false;
	static inline bool bOpenDirect = false;
	static inline uint32 OpenMenuLayerId = 0;

	int32 SelectIndex = NO_INDEX;
	int32 PrevSelectIndex = NO_INDEX;
	uint16 SubmenuLayerId = 0;
	bool bOpenCategory = false;
	bool bAnySelect = false;
	bool bMapJump = false;
	mm::InlineVector<uint32, 8> ItemIds;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	mm::Ref<GfMenuCallContext> BackgroundMoveCallContext;
	mm::Ref<GfMenuDriverList> CharChangeDriverList;
	mm::Ref<GfMenuBladeList> CharChangeBladeList;
	ui::ObjHandle CharChangeInputListenerObjHandle;
	GfMenuSequence<GfMenuObjMainMenu, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjMainMenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bGuideDisp = false;
	};

	class ContentsListener : public GfMenuObjListener<GfMenuObjMainMenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class IndexListener : public GfMenuObjListener<GfMenuObjMainMenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CloseListener : public GfMenuObjListener<GfMenuObjMainMenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CharChangeListener : public GfMenuObjListener<GfMenuObjMainMenu>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		GfMainMenuCharChangeMode OpenMode = GfMainMenuCharChangeMode(-1);
		uint32 OpenCount = 0;
		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
