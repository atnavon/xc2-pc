#pragma once

#include "gf.h"

#include "GfMenuObj.h"

#include "ui/Str.h"

MM_NAMESPACE(gf)

enum GfMenuObjDropItemType : uint8
{
	GfMenuObjDropItemType_Gold,
	GfMenuObjDropItemType_Heal,
	GfMenuObjDropItemType_Get,
	GfMenuObjDropItemType_Sell,
	GfMenuObjDropItemType_EtherCube,
};

struct GfMenuObjDropItemOpenParams
{
	GfMenuObjDropItemType Type = {};
	int32 Value = 0;
	ui::Str Name;
	mm::Vec3 Position = mm::Vec3::Zero;
};

UI_EVENT4(GfMenuObjEvent_DropItemOpen, 33, GfMenuObjDropItemType, DropType, int32, Value, GfMenuStrHandle, StrHandle, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_DropItemClose, 34, uint32, DuplicateIndex);

class GfMenuObjDropItem : public GfMenuObj
{
public:
	static void Open(const GfMenuObjDropItemOpenParams& InParams);
	static void Close(ui::ObjHandle InObjHandle);
	static void CloseAll();
	static void RemoveObject(ui::ObjAcc InObjAcc);

	explicit GfMenuObjDropItem(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjDropItem() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjDropItem>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
