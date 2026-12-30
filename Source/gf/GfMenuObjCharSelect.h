#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

#include "mm/InlineArray.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_CharSelectOpenDetail, 33, bool, bBlade);
UI_EVENT1(GfMenuObjEvent_CharSelectSetupDriverFadeIn, 257, uint32, BladeCount);
UI_EVENT1(GfMenuObjEvent_CharSelectSetupDriverNoFade, 258, uint32, BladeCount);
UI_EVENT1(GfMenuObjEvent_CharSelectSetupDriverNoReset, 259, uint32, BladeCount);
UI_EVENT(GfMenuObjEvent_CharSelectSetupReturnSubMenu, 260);
UI_EVENT1(GfMenuObjEvent_CharSelectSetupStatusMove, 261, uint16, FSMenuId);
UI_EVENT(GfMenuObjEvent_CharSelectSetupStatusReset, 262);
UI_EVENT1(GfMenuObjEvent_CharSelectSpecialReturn, 263, bool, bChange);
UI_EVENT1(GfMenuObjEvent_CharSelectSelectChar, 264, uint32, BladeId);
UI_EVENT1(GfMenuObjEvent_CharSelectExecCharPosScale, 265, bool, bBlade);

struct GfMenuCharSelectCharInfo
{
	uint32 DriverId = 0;
	uint32 BladeIds[GF_DRIVER_BLADE_SLOT_MAX] = {};
};

enum GfMenuCharSelectFadeType : uint8
{
	GfMenuCharSelectFadeType_Alpha,
	GfMenuCharSelectFadeType_Left,
	GfMenuCharSelectFadeType_Right,
};

class GfMenuObjCharSelect : public GfMenuObj
{
public:
	static void SetDriver(uint32 InDriverId);
	static void SetBlade(uint32 InBladeId);
	static bool Attach(GfMenuCallContext* InCallContext);
	static void ReturnSubMenu();
	static void ExecCharPosScale(bool bInBlade);
	static void SetCharPosScale(bool bInBlade, uint32 InId, uint32 InIndex = CHARACTER_MAX, bool bInSolo = false);
	static void DispOnChar(bool bInBlade);
	static void DispOffChar(bool bInBlade);
	static ui::ControlHandle SetFadeIn(ui::ObjAcc InObjAcc, GfMenuCharSelectFadeType InType, uint32 InEventParam = 0, ui::ObjHandle InEventObjHandle = ui::ObjHandle());
	static ui::ControlHandle SetFadeOut(ui::ObjAcc InObjAcc, GfMenuCharSelectFadeType InType, uint32 InEventParam = 0, ui::ObjHandle InEventObjHandle = ui::ObjHandle());
	static bool IsCustomizeEnableChar(uint32 InCharId);
	static bool IsMoveBusy();
	static bool IsSelectBusy();

	explicit GfMenuObjCharSelect(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjCharSelect() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupCharSelect(ui::ObjAcc InMainLayAcc);
	void SetupCharSubMenu(ui::ObjAcc InSubMenuLayAcc);
	void RefreshCharSelect(uint32 InDriverId);
	void RefreshDriver(uint32 InDriverId);
	void RefreshPartyIndex(uint32 InDriverId);
	void MoveCharSubMenuIn(uint32 InIndex, bool bInFade, bool bInSolo);
	void MoveCharSubMenuOut(uint32 InIndex, bool bInAll);
	void SetDriverPos(ui::ObjAcc InMainLayAcc, uint32 InDriverId);
	void SetCharOffset(uint32 InDriverId);
	void SetPartyData();
	void AdjustBladeList(uint32 InDriverId);
	void UpdateSpecialOperation();
	void UpdateOutfitOperation();
	uint32 GetSelectCharId() const;
	uint32 GetEquipBladeCount(uint32 InDriverId);
	uint32 GetEquipBladeCount(const GfMenuCharSelectCharInfo& InCharInfo);
	bool SeqStreamWait();
	bool SeqStreamWaitSelectBefore();
	bool SeqStreamWaitSelect();
	bool SeqStreamWaitMoveDriver();
	bool SeqStreamWaitMoveBlade();
	bool SeqWaitSelect();
	bool SeqSpecialConfirm(uint32& InOutState);
	bool SeqSpecialConfirmWaitError();
	bool SeqSpecialConfirmSelect(uint32& InOutState);
	bool SeqConfirmItem(uint32& InOutState);
	bool SeqSpecialReturn();
	bool SeqSpecialReturnChange();
	bool SeqSpecialChangeParty();
	bool SeqSpecialHomuraToHikari();
	bool SeqSpecialHikariToHomura();
	bool SeqSpecialNiaBlade();
	bool SeqSpecialNiaDriver();
	bool SeqSpecialMomoToImaginary();
	bool SeqSpecialMomoToReal();
	void ChangeMomoImaginaryCurrent(bool bInEnable);

private:
	static constexpr uint32 CHARACTER_MAX = 4;

	static inline bool bMoveBusy = false;
	static inline bool bSelectBusy = false;

	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuBladeList> BladeList[GF_DRIVER_BLADE_SLOT_MAX];
	mm::Ref<ui::ControlCursorSelect> SubMenuCursor;
	mm::Ref<GfMenuItemList> ToraIdeaItemList;
	mm::Ref<GfMenuCallContext> ToraIdeaCallContext;
	GfVoiceHandle VoiceHandle;
	bool bFadeOut = true;
	bool bOpenDelay = false;
	bool bSingleCharMode = false;
	bool bSingleCharBlade = false;
	bool bSelectSkipAnim = false;
	uint32 SingleCharId = 0;
	uint32 ReturnDriverId = 0;
	uint32 SelectCharIndex = 0;
	uint32 SelectOrderIndex = 0;
	uint32 SelectOrderCount = 0;
	uint32 OrderFSMenuId = 0;
	uint8 SpecialActionIndex = NO_INDEX;
	mm::InlineArray<uint16, CHARACTER_MAX> CharDefaultPriority;
	mm::InlineArray<GfMenuCharSelectCharInfo, CHARACTER_MAX + 1> CharInfos;
	mm::InlineArray<ui::ControlHandle, CHARACTER_MAX + 1> CharControlHandles;
	mm::InlineVector<uint16, 5> CharDriverOrderIds;
	mm::InlineVector<uint16, 3> CharBladeOrderIds;
	mm::InlineVector<uint16, 4> CharHanaOrderIds;
	mm::Vec2i16 StatusPos;
	GfMenuSequence<GfMenuObjCharSelect, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bMoveBlade = false;
	};

	class CharListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SubMenuListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};

	class DetailListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bBlade = false;
	};

	class StatusListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DriverListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class MoveListener : public GfMenuObjListener<GfMenuObjCharSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
