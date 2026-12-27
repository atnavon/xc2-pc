#include "ObjPluginSync.h"

#include "ObjAcc.h"
#include "Util.h"

ui::ObjPluginSync* ui::ObjPluginSync::Create(ui::ObjHandle InObjHandle)
{
	mm::Ref<ui::ObjPluginSync> Plugin;

	Plugin <<= mm::New<ui::ObjPluginSync>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	return Plugin;
}

ui::ObjPluginSync::ObjPluginSync()
{
}

ui::ObjPluginSync::~ObjPluginSync()
{
}

void ui::ObjPluginSync::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjAcc TargetAcc(TargetObjHandle);

	if (TargetAcc)
	{
		if (SyncFlags & ui::ObjSyncFlag_Position)
		{
			InObjAcc.SetPosition(TargetAcc.GetPosition());
			InObjAcc.SetScalePivot(TargetAcc.GetScalePivot());
		}
		else if (SyncFlags & ui::ObjSyncFlag_PositionCenter)
		{
			InObjAcc.SetPositionCenter(TargetAcc.GetPositionCenter());
			InObjAcc.SetScalePivot(TargetAcc.GetScalePivot());
		}

		if (SyncFlags & ui::ObjSyncFlag_Scale)
		{
			InObjAcc.SetScale(TargetAcc.GetScale());
		}

		if (SyncFlags & ui::ObjSyncFlag_Rotation)
		{
			InObjAcc.SetRotation(TargetAcc.GetRotation());
		}

		if (SyncFlags & ui::ObjSyncFlag_Alpha)
		{
			InObjAcc.SetAlpha(TargetAcc.GetAlpha());
		}

		if (SyncFlags & ui::ObjSyncFlag_Disp)
		{
			InObjAcc.SetDisp(TargetAcc.IsDisp());
		}

		if (SyncFlags & ui::ObjSyncFlag_DispRev)
		{
			InObjAcc.SetDisp(not TargetAcc.IsDisp());
		}
	}

	ui::ObjPlugin::Update(InObjAcc);
}

bool ui::ObjPluginSync::IsUpdate(ui::ObjAcc InObjAcc) const
{
	return true;
}

void ui::ObjPluginSync::SetTargetObj(ui::ObjHandle InObjHandle)
{
	TargetObjHandle = InObjHandle;
}

void ui::ObjPluginSync::SetTargetFlags(ui::ObjSyncFlags InFlags)
{
	SyncFlags = InFlags;
}
