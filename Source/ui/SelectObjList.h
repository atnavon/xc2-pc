#pragma once

#include "ui.h"

#include "ListInfo.h"

MM_NAMESPACE(ui)

class SelectObjList : public ui::ListInfo<ui::ObjHandle>
{
public:
	static ui::SelectObjList* Create(const mm::CallInfo& InCallInfo, mm::MemHandle InMemHandle);

	SelectObjList();
	void AddObj(ui::ObjHandle InObjHandle);
	void RemoveObj(ui::ObjHandle InObjHandle);
	ui::ObjHandle GetObj(uint32 InIndex);
	ui::ObjHandle GetSelectObj();
	void PickupObj(ui::ObjHandle InParentHandle, ui::NameList InNameList);

private:
};

MM_NAMESPACE_END()
