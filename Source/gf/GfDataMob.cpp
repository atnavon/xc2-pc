#include "GfDataMob.h"

#include "GfBdat_RSC_MobList.h"

#include "mm/Path.h"

#include "ui/Str.h"

ui::Str GfDataMob::GetName(uint32 InMobId)
{
	return ui::Str(mm::Path::FindFileName(RSC_MobList_Model(InMobId)), false);
}

const char* GfDataMob::GetModelResourceName(uint32 InMobId)
{
	return RSC_MobList_Model(InMobId);
}

const char* GfDataMob::GetMotionResourceName(uint32 InMobId)
{
	return RSC_MobList_Motion(InMobId);
}

const char* GfDataMob::GetAddMotionResourceName(uint32 InMobId)
{
	if (const char* AddMotionResourceName = mm::String::NullIfEmpty(RSC_MobList_AddMotion(InMobId)))
	{
		return AddMotionResourceName;
	}

	return nullptr;
}

const char* GfDataMob::GetEffectResourceName(uint32 InMobId)
{
	if (const char* EffectResourceName = mm::String::NullIfEmpty(RSC_MobList_Comp_Eff(InMobId)))
	{
		return EffectResourceName;
	}

	return nullptr;
}

GfRace GfDataMob::GetRace(uint32 InMobId)
{
	return (GfRace)RSC_MobList_Race(InMobId);
}

GfFootstepType GfDataMob::GetFootstepType(uint32 InMobId)
{
	return (GfFootstepType)RSC_MobList_FootStep(InMobId);
}

uint32 GfDataMob::GetFootstepEffectId(uint32 InMobId)
{
	return RSC_MobList_FootStepEffect(InMobId);
}

uint32 GfDataMob::GetMenuOffsetId(uint32 InMobId)
{
	return RSC_MobList_OffsetID(InMobId);
}

bool GfDataMob::IsExtraPart(uint32 InMobId, uint32 InIndex)
{
	return RSC_MobList_ExtraParts(InMobId, InIndex) != 0;
}
