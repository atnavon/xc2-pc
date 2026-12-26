#include "GfBladeCreate.h"

#include "GfBdat_BLD_BladeModelList.h"
#include "GfBdat_BLD_CommonList.h"
#include "GfBdat_BLD_CreateConfig.h"
#include "GfBdat_BLD_Idea.h"
#include "GfBdat_BLD_NameList.h"
#include "GfBdat_BLD_RareList.h"
#include "GfBdat_BTL_Arts_Bl.h"
#include "GfBdat_BTL_Arts_BlSp.h"
#include "GfBdat_BTL_Bl_KizunaLinkSet.h"
#include "GfBdat_BTL_Bl_Personality.h"
#include "GfBdat_BTL_CmnBl_Armor.h"
#include "GfBdat_BTL_CmnBl_Capacity.h"
#include "GfBdat_BTL_CmnBl_NewBlArts.h"
#include "GfBdat_BTL_CmnBl_Power.h"
#include "GfBdat_BTL_CmnBl_StatusType.h"
#include "GfBdat_BTL_Skill_Bl.h"
#include "GfBdat_FLD_AchievementSet.h"
#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_ITM_BoosterList.h"
#include "GfBdat_ITM_CrystalList.h"
#include "GfBdat_ITM_PcWpnType.h"
#include "GfBdat_MSG_bld_bladename.h"
#include "GfDataBlade.h"
#include "GfDataBladeCreate.h"
#include "GfDataDriver.h"
#include "GfDataIdea.h"
#include "GfDataItem.h"
#include "GfDataObjAcc.h"
#include "GfDataUtil.h"
#include "GfGameCondition.h"
#include "GfGameUtil.h"
#include "GfObjCommon.h"
#include "GfSmallComAchievement.h"

#include "bdat/Sheet.h"

#include "mm/InlineBitmap.h"

static void SetupAchievementSet(GfBladeAchievementData& InOutColumnData, uint32 InCategory, uint32 InLevelMax)
{
	mm::InlineVector<uint16, 64> AchievementSetPool;

	for (uint32 IterAchievementSetId : FLD_AchievementSet)
	{
		if (FLD_AchievementSet_Category(IterAchievementSetId) == InCategory
			and FLD_AchievementSet_AbilityLevel(IterAchievementSetId) == InLevelMax)
		{
			AchievementSetPool.Add(IterAchievementSetId);

			if (AchievementSetPool.IsFull())
			{
				break;
			}
		}
	}

	InOutColumnData.SetId = AchievementSetPool.Rand();
}

static bool IsRareListEnable(uint32 InRareListId)
{
	uint32 BladeId = BLD_RareList_Blade(InRareListId);

	if (BladeId == GfBladeId_T_Elos)
	{
		return true;
	}
	else if (GfDataBlade::IsIraBlade(BladeId))
	{
		return GfGameUtil::IsEnableIraBlade();
	}
	else
	{
		uint32 ConditionId = BLD_RareList_Condition(InRareListId);

		return not ConditionId or GfGameCondition::IsCondition(ConditionId);
	}
}

GfBladeCreate::GfBladeCreate(uint32 InDriverId, uint32 InCoreCrystalItemId)
{
	DriverId = InDriverId;
	CoreCrystalItemId = InCoreCrystalItemId;
}

GfBladeCreate::~GfBladeCreate()
{
}

void GfBladeCreate::AddBooster(uint32 InItemId, uint32 InCount)
{
	BoosterItemId = InItemId;
	BoosterCount = InCount;
}

static uint32 FixBladeId(uint32 InBladeId)
{
	if (InBladeId == GfBladeId_Kubira and GfDataBlade::IsAttachedParty(GfBladeId_Kubira_Powered))
	{
		InBladeId = GfBladeId_Kubira_Powered;
	}

	return InBladeId;
}

