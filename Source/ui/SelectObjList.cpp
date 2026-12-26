#include "SelectObjList.h"

#include "ObjLayout.h"
#include "Util.h"

ui::SelectObjList* ui::SelectObjList::Create(const mm::CallInfo& InCallInfo, mm::MemHandle InMemHandle)
{
	ui::SelectObjList* SelectObjList = mm::New<ui::SelectObjList>(mm::AllocHandle(ui::Mem_Proc, InCallInfo));

	ui::ListInfoParams Params;

	Params.PageRowSize = 32;

	SelectObjList->Initialize(InMemHandle, Params);

	return SelectObjList;
}

ui::SelectObjList::SelectObjList()
	: ui::ListInfo<ui::ObjHandle>(ui::Mem_Proc)
{
}

void ui::SelectObjList::AddObj(ui::ObjHandle InObjHandle)
{
	for (uint32 i = 0; i < Count; ++i)
	{
		if (Contents[i] == InObjHandle)
		{
			return;
		}
	}

	AddContents(InObjHandle);
}

void ui::SelectObjList::RemoveObj(ui::ObjHandle InObjHandle)
{
	for (uint32 i = 0; i < Count; ++i)
	{
		if (Contents[i] == InObjHandle)
		{
			RemoveContents(i);

			return;
		}
	}
}

ui::ObjHandle ui::SelectObjList::GetObj(uint32 InIndex)
{
	return GetContents(InIndex);
}

ui::ObjHandle ui::SelectObjList::GetSelectObj()
{
	return GetContents(GetIndex());
}

void ui::SelectObjList::PickupObj(ui::ObjHandle InParentHandle, ui::NameList InNameList)
{
	if (ui::ObjLayout* ParentLayoutObj = ui::Util::GetLayoutObj(InParentHandle))
	{
		uint32 ObjCount = 0;

		while (true)
		{
			if (ui::ObjHandle ObjHandle = ParentLayoutObj->SearchChild(InNameList(ObjCount)))
			{
				AddContents(ObjHandle);

				ObjCount++;
			}
			else
			{
				break;
			}
		}
	}
}
