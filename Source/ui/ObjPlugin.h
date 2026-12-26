#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"
#include "mm/RTTI.h"

MM_NAMESPACE(ui)

enum ObjPluginFlag : uint8
{
	ObjPluginFlag_Update,
	ObjPluginFlag_NoInterpolate,
	ObjPluginFlag_COUNT,
};

MM_ENUM_BITMAP(ObjPluginFlag, ObjPluginFlags);

class ObjPlugin : public mm::RefObj
{
public:
	MM_RTTI(ui::ObjPlugin);

	ObjPlugin();
	virtual ~ObjPlugin() override;
	virtual void Reload(ui::ObjAcc InObjAcc);
	virtual void Update(ui::ObjAcc InObjAcc);
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const;
	void SetUpdate();
	void SetNoInterpolate();
	bool IsNoInterpolate() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(ui::ObjPlugin);
	ui::ObjPluginFlags Flags;
};

MM_NAMESPACE_END()