void GfBladeCreate::CreateBlade(GfBladeData& OutBladeData)
{
	if (uint32 ForcedBladeId = ITM_CrystalList_BladeID(CoreCrystalItemId))
	{
		GenRareBlade(OutBladeData, FixBladeId(ForcedBladeId));
	}
	else
	{
		GfDataBladeCreate::AddAssurePoint(ITM_CrystalList_AssureP(CoreCrystalItemId));

		const GfDriverIdeagramData& DriverIdeagramData = GfDataDriver::GetIdeagramData(DriverId);
		mm::InlineVector<GfIdea, GfIdea_COUNT> IdeaPool;

		if (BoosterItemId)
		{
			IdeaPool.Add((GfIdea)ITM_BoosterList_Category(BoosterItemId));
		}
		else
		{
			uint32 IdeaLevelMax = 0;

			for (uint32 i = 0; i < GfIdea_COUNT; ++i)
			{
				IdeaLevelMax = mm::Math::Max(IdeaLevelMax, GfDataIdea::GetLevel(DriverIdeagramData, (GfIdea)i));
			}

			for (uint32 i = 0; i < GfIdea_COUNT; ++i)
			{
				if (GfDataIdea::GetLevel(DriverIdeagramData, (GfIdea)i) == IdeaLevelMax)
				{
					IdeaPool.Add((GfIdea)i);
				}
			}
		}

		Idea = IdeaPool.Rand();

		uint32 GenRareListId = 0;

		if (ITM_CrystalList_RareTableProb(CoreCrystalItemId) > mm::ThreadRand::IntExc(100))
		{
			uint32 AppearType = GfDataBladeCreate::GetAppearType() - 1;
			uint32 IdeaLevel = GfDataIdea::GetLevel(DriverIdeagramData, Idea) + BoosterCount;
			mm::InlineVector<uint16, 64> MissingRareListIds;

			for (uint32 IterRareListId : BLD_RareList)
			{
				if (uint32 BladeId = BLD_RareList_Blade(IterRareListId))
				{
					if (GfDataBlade::IsActivateUnuse(BladeId)
						and not GfDataBlade::IsUnselect(BladeId)
						and GfGameUtil::IsEnableBladeDlc(BladeId))
					{
						if (IsRareListEnable(IterRareListId))
						{
							BladeId = FixBladeId(BladeId);

							if (GfDataBlade::IsActivateUnuse(BladeId)
								and not GfDataBlade::IsUnselect(BladeId)
								and (not GfDataBlade::IsAttachedParty(BladeId) or GfDataBlade::IsReleasedRareBlade(BladeId)))
							{
								MissingRareListIds.Add(IterRareListId);
							}
						}
					}
				}
			}

			GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
			mm::InlineVector<uint16, 64> RareListPool;

			for (uint16 RareListId : MissingRareListIds)
			{
				float Prob = BLD_RareList_Prob(RareListId, AppearType);

				Prob *= ITM_CrystalList_RareBladeRev(CoreCrystalItemId) / 100.0f;
				Prob *= mm::Math::Max(((mm::Math::Sqrt(DriverDataAcc.GetLuck()) / 100.0f) * 1.3f) + 0.95f, 1.0f);

				if (GfDataBlade::IsMatchIdeaAttribute(BLD_RareList_Blade(RareListId), Idea))
				{
					Prob *= BLD_Idea_ProbRev(IdeaLevel) / 100.0f;
				}

				if (Prob > mm::ThreadRand::Float(100.0f))
				{
					RareListPool.Add(RareListId);
				}
			}

			if (RareListPool.GetSize() > 1)
			{
				mm::InlineVector<uint16, 64> AttributeMatchPool;

				for (uint16 RareListId : RareListPool)
				{
					uint32 BladeId = FixBladeId(BLD_RareList_Blade(RareListId));

					if (GfDataBlade::IsMatchIdeaAttribute(BladeId, Idea))
					{
						AttributeMatchPool.Add(RareListId);
					}
				}

				if (not AttributeMatchPool.IsEmpty())
				{
					RareListPool = AttributeMatchPool;
				}
			}

			if (RareListPool.GetSize() > 1)
			{
				mm::InlineVector<uint16, 64> LowestProbabilityPool;
				float ProbMin = 100.0f;

				for (uint16 RareListId : RareListPool)
				{
					ProbMin = mm::Math::Min(ProbMin, BLD_RareList_Prob(RareListId, AppearType));
				}

				for (uint16 RareListId : RareListPool)
				{
					if (BLD_RareList_Prob(RareListId, AppearType) <= ProbMin)
					{
						LowestProbabilityPool.Add(RareListId);
					}
				}

				if (not LowestProbabilityPool.IsEmpty())
				{
					RareListPool = LowestProbabilityPool;
				}
			}

			if (not RareListPool.IsEmpty())
			{
				GfDataBladeCreate::ResetAssurePoint();

				GenRareListId = RareListPool.Rand();
			}
		}

		if (not GenRareListId)
		{
			uint32 AppearType = GfDataBladeCreate::GetAppearType() - 1;
			uint32 AssurePoint = GfDataBladeCreate::GetAssurePoint();
			uint32 AssureCount = GfDataBladeCreate::GetAssureCount();
			uint32 AssureBase = BLD_CreateConfig_Value(GfBladeCreateConfigId_AssureBase);
			uint32 AssureMul = BLD_CreateConfig_Value(GfBladeCreateConfigId_AssureMul);

			GfBladeIdList AssurePool;

			for (uint32 IterRareListId : BLD_RareList)
			{
				if (uint32 BladeId = FixBladeId(BLD_RareList_Blade(IterRareListId)))
				{
					if (GfDataBlade::IsActivateUnuse(BladeId))
					{
						if (IsRareListEnable(IterRareListId))
						{
							if (not GfDataBlade::IsAttachedParty(BladeId))
							{
								if (BLD_RareList_Assure(IterRareListId, AppearType))
								{
									AssurePool.Add(IterRareListId);
								}
							}
						}
					}
				}
			}

			if (not AssurePool.IsEmpty() and AssurePoint >= AssureBase + AssureCount * AssureMul)
			{
				GfDataBladeCreate::ResetAssurePoint();
				GfDataBladeCreate::AddAssureCount();

				GenRareListId = AssurePool[mm::Algo::BallotFloat(0, AssurePool.GetSize() - 1, [&](uint32 InIndex) -> float
				{
					return BLD_RareList_Prob(AssurePool[InIndex], AppearType);
				})];
			}
		}

		if (GenRareListId)
		{
			GenRareBlade(OutBladeData, FixBladeId(BLD_RareList_Blade(GenRareListId)));
		}
		else
		{
			GenCommonBlade(OutBladeData);
		}

		GfBladeIdList MissPool;
		GfBladeIdList MissPoolCandidates;

		for (uint32 IterRareListId : BLD_RareList)
		{
			if (uint32 BladeId = FixBladeId(BLD_RareList_Blade(IterRareListId)))
			{
				if (GfDataBlade::IsMatchIdeaAttribute(BladeId, Idea) and GfDataBlade::GetAttribute(BladeId) != GfAttribute_Light)
				{
					if (IsRareListEnable(IterRareListId))
					{
						if (GfDataBlade::IsActivateUnuse(BladeId) and not GfDataBlade::IsUnselect(BladeId))
						{
							MissPoolCandidates.Add(BladeId);
						}
					}
				}
			}
		}

		if (not MissPoolCandidates.IsEmpty())
		{
			MissPool.Add(MissPoolCandidates.Rand());
			MissPoolCandidates.Clear();
		}

		for (uint32 IterRareListId : BLD_RareList)
		{
			if (uint32 BladeId = FixBladeId(BLD_RareList_Blade(IterRareListId)))
			{
				if (not GfDataBlade::IsMatchIdeaAttribute(BladeId, Idea) and GfDataBlade::GetAttribute(BladeId) != GfAttribute_Light)
				{
					if (IsRareListEnable(IterRareListId))
					{
						if (GfDataBlade::IsActivateUnuse(BladeId) and not GfDataBlade::IsAttachedParty(BladeId))
						{
							MissPoolCandidates.Add(BladeId);
						}
					}
				}
			}
		}

		if (not MissPoolCandidates.IsEmpty())
		{
			MissPool.Add(MissPoolCandidates.Rand());
		}

		mm::Str16 MissCommonBladeModel;
		uint32 MissCommonBladeCount = 0;

		while (MissCommonBladeCount < 2)
		{
			GfBladeCreate MissBladeCreate(DriverId, GfCoreCrystalItemId_Common);

			MissBladeCreate.bMissBlade = true;

			GfBladeData MissBladeData;

			MissBladeCreate.GenCommonBlade(MissBladeData);

			if (MissCommonBladeModel.IsEmpty())
			{
				MissCommonBladeModel = MissBladeData.ModelResource;
			}
			else if (MissCommonBladeModel.Equals(MissBladeData.ModelResource))
			{
				continue;
			}

			uint32 MissBladeId = GfDataBlade::GetUICommonBladeIdStart() + MissCommonBladeCount;

			GfDataBlade::SetUICommonBlade(MissBladeData, MissBladeId);

			MissPool.Add(MissBladeId);

			MissCommonBladeCount++;
		}

		while (not MissBladeIds.IsFull() and not MissPool.IsEmpty())
		{
			uint32 Index = mm::ThreadRand::IntExc(MissPool.GetSize());

			MissBladeIds.Add(MissPool[Index]);

			MissPool.RemoveAt(Index);
		}
	}

	GfSmallComAchievement::CreateBladeCreate();
}

