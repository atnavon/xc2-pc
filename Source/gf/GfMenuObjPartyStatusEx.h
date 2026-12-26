#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_PartyStatusExLevelup, 257, uint32, PartyIndex);

class GfMenuObjPartyStatusEx : public GfMenuObj
{
public:
	static void Disp(bool bInEnable);
	static void Open();
	static void Close();
	static void Levelup(uint32 InPartyIndex);
	static void ClearDying(uint32 InPartyIndex);

	explicit GfMenuObjPartyStatusEx(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjPartyStatusEx() override;
	virtual void Initialize() override;
	void SetupPartyStatus(ui::ObjAcc InMainLayAcc);

private:
	mm::Ref<GfMenuRewriteNumber> HpRewriteNumber;
	ui::ControlHandle MoveControlHandles[GF_PARTY_ACTIVE_MAX];

	class MainListener : public GfMenuObjListener<GfMenuObjPartyStatusEx>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
