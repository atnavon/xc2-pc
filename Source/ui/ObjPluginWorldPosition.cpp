#include "ObjPluginWorldPosition.h"

#include "Obj.h"
#include "ObjAcc.h"

#include "layer/AccObj.h"
#include "layer/Obj.h"

ui::ObjPluginWorldPosition* ui::ObjPluginWorldPosition::Create(ui::ObjHandle InObjHandle)
{
	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return nullptr;
	}

	mm::Ref<ui::ObjPluginWorldPosition> Plugin;

	Plugin <<= mm::New<ui::ObjPluginWorldPosition>(MM_TAG_ALLOC(ui::Mem_Proc));

	if (not ui::Util::AttachPlugin(InObjHandle, Plugin))
	{
		return nullptr;
	}

	layer::AccObj LayerAcc(ObjAcc.GetObj()->GetLayerObj());

	LayerAcc.SetSpace(layer::Space_World3D);

	Plugin->Initialize(InObjHandle);

	return Plugin;
}

ui::ObjPluginWorldPosition::ObjPluginWorldPosition()
{
}

ui::ObjPluginWorldPosition::~ObjPluginWorldPosition()
{
}

void ui::ObjPluginWorldPosition::Update(ui::ObjAcc InObjAcc)
{
	ui::ObjPluginPosition::Update(InObjAcc);

	InObjAcc.SetWorldMatrix(mm::Mat44::Translation(WorldPosition));
}

void ui::ObjPluginWorldPosition::SetWorldPosition(const mm::Vec3& InPosition)
{
	WorldPosition = InPosition;
}