void GfBladeCreate::GenCommonBlade(GfBladeData& OutBladeData)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
	uint32 DriverLevel = DriverDataAcc.GetLevel();
	uint32 DriverIdeaLevel = GfDataDriver::GetIdeagramData(DriverId).Ideas[Idea].Level;
	uint32 CapacityId = 1;

	if (not bMissBlade)
	{
		for (uint32 IterPowerId : BTL_CmnBl_Power)
		{
			if (mm::Math::IsWithin(DriverLevel, BTL_CmnBl_Power_MinLv(IterPowerId), BTL_CmnBl_Power_MaxLv(IterPowerId)))
			{
				uint32 PowerLevel = mm::Algo::BallotInt(1, BTL_CmnBl_Power_Pow_COUNT, 1000, [&](uint32 InIndex)
				{
					return BTL_CmnBl_Power_Pow(IterPowerId, InIndex - 1);
				});

				CapacityId = ITM_CrystalList_CommonPow(CoreCrystalItemId) + PowerLevel + ((DriverIdeaLevel + BoosterCount) / 5);
				CapacityId = mm::Math::Clamp(CapacityId, BTL_CmnBl_Capacity->GetFirstRowId(), BTL_CmnBl_Capacity->GetLastRowId());

				break;
			}
		}
	}

	uint32 WeaponTypeId = 0;
	GfAttribute Attribute = GfAttribute_None;
	uint32 CommonListId = ITM_CrystalList_CommonID(CoreCrystalItemId);

	if (CommonListId)
	{
		WeaponTypeId = ITM_CrystalList_CommonWpn(CoreCrystalItemId);
		Attribute = (GfAttribute)ITM_CrystalList_CommonAtr(CoreCrystalItemId);

		if (not WeaponTypeId)
		{
			WeaponTypeId = mm::ThreadRand::Int(GfWeaponTypeId_Axe, GfWeaponTypeId_KnuckleClaws);
		}

		if (not Attribute)
		{
			Attribute = (GfAttribute)mm::ThreadRand::Int(GfAttribute_Fire, GfAttribute_Dark);
		}
	}
	else
	{
		CommonListId = mm::Algo::BallotInt(BLD_CommonList->GetFirstRowId(), BLD_CommonList->GetLastRowId(), [&](uint32 InId) -> uint32
		{
			if (mm::Math::IsWithin(DriverIdeaLevel, BLD_CommonList_IdeaMin(InId), BLD_CommonList_IdeaMax(InId)))
			{
				return BLD_CommonList_Ratio(InId);
			}
			else
			{
				return 0;
			}
		});

		if (CommonListId == NO_INDEX)
		{
			CommonListId = mm::ThreadRand::Int(BLD_CommonList->GetFirstRowId(), BLD_CommonList->GetLastRowId());
		}

		float AttributeDefaultRatio = BLD_CreateConfig_Value(GfBladeCreateConfigId_AttributeDefaultRatio);
		float AttributeRatios[GfAttribute_COUNT] = {};

		for (uint32 i = 0; i < GfAttribute_COUNT; ++i)
		{
			AttributeRatios[i] = 50.0f - AttributeDefaultRatio;
		}

		if (GfAttribute IdeaAttribute1 = GfDataIdea::GetIdeaAttribute1(Idea))
		{
			AttributeRatios[IdeaAttribute1] = AttributeDefaultRatio;
		}

		if (GfAttribute IdeaAttribute2 = GfDataIdea::GetIdeaAttribute2(Idea))
		{
			AttributeRatios[IdeaAttribute2] = AttributeDefaultRatio;
		}

		AttributeRatios[GfAttribute_None] = 0.0f;
		AttributeRatios[GfAttribute_Light] = 0.0f;

		Attribute = (GfAttribute)mm::Algo::BallotFloat(AttributeRatios);

		static constexpr uint32 WeaponTypePool[] =
		{
			GfWeaponTypeId_TwinRings,
			GfWeaponTypeId_Axe,
			GfWeaponTypeId_Lance,
			GfWeaponTypeId_EtherCannon,
			GfWeaponTypeId_Hammer,
			GfWeaponTypeId_Katana,
			GfWeaponTypeId_Ball,
			GfWeaponTypeId_KnuckleClaws,
		};

		WeaponTypeId = mm::Algo::Rand(WeaponTypePool);
	}

	GfRace Race;
	GfGender Gender;

	static constexpr GfGender GenderPool[] =
	{
		GfGender_Male,
		GfGender_Female,
	};

	if (WeaponTypeId == GfWeaponTypeId_TwinRings)
	{
		Race = GfRace_Animal;
		Gender = GfGender_Male;
	}
	else
	{
		Race = GfRace_Human;
		Gender = mm::Algo::Rand(GenderPool);
	}

	uint32 ModelListId = mm::Algo::BallotInt(BLD_BladeModelList->GetFirstRowId(), BLD_BladeModelList->GetLastRowId(), [&](uint32 InId)
	{
		if (BLD_BladeModelList_QuestRace(InId) == Race and BLD_BladeModelList_Gender(InId) == Gender)
		{
			if (mm::Math::IsWithin(DriverIdeaLevel, BLD_BladeModelList_IdeaMin(InId), BLD_BladeModelList_IdeaMax(InId)))
			{
				return BLD_BladeModelList_Model1(InId) + BLD_BladeModelList_Model2(InId);
			}
		}

		return 0;
	});

	bool bModel2 = false;

	if (Race == GfRace_Human and Gender == GfGender_Male)
	{
		uint8 Model1Ratio = BLD_BladeModelList_Model1(ModelListId);
		uint8 Model2Ratio = BLD_BladeModelList_Model2(ModelListId);

		bModel2 = Model2Ratio > mm::ThreadRand::IntExc(Model1Ratio + Model2Ratio);
	}

	uint32 CommonBladeId;
	uint32 CommonType;

	if (WeaponTypeId == GfWeaponTypeId_TwinRings)
	{
		CommonBladeId = GfBladeId_Common_Animal_TwinRings;
		CommonType = 4;
	}
	else if (Gender == GfGender_Female)
	{
		CommonBladeId = GfBladeId_Common_Female_Axe + (WeaponTypeId - GfWeaponTypeId_Axe);
		CommonType = 2;
	}
	else if (bModel2)
	{
		CommonBladeId = GfBladeId_Common_Male2_Axe + (WeaponTypeId - GfWeaponTypeId_Axe);
		CommonType = 3;
	}
	else
	{
		CommonBladeId = GfBladeId_Common_Male_Axe + (WeaponTypeId - GfWeaponTypeId_Axe);
		CommonType = 1;
	}

	GfDataBlade::SetupBladeData(OutBladeData, CommonBladeId, false);

	OutBladeData.CreatorDriverId = DriverId;
	OutBladeData.Attribute = Attribute;

	uint32 ExtraPartIndex = mm::Algo::BallotInt(0, GF_BLADE_EXTRA_PART_MAX - 1, [&](uint32 InIndex)
	{
		return BLD_BladeModelList_Parts(ModelListId, InIndex);
	});

	if (ExtraPartIndex != NO_INDEX)
	{
		OutBladeData.bExtraParts[ExtraPartIndex] = true;
	}

	if (bMissBlade)
	{
		return;
	}

	mm::InlineVector<uint16, 1024> NameIdPool;
	mm::InlineBitmap<1024> UsedNameBitmap;

	for (uint32 i = GfDataBlade::GetPartyCommonBladeIdStart(); i < GfDataBlade::GetPartyCommonBladeIdEnd(); ++i)
	{
		if (not GfDataBlade::IsActivateUnuse(i))
		{
			UsedNameBitmap.Set(GfDataBlade::GetNameListId(i));
		}
	}

	for (uint32 IterNameListId : BLD_NameList)
	{
		if (BLD_NameList_Gender(IterNameListId) == Gender and mm::Bit::Test(BLD_NameList_Race(IterNameListId), Race))
		{
			uint32 NameListId = BLD_NameList_Category(IterNameListId);

			if (not UsedNameBitmap.Test(NameListId))
			{
				NameIdPool.Add(NameListId);
			}
		}
	}

	if (NameIdPool.IsEmpty())
	{
		NameIdPool.Add(mm::ThreadRand::Int(BLD_NameList->GetFirstRowId(), BLD_NameList->GetLastRowId()));
	}

	OutBladeData.NameId = 0;
	OutBladeData.CommonNameId = NameIdPool.Rand();
	OutBladeData.Name = bld_bladename_name(OutBladeData.CommonNameId);

	uint32 VoiceId;

	if (mm::String::Contains(OutBladeData.ModelResource, "bl200101"))
	{
		VoiceId = mm::ThreadRand::Int(61, 72);
	}
	else if (mm::String::Contains(OutBladeData.ModelResource, "bl200201"))
	{
		VoiceId = mm::ThreadRand::Int(73, 84);
	}
	else if (mm::String::Contains(OutBladeData.ModelResource, "bl200301"))
	{
		VoiceId = mm::ThreadRand::Int(85, 88);
	}
	else if (mm::String::Contains(OutBladeData.ModelResource, "bl200401"))
	{
		VoiceId = mm::ThreadRand::Int(89, 92);
	}
	else
	{
		VoiceId = 61;
	}

	OutBladeData.VoiceResource = mm::Str16::Format("%d", VoiceId);

	static constexpr uint32 TalkEventIdTable[] =
	{
		41525, 41525, 41526, 41527, 41528, 41528, 41529, 41529,
		41530, 41530, 41531, 41531, 41532, 41532, 41533, 41533,
		41534, 41534, 41535, 41535, 41536, 41536, 41537, 41537,
		41538, 41538, 41539, 41539, 41540, 41540, 41541, 41542,
	};

	OutBladeData.TalkEventId = TalkEventIdTable[VoiceId - 61];

	for (uint32 IterPersonalityId : BTL_Bl_Personality)
	{
		if (BTL_Bl_Personality_common(IterPersonalityId))
		{
			if (BTL_Bl_Personality_VoiceID(IterPersonalityId) == VoiceId)
			{
				OutBladeData.Personality = IterPersonalityId;

				break;
			}
		}
	}

	for (uint32 IterKizunaLinkSetId : BTL_Bl_KizunaLinkSet)
	{
		if (BTL_Bl_KizunaLinkSet_VoiceID(IterKizunaLinkSetId) == VoiceId)
		{
			OutBladeData.KizunaLinkSetId = IterKizunaLinkSetId;

			break;
		}
	}

	OutBladeData.OrbSlotCount = mm::Algo::BallotInt(0, BTL_CmnBl_Capacity_OrbNumProb_COUNT - 1, 100, [&](uint32 InIndex)
	{
		return BTL_CmnBl_Capacity_OrbNumProb(CapacityId, InIndex);
	});

	uint32 StatusType = 0;

	for (uint32 IterStatusTypeId : BTL_CmnBl_StatusType)
	{
		if (BTL_CmnBl_StatusType_WpnType(IterStatusTypeId) == WeaponTypeId)
		{
			StatusType = mm::Algo::BallotInt(0, BTL_CmnBl_StatusType_Status_COUNT - 1, 100, [&](uint32 InIndex)
			{
				return BTL_CmnBl_StatusType_Status(IterStatusTypeId, InIndex);
			});

			break;
		}
	}

	uint32 StatusRev = BTL_CmnBl_Capacity_StatusRevCon(CapacityId) + mm::ThreadRand::IntExc(BTL_CmnBl_Capacity_StatusRevRand(CapacityId));

	OutBladeData.HpMaxRev = 0;
	OutBladeData.StrengthRev = 0;
	OutBladeData.EtherRev = 0;
	OutBladeData.DexterityRev = 0;
	OutBladeData.AgilityRev = 0;
	OutBladeData.LuckRev = 0;

	switch (StatusType)
	{
		case 1:
			OutBladeData.HpMaxRev = StatusRev;
			break;
		case 2:
			OutBladeData.StrengthRev = StatusRev;
			break;
		case 3:
			OutBladeData.EtherRev = StatusRev;
			break;
		case 4:
			OutBladeData.DexterityRev = StatusRev;
			break;
		case 5:
			OutBladeData.AgilityRev = StatusRev;
			break;
		case 6:
			OutBladeData.LuckRev = StatusRev;
			break;
	}

	uint32 ArmorId = 0;

	for (uint32 IterArmorId : BTL_CmnBl_Armor)
	{
		if (BTL_CmnBl_Armor_WpnType(IterArmorId) == WeaponTypeId)
		{
			ArmorId = IterArmorId;

			break;
		}
	}

	OutBladeData.PhysicalArmor = BTL_CmnBl_Armor_PArmorCon(ArmorId) + mm::ThreadRand::IntExc(BTL_CmnBl_Armor_PArmorRand(ArmorId));
	OutBladeData.EtherArmor = BTL_CmnBl_Armor_EArmorCon(ArmorId) + mm::ThreadRand::IntExc(BTL_CmnBl_Armor_EArmorRand(ArmorId));

	mm::InlineVector<uint16, 32> ArtsPool[GF_BLADE_ARTS_MAX];

	for (uint32 IterArtsId : BTL_Arts_Bl)
	{
		if (BTL_Arts_Bl_common(IterArtsId)
			and BTL_Arts_Bl_WpnType(IterArtsId) == WeaponTypeId
			and BTL_Arts_Bl_CmnBlType(IterArtsId) == CommonType)
		{
			ArtsPool[BTL_Arts_Bl_SpLv(IterArtsId) - 1].Add(IterArtsId);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_ARTS_MAX; ++i)
	{
		OutBladeData.Arts[i] = GfBladeArtData();
		OutBladeData.Arts[i].Id = ArtsPool[i].Rand();
		OutBladeData.Arts[i].LevelMax = mm::Algo::BallotInt(1, BTL_CmnBl_Capacity_ArtsLvProb_COUNT, 100, [&](uint32 InIndex)
		{
			return BTL_CmnBl_Capacity_ArtsLvProb(CapacityId, InIndex - 1);
		});
		OutBladeData.Arts[i].Level = 1;
		OutBladeData.Arts[i].Rev = BTL_CmnBl_Capacity_ArtsRevCon(CapacityId) + mm::ThreadRand::IntExc(BTL_CmnBl_Capacity_ArtsRevRand(CapacityId));
	}

	mm::InlineVector<uint16, 32> SpAttackPool;

	for (uint32 IterArtsId : BTL_Arts_BlSp)
	{
		if (BTL_Arts_BlSp_WpnType(IterArtsId) == WeaponTypeId
			and BTL_Arts_BlSp_CmnBlType(IterArtsId) == CommonType)
		{
			SpAttackPool.Add(IterArtsId);
		}
	}

	OutBladeData.ArtsEx[0] = GfBladeArtData();
	OutBladeData.ArtsEx[0].Id = SpAttackPool.Rand();
	OutBladeData.ArtsEx[0].Rev = BTL_CmnBl_Capacity_SpArtsRevCon(CapacityId) + mm::ThreadRand::IntExc(BTL_CmnBl_Capacity_SpArtsRevRand(CapacityId));

	OutBladeData.ArtsEx[1] = GfBladeArtData();

	uint32 SupportArtsCount = mm::Algo::BallotInt(1, BTL_CmnBl_Capacity_NartsNumProb_COUNT, 100, [&](uint32 InIndex)
	{
		return BTL_CmnBl_Capacity_NartsNumProb(CapacityId, InIndex - 1);
	});

	uint32 SupportArtsListId = 0;

	for (uint32 IterNewBlArtsId : BTL_CmnBl_NewBlArts)
	{
		if (BTL_CmnBl_NewBlArts_WpnType(IterNewBlArtsId) == WeaponTypeId)
		{
			SupportArtsListId = IterNewBlArtsId;

			break;
		}
	}

	uint8 SupportArtsChance[BTL_CmnBl_NewBlArts_NBA_COUNT];

	for (uint32 i = 0; i < BTL_CmnBl_NewBlArts_NBA_COUNT; ++i)
	{
		SupportArtsChance[i] = BTL_CmnBl_NewBlArts_NBA(SupportArtsListId, i);
	}

	for (uint32 i = 0; i < GF_BLADE_SUPPORT_ARTS_MAX; ++i)
	{
		OutBladeData.SupportArts[i] = GfBladeArtData();

		if (i < SupportArtsCount)
		{
			uint32 Index = mm::Algo::BallotInt(SupportArtsChance);

			if (Index != NO_INDEX)
			{
				SupportArtsChance[Index] = 0;

				OutBladeData.SupportArts[i].Id = Index + 1;
			}
		}
	}

	uint32 Role = ITM_PcWpnType_Role(WeaponTypeId);
	uint32 SkillCount = mm::Algo::BallotInt(1, BTL_CmnBl_Capacity_SkillNumProb_COUNT, 100, [&](uint32 InIndex)
	{
		return BTL_CmnBl_Capacity_SkillNumProb(CapacityId, InIndex - 1);
	});

	mm::InlineVector<uint16, 256> SkillPool;

	for (uint32 IterSkillId : BTL_Skill_Bl)
	{
		if (BTL_Skill_Bl_common(IterSkillId))
		{
			bool bRole = false;

			if (Role == GfRole_Tank)
			{
				bRole = BTL_Skill_Bl_Tank(IterSkillId);
			}
			else if (Role == GfRole_Attacker)
			{
				bRole = BTL_Skill_Bl_Attacker(IterSkillId);
			}
			else if (Role == GfRole_Healer)
			{
				bRole = BTL_Skill_Bl_Healer(IterSkillId);
			}

			if (bRole)
			{
				SkillPool.Add(IterSkillId);
			}
		}
	}

	for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
	{
		OutBladeData.Skills[i] = GfBladeSkillData();

		if (i < SkillCount and not SkillPool.IsEmpty())
		{
			uint32 Index = mm::ThreadRand::IntExc(SkillPool.GetSize());
			uint32 SkillId = SkillPool[Index];

			OutBladeData.Skills[i].Id = SkillId;
			OutBladeData.Skills[i].LevelMax = mm::Algo::BallotInt(1, BTL_CmnBl_Capacity_SkillLvProb_COUNT, 100, [&](uint32 InIndex)
			{
				return BTL_CmnBl_Capacity_SkillLvProb(CapacityId, InIndex - 1);
			});
			OutBladeData.Skills[i].Level = 1;

			SkillPool.RemoveAt(Index);
		}
	}

	uint32 FieldSkillProb[GF_BLADE_FIELD_SKILL_MAX];

	if (DriverLevel > 60)
	{
		FieldSkillProb[0] = 10;
		FieldSkillProb[1] = 45;
		FieldSkillProb[2] = 45;
	}
	else if (DriverLevel > 45)
	{
		FieldSkillProb[0] = 20;
		FieldSkillProb[1] = 45;
		FieldSkillProb[2] = 35;
	}
	else if (DriverLevel > 30)
	{
		FieldSkillProb[0] = 30;
		FieldSkillProb[1] = 45;
		FieldSkillProb[2] = 25;
	}
	else if (DriverLevel > 15)
	{
		FieldSkillProb[0] = 40;
		FieldSkillProb[1] = 45;
		FieldSkillProb[2] = 15;
	}
	else
	{
		FieldSkillProb[0] = 50;
		FieldSkillProb[1] = 45;
		FieldSkillProb[2] = 5;
	}

	uint32 FieldSkillCount = mm::Algo::BallotInt(FieldSkillProb) + 1;
	uint32 FieldSkillCategoryBitmap = BLD_CommonList_Fskill(CommonListId);

	mm::InlineVector<uint16, 256> FieldSkillPool;

	for (uint32 IterFieldSkillId : FLD_FieldSkillList)
	{
		if (FLD_FieldSkillList_Category(IterFieldSkillId) & FieldSkillCategoryBitmap
			and FLD_FieldSkillList_Name(IterFieldSkillId))
		{
			GfAttribute FieldSkillAttribute = (GfAttribute)FLD_FieldSkillList_Attirbute(IterFieldSkillId);

			if (mm::OneOf(FieldSkillAttribute, GfAttribute_None, Attribute))
			{
				FieldSkillPool.Add(IterFieldSkillId);
			}
		}
	}

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		OutBladeData.FieldSkills[i] = GfBladeSkillData();

		if (i < FieldSkillCount and not FieldSkillPool.IsEmpty())
		{
			uint32 Index = mm::ThreadRand::IntExc(FieldSkillPool.GetSize());
			uint32 FieldSkillId = FieldSkillPool[Index];

			OutBladeData.FieldSkills[i].Id = FieldSkillId;
			OutBladeData.FieldSkills[i].LevelMax = mm::ThreadRand::Int(FLD_FieldSkillList_MinLevel(FieldSkillId), FLD_FieldSkillList_MaxLevel(FieldSkillId));
			OutBladeData.FieldSkills[i].Level = 1;

			FieldSkillPool.RemoveAt(Index);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_ARTS_MAX; ++i)
	{
		OutBladeData.ArtsAchievements[i] = GfBladeAchievementData();

		if (OutBladeData.Arts[i].Id)
		{
			SetupAchievementSet(OutBladeData.ArtsAchievements[i], BLD_CommonList_ArtsAchievementSet(CommonListId, i), OutBladeData.Arts[i].LevelMax);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
	{
		OutBladeData.SkillAchievements[i] = GfBladeAchievementData();

		if (OutBladeData.Skills[i].Id)
		{
			SetupAchievementSet(OutBladeData.SkillAchievements[i], BLD_CommonList_SkillAchievementSet(CommonListId, i), OutBladeData.Skills[i].LevelMax);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		OutBladeData.FieldSkillAchievements[i] = GfBladeAchievementData();

		if (OutBladeData.FieldSkills[i].Id)
		{
			SetupAchievementSet(OutBladeData.FieldSkillAchievements[i], BLD_CommonList_FskillAchivementSet(CommonListId, i), OutBladeData.FieldSkills[i].LevelMax);
		}
	}

	OutBladeData.KeyAchievement = GfBladeAchievementData();

	SetupAchievementSet(OutBladeData.KeyAchievement, BLD_CommonList_KeyAchievementSet(CommonListId), GF_BLADE_ACHIEV_LEVEL_MAX);

	uint32 FavoriteCategoryCount = BLD_CommonList_FavoriteCategoryMax(CommonListId);

	for (uint32 i = 0; i < GF_BLADE_FAVORITE_MAX; ++i)
	{
		if (i < FavoriteCategoryCount)
		{
			OutBladeData.Favorites[i].Category = mm::ThreadRand::Int(GfItemCategory_FavoriteStapleFood, GfItemCategory_FavoriteTextile);
		}
		else
		{
			OutBladeData.Favorites[i].Category = 0;
		}
	}

	uint32 FavoriteItemIdStart;
	uint32 FavoriteItemIdEnd;

	GfDataItem::GetItemIdRange(FavoriteItemIdStart, FavoriteItemIdEnd, GfItemType_Favorite);

	uint32 FavoriteItemCount = BLD_CommonList_FavoriteItemMax(CommonListId);

	for (uint32 i = 0; i < GF_BLADE_FAVORITE_MAX; ++i)
	{
		if (i < FavoriteItemCount)
		{
			OutBladeData.Favorites[i].Item = mm::ThreadRand::Int(FavoriteItemIdStart, FavoriteItemIdEnd);
		}
		else
		{
			OutBladeData.Favorites[i].Item = 0;
		}
	}
}

void GfBladeCreate::GenRareBlade(GfBladeData& OutBladeData, uint32 InBladeId)
{
	bRareBlade = true;

	if (GfDataBlade::IsAttachedParty(InBladeId))
	{
		OutBladeData = GfDataBlade::GetBladeData(InBladeId);
	}
	else
	{
		GfDataBlade::SetupBladeData(OutBladeData, InBladeId, false);
	}

	OutBladeData.CreatorDriverId = DriverId;
	OutBladeData.AcquireState = GfBladeAcquireState_Acquired;
}

const mm::InlineVector<uint32, 2>& GfBladeCreate::GetMissBladeIds() const
{
	return MissBladeIds;
}

bool GfBladeCreate::IsRareBlade() const
{
	return bRareBlade;
}
