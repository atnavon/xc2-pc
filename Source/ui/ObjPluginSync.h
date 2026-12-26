#pragma once

#include "ui.h"

#include "ObjPlugin.h"

MM_NAMESPACE(ui)

enum ObjSyncFlags : uint8
{
	ObjSyncFlag_None = 0x0,
	ObjSyncFlag_Position = 0x1,
	ObjSyncFlag_PositionCenter = 0x2,
	ObjSyncFlag_Scale = 0x4,
	ObjSyncFlag_Rotation = 0x8,
	ObjSyncFlag_Alpha = 0x10,
	ObjSyncFlag_Disp = 0x20,
	ObjSyncFlag_DispRev = 0x40,
	ObjSyncFlag_All = ObjSyncFlag_Position | ObjSyncFlag_Scale | ObjSyncFlag_Rotation | ObjSyncFlag_Alpha | ObjSyncFlag_Disp,
	ObjSyncFlag_AllCenter = ObjSyncFlag_PositionCenter | ObjSyncFlag_Scale | ObjSyncFlag_Rotation | ObjSyncFlag_Alpha | ObjSyncFlag_Disp,
};

class ObjPluginSync : public ui::ObjPlugin
{
public:
	MM_RTTI_CHILD(ui::ObjPluginSync, ui::ObjPlugin);

	static ui::ObjPluginSync* Create(ui::ObjHandle InObjHandle);

	ObjPluginSync();
	virtual ~ObjPluginSync() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetTargetObj(ui::ObjHandle InObjHandle);
	void SetTargetFlags(ui::ObjSyncFlags InFlags);

private:
	ui::ObjHandle TargetObjHandle;
	ui::ObjSyncFlags SyncFlags = ui::ObjSyncFlag_None;
};

MM_NAMESPACE_END()
