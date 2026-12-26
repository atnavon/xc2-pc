#include "GfDataObjMob.h"

#include "GfDataMob.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "ui/Str.h"

GfDataObjMob::GfDataObjMob(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	GfObjAcc ObjAcc(InObjHandle);

	MobId = ObjAcc.GetId();
}

GfDataObjMob::GfDataObjMob(uint32 InObjId)
{
	MobId = InObjId;
}

bool GfDataObjMob::IsValid() const
{
	return MobId != 0;
}

uint32 GfDataObjMob::GetId() const
{
	return MobId;
}

GfObjType GfDataObjMob::GetType() const
{
	return GfObjType_Mob;
}

ui::Str GfDataObjMob::GetName() const
{
	return GfDataMob::GetName(GetId());
}

const char* GfDataObjMob::GetModelResourceName() const
{
	return GfDataMob::GetModelResourceName(GetId());
}

const char* GfDataObjMob::GetMotionResourceName() const
{
	return GfDataMob::GetMotionResourceName(GetId());
}

bool GfDataObjMob::IsDispInitialExtraPart(uint32 InIndex) const
{
	return GfDataMob::IsExtraPart(GetId(), InIndex);
}

GfFootstepType GfDataObjMob::GetFootstepType() const
{
	return GfDataMob::GetFootstepType(GetId());
}

uint32 GfDataObjMob::GetFootstepEffectId() const
{
	return GfDataMob::GetFootstepEffectId(GetId());
}

uint32 GfDataObjMob::GetMenuOffsetId() const
{
	return GfDataMob::GetMenuOffsetId(GetId());
}
