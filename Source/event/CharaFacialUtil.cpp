#include "CharaFacialUtil.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_CHR_Bl.h"
#include "gf/GfBdat_CHR_Dr.h"
#include "gf/GfBdat_EVT_assetList.h"
#include "gf/GfBdat_EVT_browtype.h"
#include "gf/GfBdat_EVT_eyetype.h"
#include "gf/GfBdat_EVT_lens.h"
#include "gf/GfBdat_EVT_liptype.h"
#include "gf/GfBdat_RSC_NpcList.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

const char* event::CharaFacialUtil::GetSheetName(GfObj* InGameObj)
{
	GfObjAcc ObjAcc(InGameObj->GetObjHandle());
	uint32 ObjId = ObjAcc.GetId();
	GfObjType ObjType = TransferGroup(ObjId, InGameObj->GetType());
	uint32 AssetId;

	if (ObjType == GfObjType_Npc)
	{
		AssetId = RSC_NpcList_EventAsset(ObjId);
	}
	else if (ObjType == GfObjType_Blade)
	{
		if (CHR_Bl->IsValidRowId(ObjId))
		{
			AssetId = CHR_Bl_EventAsset(ObjId);
		}
		else
		{
			AssetId = EVT_assetList->GetFirstRowId();
		}
	}
	else if (ObjType == GfObjType_Driver)
	{
		AssetId = CHR_Dr_EventAsset(ObjId);
	}
	else
	{
		AssetId = EVT_assetList->GetFirstRowId();
	}

	return EVT_assetList_facialSeat(AssetId);
}

const char* event::CharaFacialUtil::GetBrowStateName(uint32 InBrowId)
{
	return EVT_browtype_stat(InBrowId);
}

const char* event::CharaFacialUtil::GetEyeStateName(uint32 InEyeId)
{
	return EVT_eyetype_stat(InEyeId);
}

const char* event::CharaFacialUtil::GetLipStateName(uint32 InLipId)
{
	return EVT_liptype_stat(InLipId);
}

bool event::CharaFacialUtil::IsLipDisableTalk(uint32 InLipId)
{
	return EVT_liptype_disableTalkLip(InLipId) > 0;
}

bool event::CharaFacialUtil::IsEyeDisableWink(uint32 InEyeId)
{
	return EVT_eyetype_disableWink(InEyeId) > 0;
}

const char* event::CharaFacialUtil::GetLipTalkStateName()
{
	return "S_lip_talk";
}

const char* event::CharaFacialUtil::GetHeadTalkStateName()
{
	return "S_headtalk";
}

void event::CharaFacialUtil::GetLensLimit(GfObj* InGameObj, mm::Vec2& OutTranslateMin, mm::Vec2& OutTranslateMax, mm::Vec2& OutRotateMin, mm::Vec2& OutRotateMax)
{
	OutTranslateMin = mm::Vec2::Zero;
	OutTranslateMax = mm::Vec2::Zero;
	OutRotateMin = mm::Vec2::Zero;
	OutRotateMax = mm::Vec2::Zero;

	GfObjAcc ObjAcc(InGameObj);
	uint32 ObjId = ObjAcc.GetId();
	GfObjType ObjType = TransferGroup(ObjId, InGameObj->GetType());
	uint32 AssetId;

	if (ObjType == GfObjType_Npc)
	{
		if (not RSC_NpcList->IsValidRowId(ObjId))
		{
			return;
		}

		AssetId = RSC_NpcList_EventAsset(ObjId);
	}
	else if (ObjType == GfObjType_Blade)
	{
		if (not CHR_Bl->IsValidRowId(ObjId))
		{
			return;
		}

		AssetId = CHR_Bl_EventAsset(ObjId);
	}
	else if (ObjType == GfObjType_Driver)
	{
		AssetId = CHR_Dr_EventAsset(ObjId);
	}
	else
	{
		return;
	}

	uint32 LensId = EVT_assetList_lensID(AssetId);

	OutTranslateMin.X = EVT_lens_thMin(LensId) / 1000.0f;
	OutTranslateMin.Y = EVT_lens_tvMin(LensId) / 1000.0f;
	OutTranslateMax.X = EVT_lens_thMax(LensId) / 1000.0f;
	OutTranslateMax.Y = EVT_lens_tvMax(LensId) / 1000.0f;
	OutRotateMin.X = mm::Math::DegToRad(EVT_lens_rhMin(LensId));
	OutRotateMin.Y = mm::Math::DegToRad(EVT_lens_rvMin(LensId));
	OutRotateMax.X = mm::Math::DegToRad(EVT_lens_rhMax(LensId));
	OutRotateMax.Y = mm::Math::DegToRad(EVT_lens_rvMax(LensId));
}

GfObjType event::CharaFacialUtil::TransferGroup(uint32 InId, GfObjType InObjType)
{
	switch (InObjType)
	{
		case GfObjType_Npc:
		{
			if (RSC_NpcList->IsValidRowId(InId))
			{
				return InObjType;
			}

			break;
		}
		case GfObjType_Blade:
		{
			if (CHR_Bl->IsValidRowId(InId))
			{
				return InObjType;
			}

			break;
		}
		case GfObjType_Driver:
		{
			if (CHR_Dr->IsValidRowId(InId))
			{
				return InObjType;
			}

			break;
		}
		default:
		{
			return InObjType;
		}
	}

	if (CHR_Dr->IsValidRowId(InId))
	{
		return GfObjType_Driver;
	}

	if (CHR_Bl->IsValidRowId(InId))
	{
		return GfObjType_Blade;
	}

	if (RSC_NpcList->IsValidRowId(InId))
	{
		return GfObjType_Npc;
	}

	return InObjType;
}

bool event::CharaFacialUtil::CheckDriverId(GfObjHandle InGameObjHandle, uint32 InDriverId)
{
	if (GfObj* GameObj = GfObjUtil::GetObj(InGameObjHandle))
	{
		uint32 GameObjId = GfObjAcc(InGameObjHandle).GetId();

		if (TransferGroup(GameObjId, GameObj->GetType()) == GfObjType_Driver)
		{
			return GameObjId == InDriverId;
		}
	}

	return false;
}
