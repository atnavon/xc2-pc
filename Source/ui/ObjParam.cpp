#include "ObjParam.h"

#include "Obj.h"
#include "Util.h"

ui::ObjParam::ObjParam(ui::ObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	ui::Util::GetObj(InObjHandle)->RegisterParam(this);
}

ui::ObjParam::~ObjParam()
{
	if (ObjHandle)
	{
		if (ui::Obj* Obj = ui::Util::GetObj(ObjHandle))
		{
			Obj->UnregisterParam(this);
		}
	}
}

void ui::ObjParam::Clear()
{
	ObjHandle = ui::ObjHandle();
}
