#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_LevelUpSelectOpen, 33, uint32, DriverId);

class GfMenuObjLevelUpSelect : public GfMenuObj
{
public:
	static void OpenLevelSelect(GfMenuCallContext* InCallContext, uint32 InDriverId);
	static uint32 GetLevelMin(uint32 InDriverId);

	explicit GfMenuObjLevelUpSelect(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjLevelUpSelect() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void UpdateBonusExp();
	bool SeqConfirmLevelUp(uint32& InOutState);
	bool SeqConfirmLostExp(uint32& InOutState);
	bool SeqExecLevelUp(uint32& InOutState);

private:
	GfMenuSequence<GfMenuObjLevelUpSelect, 8> Sequence;
	uint32 TargetLevel = 0;
	bool bLevelDown = false;
	bool bBonusExpOverflow = false;
	mm::Ref<GfMenuReferenceNumber> LevelRef;
	mm::Ref<GfMenuReferenceNumber> BonusExpRef;

	class MainListener : public GfMenuObjListener<GfMenuObjLevelUpSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SelectListener : public GfMenuObjListener<GfMenuObjLevelUpSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class DriverImageListener : public GfMenuObjListener<GfMenuObjLevelUpSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
