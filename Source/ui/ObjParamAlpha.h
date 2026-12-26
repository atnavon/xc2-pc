#pragma once

#include "ui.h"

#include "ObjParam.h"

MM_NAMESPACE(ui)

class ObjParamAlpha : public ui::ObjParam
{
public:
	explicit ObjParamAlpha(ui::ObjHandle InObjHandle);
	virtual ~ObjParamAlpha() override;
	virtual void Apply(float& InOutAlpha) override;
	void SetAlpha(float InAlpha);
	float GetAlpha() const;

private:
	float Alpha = 0.0f;
};

MM_NAMESPACE_END()
