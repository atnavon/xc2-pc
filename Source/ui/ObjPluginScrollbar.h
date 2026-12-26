#pragma once

#include "ui.h"

#include "ObjPlugin.h"

MM_NAMESPACE(ui)

class ObjPluginScrollbar : public ui::ObjPlugin
{
public:
	MM_RTTI_CHILD(ui::ObjPluginScrollbar, ui::ObjPlugin);

	static ui::ObjPluginScrollbar* Create(ui::ObjHandle InObjHandle, const ui::ListInfoBase* InList, const ui::Name& InBaseObjName);

	ObjPluginScrollbar();
	virtual ~ObjPluginScrollbar() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	virtual bool IsUpdate(ui::ObjAcc InObjAcc) const override;
	void SetScaleEnable(bool bInEnable);

private:
	const ui::ListInfoBase* List;
	ui::ObjHandle BaseObjHandle;
	mm::Vec2i16 DefaultPosition = mm::Vec2i16::Zero;
	mm::Vec2 DefaultScale = mm::Vec2::Zero;
	bool bScale = true;
};

MM_NAMESPACE_END()
