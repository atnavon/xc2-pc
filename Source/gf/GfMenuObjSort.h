#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT4(GfMenuObjEvent_SortOpen, 33, ui::ObjHandle, OwnerObjHandle, ui::ObjHandle, LabelTxtHandle, uint32, SortGroupId, uint32, SortIndex);

class GfMenuObjSort : public GfMenuObj
{
public:
	static void Open(ui::ObjHandle InOwnerObjHandle, ui::ObjHandle InLabelTxtHandle, uint32 InSortGroupId, uint32 InSortIndex);
	static void Close();
	static void SetSortLabelText(ui::ObjAcc InTxtAcc, uint32 InSortId);
	static uint32 GetSortId(uint32 InSortGroupId, uint32 InSortIndex);

	explicit GfMenuObjSort(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjSort() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void RefreshItem(ui::ObjAcc InMainLayAcc);

private:
	ui::ObjHandle OwnerObjHandle;
	ui::ObjHandle LabelTxtHandle;
	mm::Ref<GfMenuIdList> SortIdList;

	class MainListener : public GfMenuObjListener<GfMenuObjSort>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		int32 StartIndex = NO_INDEX;
	};
};

MM_NAMESPACE_END()
