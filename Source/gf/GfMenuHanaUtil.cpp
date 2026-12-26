#include "GfMenuHanaUtil.h"

#include "GfDataDriver.h"
#include "GfDataHana.h"
#include "GfGameCondition.h"
#include "GfGameUtilHana.h"
#include "GfItemUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuItemUtil.h"
#include "GfMenuObjUtil.h"
#include "GfSaveData.h"

bool GfMenuHanaUtil::IsOpenCircuit(uint32 InBladeId, uint32 InPartsId, GfHanaResult& OutResult)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			OutResult = GfGameUtilHana::IsOpenArtsEnhanceCircuit(InBladeId, InPartsId - GfMenuHanaPartsId_ArtsEnhance1);
			break;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			OutResult = GfGameUtilHana::IsOpenSkillCircuit(InBladeId, InPartsId - GfMenuHanaPartsId_SkillEx1);
			break;
		default:
			return false;
	}

	return OutResult == GfHanaResult_OK;
}

uint32 GfMenuHanaUtil::GetEquipParts(uint32 InBladeId, uint32 InPartsId)
{
	GfHanaEquipData EquipData;

	GfGameUtilHana::GetEquip(EquipData, InBladeId);

	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			return EquipData.RoleItemId;
		case GfMenuHanaPartsId_Attribute:
			return EquipData.AttributeItemId;
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			return EquipData.SupportArts[InPartsId - GfMenuHanaPartsId_SupportArt1].ItemId;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
			return EquipData.SkillItemIds[InPartsId - GfMenuHanaPartsId_Skill1];
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			return EquipData.ArtsEnhance[InPartsId - GfMenuHanaPartsId_ArtsEnhance1].ItemId;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			return EquipData.SkillExItemIds[InPartsId - GfMenuHanaPartsId_SkillEx1];
		default:
			return 0;
	}
}

bool GfMenuHanaUtil::IsEquipParts(uint32 InBladeId, uint32 InPartsId, uint32 InItemId, GfHanaResult& OutResult)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			OutResult = GfGameUtilHana::IsEnableEquipRoleParts(InBladeId, InItemId);
			break;
		case GfMenuHanaPartsId_Attribute:
			OutResult = GfGameUtilHana::IsEnableEquipAttributeParts(InBladeId, InItemId);
			break;
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			OutResult = GfGameUtilHana::IsEnableEquipSupportArtsParts(InBladeId, InItemId, InPartsId - GfMenuHanaPartsId_SupportArt1);
			break;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
			OutResult = GfGameUtilHana::IsEnableEquipSkillParts(InBladeId, InItemId, InPartsId - GfMenuHanaPartsId_Skill1);
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			OutResult = GfGameUtilHana::IsEnableEquipArtsEnhanceParts(InBladeId, InItemId, InPartsId - GfMenuHanaPartsId_ArtsEnhance1);
			break;
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			OutResult = GfGameUtilHana::IsEnableEquipSkillExParts(InBladeId, InItemId, InPartsId - GfMenuHanaPartsId_SkillEx1);
			break;
		default:
			return false;
	}

	uint32 ItemCount = GfItemUtil::GetBoxItemCount(InItemId);

	if (not ItemCount)
	{
		OutResult = GfHanaResult_NoItem;
	}

	if (GfMenuItemUtil::IsModelChangeItem(InItemId, InBladeId))
	{
		static constexpr uint32 PartsIds[] =
		{
			GfMenuHanaPartsId_Skill1,
			GfMenuHanaPartsId_Skill2,
			GfMenuHanaPartsId_Skill3,
			GfMenuHanaPartsId_SkillEx1,
			GfMenuHanaPartsId_SkillEx2,
			GfMenuHanaPartsId_SkillEx3,
		};

		for (uint32 PartsId : PartsIds)
		{
			if (PartsId != InPartsId)
			{
				uint32 EquipItemId = GetEquipParts(InBladeId, PartsId);

				if (EquipItemId and GfMenuItemUtil::IsModelChangeItem(EquipItemId, InBladeId))
				{
					OutResult = GfHanaResult_ModelChange;
				}
			}
		}
	}

	return ItemCount != 0 and OutResult == GfHanaResult_OK;
}

