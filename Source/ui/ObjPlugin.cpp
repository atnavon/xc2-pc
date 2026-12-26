#include "ObjPlugin.h"

#include "ObjAcc.h"

ui::ObjPlugin::ObjPlugin()
	: mm::RefObj(ui::Mem_Proc)
{
	Flags.Set(ui::ObjPluginFlag_Update);
}

ui::ObjPlugin::~ObjPlugin()
{
}

void ui::ObjPlugin::Reload(ui::ObjAcc InObjAcc)
{
}

void ui::ObjPlugin::Update(ui::ObjAcc InObjAcc)
{
	Flags.Clear();
}

bool ui::ObjPlugin::IsUpdate(ui::ObjAcc InObjAcc) const
{
	if (InObjAcc.IsDisp())
	{
		return Flags.Test(ui::ObjPluginFlag_Update);
	}
	else
	{
		return false;
	}
}

void ui::ObjPlugin::SetUpdate()
{
	Flags.Set(ui::ObjPluginFlag_Update);
}

void ui::ObjPlugin::SetNoInterpolate()
{
	Flags.Set(ui::ObjPluginFlag_NoInterpolate);
}

bool ui::ObjPlugin::IsNoInterpolate() const
{
	return Flags.Test(ui::ObjPluginFlag_NoInterpolate);
}
