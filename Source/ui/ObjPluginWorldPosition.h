#pragma once

#include "ui.h"

#include "ObjPluginPosition.h"

MM_NAMESPACE(ui)

class ObjPluginWorldPosition : public ui::ObjPluginPosition
{
public:
	MM_RTTI_CHILD(ui::ObjPluginWorldPosition, ui::ObjPluginPosition);

	static ui::ObjPluginWorldPosition* Create(ui::ObjHandle InObjHandle);

	ObjPluginWorldPosition();
	virtual ~ObjPluginWorldPosition() override;
	virtual void Update(ui::ObjAcc InObjAcc) override;
	void SetWorldPosition(const mm::Vec3& InPosition);

private:
	mm::Vec3 WorldPosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
