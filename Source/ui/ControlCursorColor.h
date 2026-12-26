#pragma once

#include "ui.h"

#include "ControlObj.h"

MM_NAMESPACE(ui)

struct ControlCursorColorParams
{
	ui::NameList DispObjNameList;
	ui::NameList ColorObjNameList;
	const char* SelectColorName = "txt_normal2";
	const char* UnselectColorName = "txt_normal2";
};

class ControlCursorColor : public ui::ControlObj
{
public:
	static ui::ControlCursorColor* Create(const mm::CallInfo& InCallInfo, ui::ObjHandle InObjHandle, const ui::ControlCursorColorParams& InParams, ui::SelectObjList* InObjList);

	explicit ControlCursorColor(ui::ObjHandle InObjHandle);
	virtual ~ControlCursorColor() override;
	virtual void Update(float InDeltaTime) override;
	bool InputChange(int32 InIndex);
	void Open(int32 InIndex);
	void SetIndex(int32 InIndex);
	void SetDisp(bool bInEnable);
	ui::SelectObjList* GetSelectObjList();

private:
	mm::Ref<ui::SelectObjList> SelectObjList;
	int32 SelectIndex = 0;
	ui::ControlCursorColorParams Params;
};

MM_NAMESPACE_END()
