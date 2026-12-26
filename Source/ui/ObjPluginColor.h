#pragma once

#include "ui.h"

#include "ObjPluginDisp.h"

MM_NAMESPACE(ui)

enum ObjColorMode : uint8
{
	ObjColorMode_Mul,
	ObjColorMode_Add,
};

class ObjPluginColor : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginColor, ui::ObjPluginDisp);

	static ui::ObjPluginColor* Create(ui::ObjHandle InObjHandle);

	ObjPluginColor();
	virtual ~ObjPluginColor() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	void SetColor(const mm::Col3& InColor);
	void SetColor(const char* InName);
	void SetColorAdd(const mm::Col3& InColor);
	void SetColorAdd(const char* InName);
	void SetColorMul(const mm::Col3& InColor);
	void SetColorMul(const char* InName);
	void SetColorMode(ui::ObjColorMode InMode);

private:
	mm::Col3 Color = mm::Col3::White;
	ui::ObjColorMode Mode = ui::ObjColorMode_Mul;
};

MM_NAMESPACE_END()
