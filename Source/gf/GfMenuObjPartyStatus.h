#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "mm/InlineBitmap.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_PartyStatusOpen, 33, bool, bForce);
UI_EVENT1(GfMenuObjEvent_PartyStatusClose, 34, bool, bForce);
UI_EVENT5(GfMenuObjEvent_PartyStatusComboRequestOpen, 257, uint32, PartyIndex, uint32, ElementalComboId, uint32, ElementalComboStage, bool, bEnableStart, ml::PadButton, Button);
UI_EVENT2(GfMenuObjEvent_PartyStatusComboRequestClose, 258, uint32, PartyIndex, bool, bPermit);
UI_EVENT5(GfMenuObjEvent_PartyStatusComboRequestReset, 259, uint32, PartyIndex, uint32, ElementalComboId, uint32, ElementalComboStage, bool, bEnableStart, ml::PadButton, Button);
UI_EVENT1(GfMenuObjEvent_PartyStatusComboRequestSetup, 263, uint32, PartyIndex);
UI_EVENT1(GfMenuObjEvent_PartyStatusComboRequestUpdate, 264, uint32, PartyIndex);
UI_EVENT2(GfMenuObjEvent_PartyStatusMemberChange, 265, uint32, PartyIndex, uint32, DriverId);
UI_EVENT1(GfMenuObjEvent_PartyStatusLock, 272, bool, bEnable);

class GfMenuObjPartyStatus : public GfMenuObj
{
public:
	static void Open(bool bInForce);
	static void Close(bool bInForce);
	static void Lock(bool bInEnable);
	static void MemberChange(uint32 InPartyIndex, uint32 InDriverId);
	static void AttachComboRequest(GfMenuCallContext* InCallContext);
	static void OpenComboRequest(uint32 InPartyIndex, uint32 InElementalComboId, uint32 InElementalComboStage, bool bInEnableStart, ml::PadButton InButton);
	static void ResetComboRequest(uint32 InPartyIndex, uint32 InElementalComboId, uint32 InElementalComboStage, bool bInEnableStart, ml::PadButton InButton);
	static void CloseComboRequest(uint32 InPartyIndex, bool bInPermit);

	explicit GfMenuObjPartyStatus(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjPartyStatus() override;
	virtual void Initialize() override;
	void OpenPartyStatus(ui::ObjAcc InMainLayAcc);
	void ClosePartyStatus(ui::ObjAcc InMainLayAcc);
	void SetupComboRequest(ui::ObjAcc InComboRequestLayAcc, uint32 InPartyIndex, uint32 InElementalComboId, uint32 InElementalComboStage, bool bInEnableStart, ml::PadButton InButton);

private:
	bool bLock = false;
	ui::ControlHandle ComboRequestControlHandles[GF_PARTY_ACTIVE_MAX];
	ui::ControlHandle ComboRequestLoopControlHandles[GF_PARTY_ACTIVE_MAX];

	class MainListener : public GfMenuObjListener<GfMenuObjPartyStatus>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 ShowDriverBitmap = 0;
		bool bOpen = false;
		bool bWantOpen = false;
		bool bForceOpen = false;
		bool bAutoOpen = false;
	};

	class ComboRequestListener : public GfMenuObjListener<GfMenuObjPartyStatus>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		mm::InlineBitmap<GF_PARTY_ACTIVE_MAX> DispBitmap;
	};
};

MM_NAMESPACE_END()
