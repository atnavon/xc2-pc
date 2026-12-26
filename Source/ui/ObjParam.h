#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ui)

class ObjParam : public mm::NoCopy
{
public:
	explicit ObjParam(ui::ObjHandle InObjHandle);
	virtual ~ObjParam();
	virtual void Apply(float& InOutAlpha) = 0;
	void Clear();

private:
	MM_INTRUSIVE_LIST_OBJ(ui::ObjParam);
	ui::ObjHandle ObjHandle;
};

MM_NAMESPACE_END()
