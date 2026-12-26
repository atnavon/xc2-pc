#pragma once

#include "gf.h"

#include "GfCreditReader.h"
#include "GfMenuObj.h"

#include "mm/InlineVector.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_StaffrollOpen, 33, float, Duration, int32, Offset);

enum GfStaffrollState : uint8
{
	GfStaffrollState_Loading,
	GfStaffrollState_Ready,
	GfStaffrollState_Playing,
	GfStaffrollState_Finished,
};

struct GfStaffrollRowInfo
{
	int32 Position = 0;
	int32 Height = 0;
	uint32 RowIndex = 0;
	bool bCreated = false;
	bool bFixed = false;
	mm::InlineVector<ui::ObjHandle, 4> ObjHandles;
};

class GfMenuObjStaffroll : public GfMenuObj
{
public:
	static void Start(float InDuration, int32 InOffset);
	static void FadeOut();

	explicit GfMenuObjStaffroll(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjStaffroll() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	ui::ObjHandle CreateText(uint32 InColumnIndex, const GfCreditColumn& InColumn);

private:
	mm::Ref<fw::CommonResource> Resource;
	GfCreditReader Reader;
	GfStaffrollState State = GfStaffrollState_Loading;
	uint32 TotalHeight = 0;
	uint32 RowIndex = 0;
	float Position = 0.0f;
	float Speed = 0.0f;
	bool bEndRows = false;
	mm::Vector<GfStaffrollRowInfo> Rows;

	class MainListener : public GfMenuObjListener<GfMenuObjStaffroll>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
