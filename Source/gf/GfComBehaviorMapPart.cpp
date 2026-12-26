#include "GfComBehaviorMapPart.h"

#include "GfFieldParts.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"

GfComBehaviorMapPart::GfComBehaviorMapPart()
{
}

GfComBehaviorMapPart::~GfComBehaviorMapPart()
{
}

void GfComBehaviorMapPart::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (GfFieldPartAnimInfo* PartInfo = GetBoundPartInfo())
	{
		PartInfo->Owner->UpdatePart(*PartInfo, InUpdateInfo);
	}
}

GfFieldPartAnimInfo* GfComBehaviorMapPart::GetBoundPartInfo()
{
	GfObjAcc ObjAcc(GetObjHandle());

	if (not ObjAcc)
	{
		return nullptr;
	}

	if (ObjAcc.IsDestroy())
	{
		return nullptr;
	}

	return mm::Cast<GfFieldPartAnimInfo>(ObjAcc.GetUserData(GfObjUserDataType_MapPart));
}
