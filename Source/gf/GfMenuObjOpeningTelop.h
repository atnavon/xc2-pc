#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

enum GfOpeningTelopSide : uint8
{
	GfOpeningTelopSide_Center,
	GfOpeningTelopSide_Left,
	GfOpeningTelopSide_Right,
	GfOpeningTelopSide_COUNT,
};

UI_EVENT2(GfMenuObjEvent_OpeningTelopOpen, 33, GfOpeningTelopSide, Side, uint32, ImageIndex);
UI_EVENT1(GfMenuObjEvent_OpeningTelopClose, 34, GfOpeningTelopSide, Side);

class GfMenuObjOpeningTelop : public GfMenuObj
{
public:
	static void OpenCenter(uint32 InImageIndex);
	static void OpenLeft(uint32 InImageIndex);
	static void OpenRight(uint32 InImageIndex);
	static void CloseCenter();
	static void CloseLeft();
	static void CloseRight();

	explicit GfMenuObjOpeningTelop(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjOpeningTelop() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	mm::Ref<ui::SelectObjList> StreamingObjList;
	uint32 LineCounts[GfOpeningTelopSide_COUNT] = {};

	class MainListener : public GfMenuObjListener<GfMenuObjOpeningTelop>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
