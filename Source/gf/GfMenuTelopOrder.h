#pragma once

#include "gf.h"

#include "GfSingleton.h"

#include "mm/InlineQueue.h"

#include "ui/ObjEventListener.h"

MM_NAMESPACE(gf)

enum GfTelopOrderType : uint8
{
	GfTelopOrderType_None,
	GfTelopOrderType_Zone,
	GfTelopOrderType_Location,
};

struct GfMenuTelopOrderItem
{
	GfTelopOrderType Type = GfTelopOrderType_None;
	ui::ObjHandle ObjHandle;
	ui::ObjEvent ObjEvent;
};

class GfMenuTelopOrder : public GfSingleton<GfMenuTelopOrder>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Start(GfTelopOrderType InType, ui::ObjHandle InObjHandle, const ui::ObjEvent& InObjEvent);
	static void Finish(GfTelopOrderType InType);

	GfMenuTelopOrder();
	virtual ~GfMenuTelopOrder() override;

private:
	mm::InlineQueue<GfMenuTelopOrderItem, 20> Items;
	GfTelopOrderType ActiveType = GfTelopOrderType_None;
};

MM_NAMESPACE_END()
