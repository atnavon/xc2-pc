#include "GfDataNpc.h"

#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfBdat_MSG_fld_npcname.h"
#include "GfBdat_RSC_NpcList.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

bool GfDataNpc::IsValidId(uint32 InNpcId)
{
	return mm::Math::IsWithin(InNpcId, GfNpcId_START, GfNpcId_END);
}

const bdat::Sheet* GfDataNpc::GetResourceSheet(uint32 InNpcId)
{
	if (CHR_Dr->IsValidRowId(InNpcId))
	{
		return CHR_Dr;
	}

	if (CHR_Bl->IsValidRowId(InNpcId))
	{
		return CHR_Bl;
	}

	if (RSC_NpcList->IsValidRowId(InNpcId))
	{
		return RSC_NpcList;
	}

	return 0;
}

ui::Str GfDataNpc::GetName(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return ui::Str(fld_npcname, RSC_NpcList_Name(InNpcId));
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetName(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetName(InNpcId);
	}

	return ui::Str();
}

const char* GfDataNpc::GetModelResourceName(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_Model(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetModelResourceName(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetModelResourceName(InNpcId);
	}

	return nullptr;
}

const char* GfDataNpc::GetMotionResourceName(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_Motion(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetMotionResourceName(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetMotionResourceName(InNpcId);
	}

	return nullptr;
}

const char* GfDataNpc::GetAddMotionResourceName(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		if (const char* AddMotionResourceName = mm::String::NullIfEmpty(RSC_NpcList_AddMotion(InNpcId)))
		{
			return AddMotionResourceName;
		}
	}

	return nullptr;
}

const char* GfDataNpc::GetEffectResourceName(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		if (const char* EffectResourceName = mm::String::NullIfEmpty(RSC_NpcList_Comp_Eff(InNpcId)))
		{
			return EffectResourceName;
		}
	}

	return nullptr;
}

GfRace GfDataNpc::GetRace(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return (GfRace)RSC_NpcList_Race(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetRace(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetRace(InNpcId);
	}

	return GfRace_None;
}

GfGender GfDataNpc::GetGender(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return (GfGender)RSC_NpcList_Gender(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetGender(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetGender(InNpcId);
	}

	return GfGender_None;
}

float GfDataNpc::GetScale(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_Scale(InNpcId) / 100.0f;
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetScale(InNpcId);
	}

	return 1.0f;
}

uint32 GfDataNpc::GetRoots(uint32 InNpcId)
{
	return RSC_NpcList_Roots(InNpcId);
}

GfEyeRotationType GfDataNpc::GetEyeRotationType(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return GfEyeRotationType_None;
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetEyeRotationType(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetEyeRotationType(InNpcId);
	}

	return GfEyeRotationType_None;
}

uint32 GfDataNpc::GetCollisionId(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_CollisionId(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetCollisionId(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetCollisionId(InNpcId);
	}

	return 0;
}

GfFootstepType GfDataNpc::GetFootstepType(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return (GfFootstepType)RSC_NpcList_FootStep(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetFootstepType(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetFootstepType(InNpcId);
	}

	return GfFootstepType_None;
}

uint32 GfDataNpc::GetFootstepEffectId(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_FootStepEffect(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetFootstepEffectId(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetFootstepEffectId(InNpcId);
	}

	return 0;
}

uint32 GfDataNpc::GetMenuOffsetId(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_OffsetID(InNpcId);
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return GfDataDriver::GetMenuOffsetId(InNpcId);
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::GetMenuOffsetId(InNpcId);
	}

	return 0;
}

bool GfDataNpc::IsExtraPart(uint32 InNpcId, uint32 InIndex)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_ExtraParts(InNpcId, InIndex) != 0;
	}
	else if (GfDataDriver::IsValidId(InNpcId))
	{
		return true;
	}
	else if (GfDataBlade::IsValidId(InNpcId))
	{
		return GfDataBlade::IsExtraPart(InNpcId, InIndex);
	}

	return false;
}

bool GfDataNpc::IsNeedEventResource(uint32 InNpcId)
{
	return not mm::String::IsNullOrEmpty(GetAddMotionResourceName(InNpcId));
}

bool GfDataNpc::IsEventRetarget(uint32 InNpcId)
{
	if (IsValidId(InNpcId))
	{
		return RSC_NpcList_EvtRetarget(InNpcId) != 0;
	}

	return false;
}
