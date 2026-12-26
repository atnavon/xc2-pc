#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_BladeChangePushRally, 258);
UI_EVENT1(GfMenuObjEvent_BladeChangePush, 259, uint32, Index);
UI_EVENT1(GfMenuObjEvent_BladeChangeSetChainAttack, 260, bool, bEnable);
UI_EVENT(GfMenuObjEvent_BladeChangeRefreshBattleMode, 261);
UI_EVENT1(GfMenuObjEvent_BladeChangeChainAttackChangeBlade, 262, uint32, Index);

enum GfMenuObjBladeChangeSlotFlag : uint8
{
	GfMenuObjBladeChangeSlotFlag_RecastReady,
	GfMenuObjBladeChangeSlotFlag_Current,
	GfMenuObjBladeChangeSlotFlag_COUNT,
};

MM_ENUM_BITMAP(GfMenuObjBladeChangeSlotFlag, GfMenuObjBladeChangeSlotFlags);

class GfMenuObjBladeChange : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void OpenDriverSolo();
	static void CloseDriverSolo();
	static void PushRally();
	static void Push(uint32 InIndex);
	static void DispInfo(bool bInEnable);
	static void RefreshBattleMode();
	static void StartChainAttack(GfMenuCallContext* InCallContext);
	static void ExitChainAttack();

	explicit GfMenuObjBladeChange(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeChange() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void UpdateFace(uint32 InIndex);

private:
	static inline bool bDriverSolo = false;

	ui::ControlHandle OpenControlHandle;
	ui::ControlHandle FaceMarkControlHandle;
	bool bOpen = false;
	bool bChainAttack = false;
	GfMenuObjBladeChangeSlotFlags SlotFlags[GF_DRIVER_BLADE_SLOT_MAX];
	GfMenuSequence<GfMenuObjBladeChange, 4> Sequence;

	class BladeListener : public GfMenuObjListener<GfMenuObjBladeChange>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bCanRally = false;
	};

	class DriverSoloListener : public GfMenuObjListener<GfMenuObjBladeChange>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		ui::ControlHandle ControlHandle;
	};
};

MM_NAMESPACE_END()
