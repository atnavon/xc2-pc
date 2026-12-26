#pragma once

#include "ui.h"

#include "ControlSimple.h"
#include "ObjPluginDisp.h"

MM_NAMESPACE(ui)

enum ObjNumberMode : uint32
{
	ObjNumberMode_None,
	ObjNumberMode_Text,
	ObjNumberMode_TextMoney,
	ObjNumberMode_Image,
	ObjNumberMode_Gauge,
};

class ObjPluginNumber : public ui::ObjPluginDisp
{
public:
	MM_RTTI_CHILD(ui::ObjPluginNumber, ui::ObjPluginDisp);

	static ui::ObjPluginNumber* Create(ui::ObjHandle InObjHandle);

	ObjPluginNumber();
	virtual ~ObjPluginNumber() override;
	virtual void Reload(ui::ObjAcc InObjAcc) override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetTextFormat(const char* InFormat);
	void SetNumber(int32 InValue);
	void SetMin(int32 InMin);
	void SetMax(int32 InMax);
	void SetInterpolateMode(float InDuration);
	void SetNumberReverseMode(bool bInEnable);
	int32 GetNumber() const;
	int32 GetMin() const;
	int32 GetMax() const;

private:
	ui::ObjNumberMode Mode = ui::ObjNumberMode_None;
	int32 Number = 0;
	int32 Min = 0;
	int32 Max = 9999;
	bool bReverse = false;
	bool bInterpolate = false;
	float InterpolateDuration = 0.0f;
	const char* FormatStr = nullptr;
	ui::ControlSimple<1> NumberControl;
	ui::ControlSimpleUpdater<1> NumberControlUpdater;
};

MM_NAMESPACE_END()