bool GfMenuHanaUtil::IsMakeParts(uint32 InPartsId, uint32 InItemId, GfHanaResult& OutResult)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			OutResult = GfGameUtilHana::IsExchangeRoleParts(InItemId);
			break;
		case GfMenuHanaPartsId_Attribute:
			OutResult = GfGameUtilHana::IsExchangeAttributeParts(InItemId);
			break;
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			OutResult = GfGameUtilHana::IsExchangeSupportArtsParts(InItemId);
			break;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
			OutResult = GfGameUtilHana::IsExchangeSkillParts(InItemId);
			break;
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			OutResult = GfGameUtilHana::IsExchangeArtsEnhanceParts(InItemId);
			break;
		default:
			return false;
	}

	uint32 ConditionId = GfDataHana::GetItemConditionId(InItemId);

	if (ConditionId and not GfGameCondition::IsCondition(ConditionId))
	{
		OutResult = GfHanaResult_Condition;

		return false;
	}

	return OutResult == GfHanaResult_OK;
}

bool GfMenuHanaUtil::IsCrystalParts(uint32 InPartsId, uint32 InItemId, GfHanaResult& OutResult)
{
	OutResult = GfHanaResult_OK;

	return true;
}

uint32 GfMenuHanaUtil::GetHanaCount()
{
	GfDriverIdList DriverIds;
	GfBladeIdList BladeIds;

	GfDataDriver::GetListPartyAll(DriverIds);

	for (uint32 DriverId : DriverIds)
	{
		GfMenuObjUtil::GetDriverBladeIds(DriverId, BladeIds, false);
	}

	uint32 Count = 0;

	for (uint32 BladeId : BladeIds)
	{
		if (GfDataHana::IsValid(BladeId))
		{
			Count++;
		}
	}

	return Count;
}

uint32 GfMenuHanaUtil::GetSortGroupId(uint32 InPartsId)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			return GfMenuSortGroupId_HanaRole;
		case GfMenuHanaPartsId_Attribute:
			return GfMenuSortGroupId_HanaAttribute;
		case GfMenuHanaPartsId_SupportArt1:
		case GfMenuHanaPartsId_SupportArt2:
		case GfMenuHanaPartsId_SupportArt3:
			return GfMenuSortGroupId_HanaSupportArt;
		case GfMenuHanaPartsId_Skill1:
		case GfMenuHanaPartsId_Skill2:
		case GfMenuHanaPartsId_Skill3:
		case GfMenuHanaPartsId_SkillEx1:
		case GfMenuHanaPartsId_SkillEx2:
		case GfMenuHanaPartsId_SkillEx3:
			return GfMenuSortGroupId_HanaSkill;
		case GfMenuHanaPartsId_ArtsEnhance1:
		case GfMenuHanaPartsId_ArtsEnhance2:
		case GfMenuHanaPartsId_ArtsEnhance3:
			return GfMenuSortGroupId_HanaArtsEnhance;
		default:
			return 0;
	}
}

uint32 GfMenuHanaUtil::GetMakeSortGroupId(uint32 InPartsId)
{
	switch (InPartsId)
	{
		case GfMenuHanaPartsId_Role:
			return GfMenuSortGroupId_HanaMakeRole;
		case GfMenuHanaPartsId_Attribute:
			return GfMenuSortGroupId_HanaMakeAttribute;
		case GfMenuHanaPartsId_SupportArt1:
			return GfMenuSortGroupId_HanaMakeSupportArt;
		case GfMenuHanaPartsId_Skill1:
			return GfMenuSortGroupId_HanaMakeSkill;
		case GfMenuHanaPartsId_ArtsEnhance1:
			return GfMenuSortGroupId_HanaMakeArtsEnhance;
		default:
			return 0;
	}
}

bool GfMenuHanaUtil::IsHanaItemType(GfItemType InItemType)
{
	return mm::Math::IsWithin(InItemType, GfItemType_HanaRole, GfItemType_HanaSkill);
}
