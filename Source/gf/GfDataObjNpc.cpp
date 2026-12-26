#include "GfDataObjNpc.h"

#include "GfDataNpc.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "ui/Str.h"

GfDataObjNpc::GfDataObjNpc(GfObjHandle InObjHandle)
{
	ObjHandle = InObjHandle;

	GfObjAcc ObjAcc(InObjHandle);

	NpcId = ObjAcc.GetId();
}

GfDataObjNpc::GfDataObjNpc(uint32 InObjId)
{
	NpcId = InObjId;
}

bool GfDataObjNpc::IsValid() const
{
	return NpcId != 0;
}

uint32 GfDataObjNpc::GetId() const
{
	return NpcId;
}

GfObjType GfDataObjNpc::GetType() const
{
	return GfObjType_Npc;
}

GfGender GfDataObjNpc::GetGender() const
{
	return GfDataNpc::GetGender(NpcId);
}

ui::Str GfDataObjNpc::GetName() const
{
	return GfDataNpc::GetName(NpcId);
}

const char* GfDataObjNpc::GetModelResourceName() const
{
	return GfDataNpc::GetModelResourceName(NpcId);
}

const char* GfDataObjNpc::GetMotionResourceName() const
{
	return GfDataNpc::GetMotionResourceName(NpcId);
}

bool GfDataObjNpc::IsDispInitialExtraPart(uint32 InIndex) const
{
	return GfDataNpc::IsExtraPart(NpcId, InIndex);
}

GfEyeRotationType GfDataObjNpc::GetEyeRotationType() const
{
	return GfDataNpc::GetEyeRotationType(NpcId);
}

GfFootstepType GfDataObjNpc::GetFootstepType() const
{
	return GfDataNpc::GetFootstepType(NpcId);
}

uint32 GfDataObjNpc::GetFootstepEffectId() const
{
	return GfDataNpc::GetFootstepEffectId(NpcId);
}

uint32 GfDataObjNpc::GetMenuOffsetId() const
{
	return GfDataNpc::GetMenuOffsetId(NpcId);
}
