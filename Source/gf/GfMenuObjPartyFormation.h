#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

class GfMenuObjPartyFormation : public GfMenuObj
{
public:
	static void SetFieldOpen();

	explicit GfMenuObjPartyFormation(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjPartyFormation() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupDriverSelect(ui::ObjAcc InDriverSelectLayAcc);
	void SetupDriverLayout(ui::ObjAcc InDriverSelectLayAcc, uint32 InMode);
	void RefreshRemoveAddOperation(ui::ObjAcc InDriverSelectLayAcc, uint32 InDriverIndex);
	bool SeqAnnounceChange();
	bool SeqWaitOpen();

private:
	static constexpr uint32 DRIVER_MAX = 7;

	GfMenuSequence<GfMenuObjPartyFormation, 8> Sequence;
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuCallContext> AnnounceChangeCallContext;
	mm::Ref<GfMenuReferenceNumber> DriverPartyIndices[DRIVER_MAX];
	uint32 FormationDriverCount = 0;
	uint32 ReserveDriverCount = 0;
	uint32 SelectIndex = 0;
	uint32 DragIndex = NO_INDEX;
	bool bAddRemoveEnable = true;
	bool bFieldOpen = false;
	bool bPartyChanged = false;
	bool bRefreshing = false;
	mm::Recti16 DriverDefaultPlateRect;

	class MainListener : public GfMenuObjListener<GfMenuObjPartyFormation>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DriverSelectListener : public GfMenuObjListener<GfMenuObjPartyFormation>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
