#include "GfDataBlade.h"

#include "GfBdat_BLD_Idea.h"
#include "GfBdat_BLD_NameList.h"
#include "GfBdat_BTL_Arts_Bl.h"
#include "GfBdat_BTL_Bl_KizunaLinkSet.h"
#include "GfBdat_BTL_Bl_Personality.h"
#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_EnhanceEff.h"
#include "GfBdat_BTL_Skill_Bl.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_FLD_Achievement.h"
#include "GfBdat_FLD_AchievementList.h"
#include "GfBdat_FLD_AchievementSet.h"
#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_QuestBattle.h"
#include "GfBdat_FLD_QuestCollect.h"
#include "GfBdat_FLD_QuestFieldSkillCount.h"
#include "GfBdat_FLD_QuestUse.h"
#include "GfBdat_FLD_VoiceTableBlade.h"
#include "GfBdat_FLD_VoiceTableCommon.h"
#include "GfBdat_FLD_VoiceTableRare.h"
#include "GfBdat_FLD_wildcardData.h"
#include "GfBdat_ITM_OrbEquip.h"
#include "GfBdat_ITM_Outfit.h"
#include "GfBdat_ITM_PcWpn.h"
#include "GfBdat_ITM_PcWpnChip.h"
#include "GfBdat_ITM_PcWpnType.h"
#include "GfBdat_MSG_bld_bladename.h"
#include "GfBdat_MSG_btl_arts_bl_ms.h"
#include "GfBdat_MSG_btl_skill_bl_name.h"
#include "GfBdat_MSG_chr_bl_ms.h"
#include "GfBdat_MSG_fld_achievementtxt.h"
#include "GfBdat_MSG_fld_fieldskilltxt.h"
#include "GfDataAchievement.h"
#include "GfDataBladeSkill.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataHana.h"
#include "GfDataItem.h"
#include "GfDataManager.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataQuest.h"
#include "GfDataWeapon.h"
#include "GfEventManager.h"
#include "GfGameUtil.h"
#include "GfMomoManager.h"
#include "GfObjCommon.h"
#include "GfQuestListAcc.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"

#include "bdat/Sheet.h"

#include "ui/Str.h"

GfBladeData& GfDataBlade::GetBladeData(uint32 InBladeId)
{
	return GetBladeData(GfDataManager::GetGameData(), InBladeId);
}

GfBladeData& GfDataBlade::GetBladeData(GfGameData& InGameData, uint32 InBladeId)
{
	return InGameData.Blades[GetBladeIndex(InBladeId)];
}

const GfBladeData& GfDataBlade::GetBladeData(const GfGameData& InGameData, uint32 InBladeId)
{
	return InGameData.Blades[GetBladeIndex(InBladeId)];
}

GfDriverIdeagramData& GfDataBlade::GetIdeagramData(uint32 InBladeId)
{
	return GetBladeData(InBladeId).Ideagram;
}

void GfDataBlade::SetupBladeData(GfBladeData& InBladeData, uint32 InBladeId, bool bInKeepProgress)
{
	if (CHR_Bl->IsValidRowId(InBladeId))
	{
		InBladeData.Id = InBladeId;
		InBladeData.NameId = CHR_Bl_Name(InBladeId);
		InBladeData.CommonNameId = 0;

		if (InBladeData.NameId)
		{
			if (CHR_Bl->IsValidRowId(InBladeData.Id))
			{
				InBladeData.Name = chr_bl_ms_name(InBladeData.NameId);
			}
			else
			{
				InBladeData.Name = bld_bladename_name(InBladeData.NameId);
			}
		}

		InBladeData.Race = CHR_Bl_Race(InBladeId);
		InBladeData.Gender = CHR_Bl_Gender(InBladeId);
		InBladeData.QuestRace = CHR_Bl_QuestRace(InBladeId);
		InBladeData.ModelResource = CHR_Bl_Model(InBladeId);
		InBladeData.ConditionId = CHR_Bl_Condition(InBladeId);
		InBladeData.Model2Resource = CHR_Bl_Model2(InBladeId);
		InBladeData.StillId = CHR_Bl_Still(InBladeId);
		InBladeData.MotionResource = CHR_Bl_Motion(InBladeId);
		InBladeData.Motion2Resource = CHR_Bl_Motion2(InBladeId);

		if (CHR_Bl_AddMotion(InBladeId))
		{
			InBladeData.AddMotionResource = CHR_Bl_AddMotion(InBladeId);
		}
		else
		{
			InBladeData.AddMotionResource.Clear();
		}

		InBladeData.VoiceResource = CHR_Bl_Voice(InBladeId);
		InBladeData.SoundResource = CHR_Bl_SePack(InBladeId);
		InBladeData.EffectResource = CHR_Bl_Com_Eff(InBladeId);
		InBladeData.VoResource = CHR_Bl_Com_Vo(InBladeId);
		InBladeData.CenterBone = CHR_Bl_CenterBone(InBladeId);
		InBladeData.CameraBone = CHR_Bl_CamBone(InBladeId);
		InBladeData.WeaponTypeId = CHR_Bl_WeaponType(InBladeId);
		InBladeData.OrbSlotCount = CHR_Bl_OrbNum(InBladeId);
		InBladeData.Attribute = CHR_Bl_Atr(InBladeId);
		InBladeData.Personality = CHR_Bl_Personality(InBladeId);
		InBladeData.CoolTime = CHR_Bl_CoolTime(InBladeId);

		if (not bInKeepProgress)
		{
			InBladeData.WeaponItemId = CHR_Bl_DefWeapon(InBladeId);
		}

		InBladeData.ChestHeight = CHR_Bl_ChestHeight(InBladeId);
		InBladeData.LandingHeight = CHR_Bl_LandingHeight(InBladeId);
		InBladeData.Scale = CHR_Bl_Scale(InBladeId);
		InBladeData.WeaponScale = CHR_Bl_WpnScale(InBladeId);
		InBladeData.PhysicalArmor = CHR_Bl_PArmor(InBladeId);
		InBladeData.EtherArmor = CHR_Bl_EArmor(InBladeId);
		InBladeData.HpMaxRev = CHR_Bl_HpMaxRev(InBladeId);
		InBladeData.StrengthRev = CHR_Bl_StrengthRev(InBladeId);
		InBladeData.EtherRev = CHR_Bl_PowEtherRev(InBladeId);
		InBladeData.DexterityRev = CHR_Bl_DexRev(InBladeId);
		InBladeData.AgilityRev = CHR_Bl_AgilityRev(InBladeId);
		InBladeData.LuckRev = CHR_Bl_LuckRev(InBladeId);
		InBladeData.KizunaLinkSetId = CHR_Bl_BKLSet(InBladeId);
		InBladeData.CreateEventId = CHR_Bl_CreateEventID(InBladeId);
		InBladeData.TalkEventId = CHR_Bl_NormalTalk(InBladeId);
		InBladeData.MenuOffsetId = CHR_Bl_OffsetID(InBladeId);
		InBladeData.Size = CHR_Bl_BladeSize(InBladeId);
		InBladeData.CollisionId = CHR_Bl_CollisionId(InBladeId);
		InBladeData.bReleaseLock = CHR_Bl_ReleaseLock(InBladeId) != 0;
		InBladeData.Footstep = CHR_Bl_FootStep(InBladeId);
		InBladeData.FootstepEffect = CHR_Bl_FootStepEffect(InBladeId);
		InBladeData.EyeRotationType = CHR_Bl_EyeRot(InBladeId);
		InBladeData.ExtraPartDispBitmap = 0;

		for (uint32 i = 0; i < GF_BLADE_EXTRA_PART_MAX; ++i)
		{
			if (CHR_Bl_ExtraParts(InBladeId, i))
			{
				mm::Bit::Set(InBladeData.ExtraPartDispBitmap, i);
			}
		}

		for (uint32 i = 0; i < GF_BLADE_ARTS_MAX; ++i)
		{
			InBladeData.Arts[i].Id = CHR_Bl_BArts(InBladeId, i);

			if (not bInKeepProgress)
			{
				InBladeData.Arts[i].Level = 1;
				InBladeData.Arts[i].AchievementReleaseLevel = 1;
			}
		}

		for (uint32 i = 0; i < GF_BLADE_SUPPORT_ARTS_MAX; ++i)
		{
			InBladeData.SupportArts[i].Id = CHR_Bl_NArts(InBladeId, i);
			InBladeData.SupportArts[i].Rev = CHR_Bl_NArtsRecastRev(InBladeId, i);

			if (not bInKeepProgress)
			{
				InBladeData.SupportArts[i].Level = 1;
				InBladeData.SupportArts[i].AchievementReleaseLevel = 1;
			}
		}

		InBladeData.ArtsEx[0].Id = CHR_Bl_BartsEx(InBladeId);
		InBladeData.ArtsEx[1].Id = CHR_Bl_BartsEx2(InBladeId);

		for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
		{
			InBladeData.Skills[i].Id = CHR_Bl_BSkill(InBladeId, i);

			if (not bInKeepProgress)
			{
				InBladeData.Skills[i].Level = 1;
				InBladeData.Skills[i].AchievementReleaseLevel = 1;
			}
		}

		for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
		{
			uint32 FieldSkillId = CHR_Bl_FSkill(InBladeId, i);

			InBladeData.FieldSkills[i].Id = FieldSkillId;

			if (not bInKeepProgress)
			{
				InBladeData.FieldSkills[i].Level = FieldSkillId ? 1 : 0;
			}

			if (FieldSkillId)
			{
				uint32 LevelMax = FLD_FieldSkillList_MaxLevel(FieldSkillId);

				if (mm::OneOf(InBladeId, GfBladeId_Kamuya, GfBladeId_Hibana, GfBladeId_Elma, GfBladeId_Momo, GfBladeId_MomoImaginary))
				{
					if (uint32 AchievementSetId = CHR_Bl_FskillAchivement(InBladeId, i))
					{
						LevelMax = mm::Math::Max(LevelMax, FLD_AchievementSet_AbilityLevel(AchievementSetId));
					}
				}

				InBladeData.FieldSkills[i].LevelMax = LevelMax;
			}
		}

		if (not bInKeepProgress)
		{
			InBladeData.Ideagram.Ideas[GfIdea_Bravery].Level = CHR_Bl_IdeaBlue(InBladeId);
			InBladeData.Ideagram.Ideas[GfIdea_Truth].Level = CHR_Bl_IdeaRed(InBladeId);
			InBladeData.Ideagram.Ideas[GfIdea_Compassion].Level = CHR_Bl_IdeaWhite(InBladeId);
			InBladeData.Ideagram.Ideas[GfIdea_Justice].Level = CHR_Bl_IdeaBlack(InBladeId);

			for (uint32 i = 0; i < GfIdea_COUNT; ++i)
			{
				if (InBladeData.Ideagram.Ideas[i].Level <= GF_DRIVER_IDEA_LEVEL_MAX)
				{
					InBladeData.Ideagram.Ideas[i].Point = BLD_Idea_NeedPoint(InBladeData.Ideagram.Ideas[i].Level);
				}
			}

			InBladeData.TrustPoint = 0;

			for (uint32 i = 0; i < GF_BLADE_ARTS_MAX; ++i)
			{
				InBladeData.ArtsAchievements[i].SetId = CHR_Bl_ArtsAchievement(InBladeId, i);

				if (InBladeData.ArtsAchievements[i].SetId)
				{
					InBladeData.Arts[i].LevelMax = FLD_AchievementSet_AbilityLevel(InBladeData.ArtsAchievements[i].SetId);
				}
			}

			for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
			{
				InBladeData.SkillAchievements[i].SetId = CHR_Bl_SkillAchievement(InBladeId, i);

				if (InBladeData.SkillAchievements[i].SetId)
				{
					InBladeData.Skills[i].LevelMax = FLD_AchievementSet_AbilityLevel(InBladeData.SkillAchievements[i].SetId);
				}
			}

			for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
			{
				InBladeData.FieldSkillAchievements[i].SetId = CHR_Bl_FskillAchivement(InBladeId, i);

				if (InBladeData.FieldSkillAchievements[i].SetId)
				{
					InBladeData.FieldSkills[i].LevelMax = FLD_AchievementSet_AbilityLevel(InBladeData.FieldSkillAchievements[i].SetId);
				}
			}

			InBladeData.KeyAchievement.SetId = CHR_Bl_KeyAchievement(InBladeId);
		}

		InBladeData.Favorites[0].Category = CHR_Bl_FavoriteCategory1(InBladeId);
		InBladeData.Favorites[1].Category = CHR_Bl_FavoriteCategory2(InBladeId);
		InBladeData.Favorites[0].Item = CHR_Bl_FavoriteItem1(InBladeId);
		InBladeData.Favorites[1].Item = CHR_Bl_FavoriteItem2(InBladeId);
	}

	SetupAchievements(InBladeData, bInKeepProgress);
}

void GfDataBlade::SetupAchievements(GfBladeData& InBladeData, bool bInKeepProgress)
{
	if (not bInKeepProgress)
	{
		for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
		{
			SetupAchievement(InBladeData, i);
		}

		InBladeData.KeyAchievementReleaseLevel = 1;

		const GfBladeAchievementData& KeyAchievementData = GetAchievementData(InBladeData, GfBladeAchievementLine_Key);

		for (uint32 i = 1; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
		{
			if (KeyAchievementData.Quests[i].Flags & GfBladeAchievementQuestFlag_Clear)
			{
				InBladeData.KeyAchievementReleaseLevel++;
			}
		}
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		RefreshAchievement(InBladeData, i);
	}
}

void GfDataBlade::SetupAchievement(GfBladeData& InBladeData, uint32 InLine)
{
	GfBladeAchievementData& AchievementData = GetAchievementData(InBladeData, InLine);

	if (not AchievementData.SetId)
	{
		return;
	}

	if (InBladeData.AcquireState == GfBladeAcquireState_Unknown)
	{
		for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
		{
			AchievementData.Quests[i] = GfBladeAchievementQuestData();
		}
	}

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
	{
		if (uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, i))
		{
			GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[i];
			uint32 QuestAchievementIndex = GfDataQuest::MakeQuestAchievementIndex(InBladeData.Id, InLine, i + 1);

			GfDataQuest::RegisterAchievementBladeId(QuestAchievementIndex, InBladeData.Id);

			AchievementQuestData.QuestHandle = GfQuestUtil::MakeHandle(FLD_AchievementList_Task(AchievementId), QuestAchievementIndex);
			AchievementQuestData.BladeId = InBladeData.Id;
			AchievementQuestData.Line = InLine;
			AchievementQuestData.Level = i + 1;
			AchievementQuestData.AchievementId = AchievementId;

			SetupAchievementQuest(AchievementQuestData);

			if (not AchievementQuestData.QuestHandle)
			{
				GfDataAchievement::SetQuestCountComplete(AchievementQuestData);
				GfDataAchievement::SetTaskComplete(AchievementQuestData, true, true);
				GfDataAchievement::SetTaskComplete(AchievementQuestData, false, true);

				AchievementQuestData.Flags |= GfBladeAchievementQuestFlag_Clear;
			}
		}
	}
}

void GfDataBlade::RefreshAchievement(GfBladeData& InBladeData, uint32 InLine)
{
	GfBladeAchievementData& AchievementData = GetAchievementData(InBladeData, InLine);

	if (not AchievementData.SetId)
	{
		return;
	}

	uint32 CompleteLevel = 0;

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LEVEL_MAX; ++i)
	{
		uint32 QuestAchievementIndex = GfDataQuest::MakeQuestAchievementIndex(InBladeData.Id, InLine, i + 1);

		GfDataQuest::RegisterAchievementBladeId(QuestAchievementIndex, InBladeData.Id);
		GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[i];

		if (uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementData.SetId, i))
		{
			if (InLine == GfBladeAchievementLine_Key and i == 0)
			{
				AchievementQuestData.Flags |= GfBladeAchievementQuestFlag_Clear;
			}

			if (GfQuestHandle QuestHandle = GfQuestUtil::MakeHandle(FLD_AchievementList_Task(AchievementId), QuestAchievementIndex))
			{
				AchievementQuestData.QuestHandle = QuestHandle;
				AchievementQuestData.AchievementId = AchievementId;
			}
		}

		if (AchievementQuestData.Flags & GfBladeAchievementQuestFlag_Clear)
		{
			CompleteLevel++;
		}
	}

	if (mm::Math::IsWithin(InLine, GfBladeAchievementLine_Arts1, GfBladeAchievementLine_Arts3))
	{
		GfBladeArtData& ArtData = InBladeData.Arts[InLine - GfBladeAchievementLine_Arts1];

		ArtData.Level = mm::Math::Max(ArtData.Level, CompleteLevel);
	}
	else if (mm::Math::IsWithin(InLine, GfBladeAchievementLine_Skill1, GfBladeAchievementLine_Skill3))
	{
		GfBladeSkillData& SkillData = InBladeData.Skills[InLine - GfBladeAchievementLine_Skill1];

		SkillData.Level = mm::Math::Max(SkillData.Level, CompleteLevel);
	}
	else if (mm::Math::IsWithin(InLine, GfBladeAchievementLine_FieldSkill1, GfBladeAchievementLine_FieldSkill3))
	{
		GfBladeSkillData& FieldSkillData = InBladeData.FieldSkills[InLine - GfBladeAchievementLine_FieldSkill1];

		FieldSkillData.Level = mm::Math::Max(FieldSkillData.Level, CompleteLevel);
	}
}

void GfDataBlade::SetupAchievementQuest(GfBladeAchievementQuestData& InAchievementQuestData)
{
	InAchievementQuestData.QuestCount = 0;
	InAchievementQuestData.QuestMax = 0;
	InAchievementQuestData.StatsId = 0;

	GfQuestHandle NextQuestHandle = GfDataQuest::GetNextQuestA(InAchievementQuestData.QuestHandle);

	if (not NextQuestHandle)
	{
		return;
	}

	uint16 PurposeId = GfQuestListAcc::GetPurposeId(NextQuestHandle);

	if (not PurposeId)
	{
		return;
	}

	GfQuestTaskType TaskType = GfQuestListAcc::GetTaskType(PurposeId, 0);

	if (TaskType == GfQuestTaskType_None)
	{
		return;
	}

	InAchievementQuestData.TaskType = TaskType;

	uint32 TaskId = GfQuestListAcc::GetTaskId(PurposeId, 0);

	switch (TaskType)
	{
		case GfQuestTaskType_Battle:
			InAchievementQuestData.QuestMax = FLD_QuestBattle_Count(TaskId);
			break;
		case GfQuestTaskType_Collect:
			InAchievementQuestData.QuestMax = FLD_QuestCollect_Count(TaskId);
			break;
		case GfQuestTaskType_UseItem:
			InAchievementQuestData.QuestMax = FLD_QuestUse_ItemNumber(TaskId);
			break;
		case GfQuestTaskType_FieldSkill:
			InAchievementQuestData.QuestMax = FLD_QuestFieldSkillCount_Count(TaskId);
			break;
		case GfQuestTaskType_StatCount:
			InAchievementQuestData.QuestMax = FLD_Achievement_Count(TaskId);
			InAchievementQuestData.StatsId = FLD_Achievement_StatsID(TaskId);
			break;
	}
}

uint32 GfDataBlade::AddCommonBlade(const GfBladeData& InBladeData)
{
	uint32 BladeIdStart = InBladeData.Id;
	uint32 BladeIdEnd = InBladeData.Id + 1;

	if (not InBladeData.Id)
	{
		BladeIdStart = GetPartyCommonBladeIdStart() + 1;
		BladeIdEnd = GetPartyCommonBladeIdEnd();
	}

	uint32 BladeId = NO_INDEX;

	for (uint32 i = BladeIdStart; i < BladeIdEnd; ++i)
	{
		if (IsActivateUnuse(i))
		{
			BladeId = i;

			break;
		}
	}

	if (BladeId == NO_INDEX)
	{
		return 0;
	}

	GfBladeData& BladeData = GetBladeData(BladeId);

	BladeData = InBladeData;
	BladeData.Id = BladeId;

	SetupAchievements(BladeData, false);
	SetActivateReserve(BladeId);

	uint32 DriverId = GetCreatorDriverId(BladeId);

	GfDataDriver::ReleaseWeapon(DriverId, BladeId);

	return BladeId;
}

uint32 GfDataBlade::AddRareBlade(const GfBladeData& InBladeData)
{
	uint32 BladeId = InBladeData.Id;

	if (not IsActivateUnuse(BladeId))
	{
		return 0;
	}

	GfBladeData& BladeData = GetBladeData(BladeId);

	BladeData = InBladeData;

	if (InBladeData.AcquireState == GfBladeAcquireState_Unknown)
	{
		SetupAchievements(BladeData, false);
	}

	SetActivateReserve(BladeId);

	uint32 DriverId = GetCreatorDriverId(BladeId);

	GfDataDriver::ReleaseWeapon(DriverId, BladeId);

	if (BladeData.TrustRank >= GfTrustRank_S and BladeData.KeyAchievementReleaseLevel < GF_BLADE_ACHIEV_LEVEL_MAX)
	{
		BladeData.KeyAchievementReleaseLevel = GF_BLADE_ACHIEV_LEVEL_MAX;
	}

	return BladeId;
}

void GfDataBlade::InitializeSaveData(GfGameData& InGameData)
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		uint32 BladeId = GetBladeId(i);

		if (not BladeId)
		{
			continue;
		}

		GfBladeData NewBladeData;

		SetupBladeData(NewBladeData, BladeId, false);

		GfBladeData& BladeData = GetBladeData(InGameData, BladeId);

		BladeData = NewBladeData;

		SetupAchievements(BladeData, true);
	}
}

const char* GfDataBlade::GetModelResourceName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).ModelResource;
}

const char* GfDataBlade::GetMotionResourceName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).MotionResource;
}

const char* GfDataBlade::GetAddMotionResourceName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).AddMotionResource;
}

const char* GfDataBlade::GetSoundResourceName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).SoundResource;
}

const char* GfDataBlade::GetEffectResourceName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).EffectResource;
}

const char* GfDataBlade::GetCenterBoneName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).CenterBone;
}

const char* GfDataBlade::GetCameraBoneName(uint32 InBladeId)
{
	return GetBladeData(InBladeId).CameraBone;
}

const char* GfDataBlade::GetVoice(uint32 InBladeId)
{
	return GetBladeData(InBladeId).VoiceResource;
}

uint32 GfDataBlade::GetVoiceId(uint32 InBladeId)
{
	if (uint32 Personality = GetPersonality(InBladeId))
	{
		return BTL_Bl_Personality_VoiceID(Personality);
	}

	return 0;
}

const char* GfDataBlade::GetFieldSkillVoice(uint32 InBladeId, uint32 InFieldSkillId, uint32 InCategory)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);
	bool bHasSkill = false;

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		if (BladeData.FieldSkills[i].Id == InFieldSkillId)
		{
			bHasSkill = true;

			break;
		}
	}

	if (not bHasSkill)
	{
		return nullptr;
	}

	if (InBladeId >= GfBladeId_Homura and InBladeId <= GfBladeId_Nia)
	{
		return FLD_VoiceTableBlade_Blade(InCategory, InBladeId - GfBladeId_Homura);
	}
	else if (InBladeId >= GfBladeId_Wadatsumi and InBladeId <= GfBladeId_Kubira_Powered)
	{
		return FLD_VoiceTableRare_RareBlade(InCategory, InBladeId - GfBladeId_Wadatsumi);
	}
	else if (InBladeId >= GfBladeId_T_Elos and InBladeId <= GfBladeId_Hibana)
	{
		return FLD_VoiceTableRare_RareBlade(InCategory, 37 + (InBladeId - GfBladeId_T_Elos));
	}
	else if (InBladeId == GfBladeId_Elma)
	{
		return FLD_VoiceTableRare_RareBlade(InCategory, 43);
	}
	else if (GfMomoManager::IsMomo(InBladeId))
	{
		return FLD_VoiceTableRare_RareBlade(InCategory, 44 + (InBladeId - GfBladeId_Momo));
	}
	else if (IsCommonBlade(InBladeId))
	{
		return FLD_VoiceTableCommon_CommonBlade(InCategory, BTL_Bl_Personality_VoiceID(BladeData.Personality) - 61);
	}

	return nullptr;
}

bool GfDataBlade::IsValidId(uint32 InBladeId)
{
	return mm::Math::IsWithin(InBladeId, GfBladeId_START, GfBladeId_END);
}

uint32 GfDataBlade::GetBladeIndex(uint32 InBladeId)
{
	if (IsRegularBlade(InBladeId))
	{
		return InBladeId - GetRegularBladeIdStart();
	}
	else if (IsRareBlade(InBladeId))
	{
		return InBladeId - GetRareBladeIdStart() + 20;
	}
	else if (IsCommonBlade(InBladeId))
	{
		return InBladeId - GetPartyCommonBladeIdStart() + 196;
	}
	else
	{
		MM_UNREACHABLE();
	}

	return 0;
}

uint32 GfDataBlade::GetBladeId(uint32 InIndex)
{
	if (InIndex < 20)
	{
		uint32 BladeId = GetRegularBladeIdStart() + InIndex;

		if (IsRegularBlade(BladeId))
		{
			return BladeId;
		}
	}
	else if (InIndex < 196)
	{
		uint32 BladeId = GetRareBladeIdStart() + (InIndex - 20);

		if (IsRareBlade(BladeId))
		{
			return BladeId;
		}
	}
	else if (InIndex < 422)
	{
		uint32 BladeId = GetPartyCommonBladeIdStart() + (InIndex - 196);

		if (IsCommonBlade(BladeId))
		{
			return BladeId;
		}
	}
	else
	{
		MM_UNREACHABLE();
	}

	return 0;
}

uint32 GfDataBlade::GetRegularBladeIdStart()
{
	return GfBladeId_Homura;
}

uint32 GfDataBlade::GetRegularBladeIdEnd()
{
	return GfBladeId_ShinDummy + 1;
}

uint32 GfDataBlade::GetRareBladeIdStart()
{
	return GfBladeId_Wadatsumi;
}

uint32 GfDataBlade::GetRareBladeIdEnd()
{
	return 1190;
}

uint32 GfDataBlade::GetCommonTemplateBladeIdStart()
{
	return GfBladeId_Common_Male_Axe;
}

uint32 GfDataBlade::GetCommonTemplateBladeIdEnd()
{
	return GfBladeId_Common_Animal_TwinRings + 1;
}

uint32 GfDataBlade::GetCommonEnemyBladeIdStart()
{
	return GfBladeId_CommonEnemy_MaleWhite_Lance;
}

uint32 GfDataBlade::GetCommonEnemyBladeIdEnd()
{
	return GfBladeId_CommonEnemy_AnimalBlack_TwinRings + 1;
}

uint32 GfDataBlade::GetPartyCommonBladeIdStart()
{
	return 1197;
}

uint32 GfDataBlade::GetPartyCommonBladeIdEnd()
{
	return GetPartyCommonBladeIdStart() + 200;
}

uint32 GfDataBlade::GetUICommonBladeIdStart()
{
	return GetPartyCommonBladeIdEnd();
}

uint32 GfDataBlade::GetUICommonBladeIdEnd()
{
	return GetUICommonBladeIdStart() + 4;
}

uint32 GfDataBlade::GetActCommonBladeIdStart()
{
	return GetUICommonBladeIdEnd();
}

uint32 GfDataBlade::GetActCommonBladeIdEnd()
{
	return GetActCommonBladeIdStart() + 22;
}

uint32 GfDataBlade::GetActCommonBladeIdFromTemplate(uint32 InBladeId)
{
	if (IsCommonTemplateBlade(InBladeId))
	{
		return InBladeId - GetCommonTemplateBladeIdStart() + GetActCommonBladeIdStart();
	}

	return InBladeId;
}

uint32 GfDataBlade::GetRexDefaultCommonBladeId()
{
	return GetPartyCommonBladeIdStart();
}

bool GfDataBlade::IsRegularBlade(uint32 InBladeId)
{
	return mm::Math::IsWithinExc(InBladeId, GetRegularBladeIdStart(), GetRegularBladeIdEnd());
}

bool GfDataBlade::IsRareBlade(uint32 InBladeId)
{
	return mm::Math::IsWithinExc(InBladeId, GetRareBladeIdStart(), GetRareBladeIdEnd());
}

bool GfDataBlade::IsCommonBlade(uint32 InBladeId)
{
	return mm::Math::IsWithinExc(InBladeId, GetPartyCommonBladeIdStart(), GetActCommonBladeIdEnd());
}

bool GfDataBlade::IsCommonTemplateBlade(uint32 InBladeId)
{
	return mm::Math::IsWithinExc(InBladeId, GetCommonTemplateBladeIdStart(), GetCommonTemplateBladeIdEnd());
}

bool GfDataBlade::IsCommonEnemyBlade(uint32 InBladeId)
{
	return mm::Math::IsWithinExc(InBladeId, GetCommonEnemyBladeIdStart(), GetCommonEnemyBladeIdEnd());
}

bool GfDataBlade::IsDummyBlade(uint32 InBladeId)
{
	switch (InBladeId)
	{
		case GfBladeId_RexDummy:
		case GfBladeId_ShinDummy:
		case GfBladeId_ShinDummy_Pc:
		case GfBladeId_ShinDummy_Challenge:
			return true;
	}

	return false;
}

void GfDataBlade::GetListRegular(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = GetRegularBladeIdStart(); i < GetRegularBladeIdEnd(); ++i)
	{
		if (not IsDummyBlade(i))
		{
			InOutBladeIds.Add(i);
		}
	}
}

void GfDataBlade::GetListRare(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = GetRareBladeIdStart(); i <= GfBladeId_Kubira_Powered; ++i)
	{
		InOutBladeIds.Add(i);
	}

	InOutBladeIds.Add(GfBladeId_T_Elos);

	if (GfMomoManager::IsEnable())
	{
		InOutBladeIds.Add(GfBladeId_Momo);
		InOutBladeIds.Add(GfBladeId_MomoImaginary);
	}
}

void GfDataBlade::GetListDlcRare(GfBladeIdList& InOutBladeIds)
{
	static uint32 DlcBladeIds[] =
	{
		GfBladeId_Hanabuster,
		GfBladeId_Shulk,
		GfBladeId_Fiorung,
		GfBladeId_Kamuya,
		GfBladeId_Hibana,
		GfBladeId_Elma,
	};

	for (uint32 DlcBladeId : DlcBladeIds)
	{
		if (GfGameUtil::IsEnableBladeDlc(DlcBladeId))
		{
			InOutBladeIds.Add(DlcBladeId);
		}
	}
}

void GfDataBlade::GetListCommon(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = GetPartyCommonBladeIdStart(); i < GetPartyCommonBladeIdEnd(); ++i)
	{
		if (not IsActivateUnuse(i) or IsUnselect(i))
		{
			InOutBladeIds.Add(i);
		}
	}
}

void GfDataBlade::GetListPartyForm(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		if (uint32 BladeId = GetBladeId(i))
		{
			if (IsActivateDriver(BladeId)
				and GfDataDriver::IsActivateParty(GetDriverId(BladeId))
				and GfDataParty::IsExistBlade(BladeId)
				and not IsDummyBlade(BladeId)
				and not IsUnselect(BladeId))
			{
				InOutBladeIds.Add(BladeId);
			}
		}
	}
}

void GfDataBlade::GetListPartyAll(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		if (uint32 BladeId = GetBladeId(i))
		{
			if (IsActivateDriver(BladeId) and GfDataDriver::IsActivatePartyAll(GetDriverId(BladeId)) and not IsDummyBlade(BladeId) and not IsUnselect(BladeId))
			{
				InOutBladeIds.Add(BladeId);
			}
		}
	}
}

void GfDataBlade::GetListReserve(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		if (uint32 BladeId = GetBladeId(i))
		{
			if (not IsActivateUnuse(BladeId)
				and not IsActivateMercenaryTeam(BladeId)
				and not GfDataDriver::IsActivateParty(GetDriverId(BladeId))
				and not IsDummyBlade(BladeId)
				and not IsUnselect(BladeId))
			{
				InOutBladeIds.Add(BladeId);
			}
		}
	}
}

void GfDataBlade::GetListForFieldSkill(GfBladeIdList& InOutBladeIds)
{
	InOutBladeIds.Clear();

	const GfGameData& GameData = GfDataManager::GetGameData();

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = GameData.Party.Members[i].DriverId)
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				if (uint32 BladeId = GfDataDriver::GetBladeId(DriverId, j))
				{
					if (not GfDataBlade::IsUnselect(BladeId))
					{
						InOutBladeIds.Add(BladeId);

						if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(BladeId))
						{
							InOutBladeIds.Add(OtherBladeId);
						}
					}
				}
			}
		}
	}
}

bool GfDataBlade::GetListForAchievement(GfBladeIdList& InOutBladeIds)
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		if (uint32 BladeId = GetBladeId(i))
		{
			const GfBladeData& BladeData = GetBladeData(BladeId);

			if (BladeData.State == GfBladeState_Inactive and BladeData.AcquireState == GfBladeAcquireState_Unknown)
			{
				continue;
			}

			if (IsDummyBlade(BladeId))
			{
				continue;
			}

			if (not GetName(BladeData).IsValid())
			{
				continue;
			}

			InOutBladeIds.Add(BladeId);
		}
	}

	return not InOutBladeIds.IsEmpty();
}

bool GfDataBlade::GetListDriver(GfBladeIdList& InOutBladeIds, uint32 InDriverId)
{
	const GfDriverData& DriverData = GfDataDriver::GetDriverData(InDriverId);
	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(InDriverId);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (uint32 BladeId = DriverData.BladeIds[i])
		{
			InOutBladeIds.Add(BladeId);
		}
	}

	return not InOutBladeIds.IsEmpty();
}

ui::Str GfDataBlade::GetName(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return ui::Str();
	}

	return GetName(GetBladeData(InBladeId));
}

ui::Str GfDataBlade::GetName(const GfBladeData& InBladeData)
{
	if (not InBladeData.Id)
	{
		return ui::Str();
	}

	if (InBladeData.NameId)
	{
		return ui::Str(chr_bl_ms, InBladeData.NameId);
	}
	else
	{
		return ui::Str(bld_bladename, InBladeData.CommonNameId);
	}
}

uint32 GfDataBlade::GetNameListId(uint32 InBladeId)
{
	if (IsCommonBlade(InBladeId))
	{
		if (uint16 CommonNameId = GetBladeData(InBladeId).CommonNameId)
		{
			for (uint32 IterNameListId : BLD_NameList)
			{
				if (BLD_NameList_Category(IterNameListId) == CommonNameId)
				{
					return IterNameListId;
				}
			}
		}
	}

	return 0;
}

uint32 GfDataBlade::GetCreateEventId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).CreateEventId;
}

uint32 GfDataBlade::GetTalkEventId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).TalkEventId;
}

GfRace GfDataBlade::GetRace(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return GfRace_None;
	}

	return (GfRace)GetBladeData(InBladeId).Race;
}

GfRace GfDataBlade::GetQuestRace(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return GfRace_None;
	}

	return (GfRace)GetBladeData(InBladeId).QuestRace;
}

GfGender GfDataBlade::GetGender(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return GfGender_None;
	}

	return (GfGender)GetBladeData(InBladeId).Gender;
}

bool GfDataBlade::IsMale(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return false;
	}

	const GfBladeData& BladeData = GetBladeData(InBladeId);

	return BladeData.QuestRace == GfRace_Human and BladeData.Gender == GfGender_Male;
}

bool GfDataBlade::IsFemale(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return false;
	}

	const GfBladeData& BladeData = GetBladeData(InBladeId);

	return BladeData.QuestRace == GfRace_Human and BladeData.Gender == GfGender_Female;
}

bool GfDataBlade::IsAnimal(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return false;
	}

	const GfBladeData& BladeData = GetBladeData(InBladeId);

	return BladeData.QuestRace == GfRace_Animal;
}

float GfDataBlade::GetScale(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 1.0f;
	}

	return GetBladeData(InBladeId).Scale / 100.0f;
}

uint8 GfDataBlade::GetSize(uint32 InBladeId)
{
	return GetBladeData(InBladeId).Size;
}

void GfDataBlade::SetDriverId(uint32 InBladeId, uint32 InDriverId)
{
	if (not InBladeId)
	{
		return;
	}

	GetBladeData(InBladeId).DriverId = InDriverId;
}

uint32 GfDataBlade::GetDriverId(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return GetBladeData(InBladeId).DriverId;
}

void GfDataBlade::SetCreatorDriverId(uint32 InBladeId, uint32 InDriverId)
{
	if (not InBladeId)
	{
		return;
	}

	GetBladeData(InBladeId).CreatorDriverId = InDriverId;

	if (InBladeId == GfBladeId_Kubira_Powered)
	{
		GetBladeData(GfBladeId_Kubira).CreatorDriverId = InDriverId;
	}
	else if (uint32 OtherBladeId = GfMomoManager::GetOtherBladeId(InBladeId))
	{
		GetBladeData(OtherBladeId).CreatorDriverId = InDriverId;
	}
}

uint32 GfDataBlade::GetCreatorDriverId(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return GetBladeData(InBladeId).CreatorDriverId;
}

void GfDataBlade::SetBornTime(uint32 InBladeId, uint32 InTime)
{
	if (not InBladeId)
	{
		return;
	}

	GetBladeData(InBladeId).BornTime = InTime;
}

uint32 GfDataBlade::GetBornTime(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return GetBladeData(InBladeId).BornTime;
}

uint32 GfDataBlade::GetBladeSlot(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return NO_INDEX;
	}

	uint32 DriverId = GetDriverId(InBladeId);

	if (not DriverId)
	{
		return NO_INDEX;
	}

	uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

	for (uint32 i = 0; i < BladeSlotCount; ++i)
	{
		if (InBladeId == GfDataDriver::GetBladeId(DriverId, i))
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfDataBlade::GetPower(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return GetPower(GetBladeData(InBladeId));
}

uint32 GfDataBlade::GetPower(const GfBladeData& InBladeData)
{
	float Power = 0.0f;

	for (uint32 i = 0; i < GfIdea_COUNT; ++i)
	{
		Power += InBladeData.Ideagram.Ideas[i].Level;
	}

	for (uint32 i = 0; i < GF_BLADE_ARTS_MAX; ++i)
	{
		if (uint32 ArtsLevel = InBladeData.Arts[i].Level)
		{
			uint32 AchievementDifficulty = 0;

			if (uint32 AchievementSetId = InBladeData.ArtsAchievements[i].SetId)
			{
				if (uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementSetId, ArtsLevel - 1))
				{
					AchievementDifficulty = FLD_AchievementList_Difficulty(AchievementId);
				}
			}

			Power = Power + (((ArtsLevel * 2.5f) + AchievementDifficulty) * 0.5f);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
	{
		if (uint32 SkillLevel = InBladeData.Skills[i].Level)
		{
			uint32 AchievementDifficulty = 0;

			if (uint32 AchievementSetId = InBladeData.SkillAchievements[i].SetId)
			{
				if (uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementSetId, SkillLevel - 1))
				{
					AchievementDifficulty = FLD_AchievementList_Difficulty(AchievementId);
				}
			}

			Power = Power + (((SkillLevel * 2.5f) + AchievementDifficulty) * 0.5f);
		}
	}

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		if (uint32 FieldSkillLevel = InBladeData.FieldSkills[i].Level)
		{
			uint32 AchievementDifficulty = 0;

			if (uint32 AchievementSetId = InBladeData.FieldSkillAchievements[i].SetId)
			{
				if (uint32 AchievementId = FLD_AchievementSet_AchievementID(AchievementSetId, FieldSkillLevel - 1))
				{
					AchievementDifficulty = FLD_AchievementList_Difficulty(AchievementId);
				}
			}

			Power = Power + (((FieldSkillLevel * 2.5f) + AchievementDifficulty) * 0.5f);
		}
	}

	return mm::Math::Min(mm::Math::Ceil(Power), 99);
}

GfAttribute GfDataBlade::GetAttribute(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return GfAttribute_None;
	}

	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetAttribute(InBladeId);
	}
	else
	{
		return (GfAttribute)GetBladeData(InBladeId).Attribute;
	}
}

uint32 GfDataBlade::GetPersonality(uint32 InBladeId)
{
	return GetBladeData(InBladeId).Personality;
}

GfRole GfDataBlade::GetRole(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return GfRole_None;
	}

	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetRole(InBladeId);
	}
	else
	{
		if (uint32 WeaponTypeId = GfDataBlade::GetWeaponTypeId(InBladeId))
		{
			return (GfRole)ITM_PcWpnType_Role(WeaponTypeId);
		}
		else
		{
			return GfRole_Attacker;
		}
	}
}

uint32 GfDataBlade::GetRarity(uint32 InBladeId)
{
	if (IsRegularBlade(InBladeId) or InBladeId == GfBladeId_Wadatsumi)
	{
		return 2;
	}
	else if (IsRareBlade(InBladeId))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

uint32 GfDataBlade::GetRank(uint32 InBladeId)
{
	if (IsRegularBlade(InBladeId) or IsRareBlade(InBladeId))
	{
		return 5;
	}

	uint32 KizunaRingCount = GetKizunaRingCount(InBladeId);

	if (KizunaRingCount < FLD_wildcardData_valueU2(GfFieldWildcardId_BladeRank2KizunaRingMin))
	{
		return 1;
	}
	else if (KizunaRingCount < FLD_wildcardData_valueU2(GfFieldWildcardId_BladeRank3KizunaRingMin))
	{
		return 2;
	}
	else if (KizunaRingCount < FLD_wildcardData_valueU2(GfFieldWildcardId_BladeRank4KizunaRingMin))
	{
		return 3;
	}
	else if (KizunaRingCount < FLD_wildcardData_valueU2(GfFieldWildcardId_BladeRank5KizunaRingMin))
	{
		return 4;
	}
	else
	{
		return 5;
	}
}

void GfDataBlade::SetTrustRank(uint32 InBladeId, uint32 InRank)
{
	GetBladeData(InBladeId).TrustRank = InRank;
}

uint32 GfDataBlade::GetTrustRank(uint32 InBladeId)
{
	return GetBladeData(InBladeId).TrustRank;
}

void GfDataBlade::SetTrustPoint(uint32 InBladeId, uint32 InPoints)
{
	GetBladeData(InBladeId).TrustPoint = InPoints;
}

uint32 GfDataBlade::GetTrustPoint(uint32 InBladeId)
{
	return GetBladeData(InBladeId).TrustPoint;
}

uint32 GfDataBlade::GetHpMaxRev(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetHpMaxRev(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).HpMaxRev;
	}
}

uint32 GfDataBlade::GetStrengthRev(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetStrengthRev(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).StrengthRev;
	}
}

uint32 GfDataBlade::GetEtherRev(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetEtherRev(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).EtherRev;
	}
}

uint32 GfDataBlade::GetDexterityRev(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetDexterityRev(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).DexterityRev;
	}
}

uint32 GfDataBlade::GetAgilityRev(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetAgilityRev(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).AgilityRev;
	}
}

uint32 GfDataBlade::GetLuckRev(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetLuckRev(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).LuckRev;
	}
}

uint32 GfDataBlade::GetPhysicalArmor(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetPhysicalArmor(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).PhysicalArmor;
	}
}

uint32 GfDataBlade::GetEtherArmor(uint32 InBladeId)
{
	if (GfDataHana::IsValid(InBladeId))
	{
		return GfDataHana::GetEtherArmor(InBladeId);
	}
	else
	{
		return GetBladeData(InBladeId).EtherArmor;
	}
}

void GfDataBlade::SetWeaponItemId(uint32 InBladeId, uint32 InItemId)
{
	if (not InBladeId)
	{
		return;
	}

	GetBladeData(InBladeId).WeaponItemId = InItemId;
}

uint32 GfDataBlade::GetWeaponItemId(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return GetBladeData(InBladeId).WeaponItemId;
}

uint32 GfDataBlade::GetWeaponTypeId(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return GetBladeData(InBladeId).WeaponTypeId;
}

uint32 GfDataBlade::GetWeaponRank(uint32 InBladeId)
{
	if (uint32 WeaponItemId = GetWeaponItemId(InBladeId))
	{
		return ITM_PcWpn_Rank(WeaponItemId);
	}

	return 0;
}

float GfDataBlade::GetWeaponScale(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 1.0f;
	}

	return GetBladeData(InBladeId).WeaponScale / 100.0f;
}

uint32 GfDataBlade::GetDefaultWeaponId(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return 0;
	}

	return CHR_Bl_DefWeapon(InBladeId);
}

uint32 GfDataBlade::GetCoolTime(uint32 InBladeId)
{
	return GetBladeData(InBladeId).CoolTime;
}

GfEyeRotationType GfDataBlade::GetEyeRotationType(uint32 InBladeId)
{
	return (GfEyeRotationType)GetBladeData(InBladeId).EyeRotationType;
}

uint32 GfDataBlade::GetConditionId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).ConditionId;
}

uint32 GfDataBlade::GetCollisionId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).CollisionId;
}

GfFootstepType GfDataBlade::GetFootstepType(uint32 InBladeId)
{
	return (GfFootstepType)GetBladeData(InBladeId).Footstep;
}

uint32 GfDataBlade::GetFootstepEffectId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).FootstepEffect;
}

uint32 GfDataBlade::GetMenuOffsetId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).MenuOffsetId;
}

uint32 GfDataBlade::GetFaceIconId(uint32 InBladeId)
{
	return GetBladeData(InBladeId).StillId;
}

uint16 GfDataBlade::GetChestHeight(uint32 InBladeId)
{
	return GetBladeData(InBladeId).ChestHeight;
}

uint16 GfDataBlade::GetLandingHeight(uint32 InBladeId)
{
	return GetBladeData(InBladeId).LandingHeight;
}

uint32 GfDataBlade::GetOrbSlotCount(uint32 InBladeId)
{
	return GetBladeData(InBladeId).OrbSlotCount;
}

void GfDataBlade::SetOrbItemId(uint32 InBladeId, uint32 InSlot, uint32 InItemId)
{
	if (not InBladeId)
	{
		return;
	}

	GetBladeData(InBladeId).OrbItemIds[InSlot] = InItemId;
}

uint32 GfDataBlade::GetOrbItemId(uint32 InBladeId, uint32 InSlot)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);

	if (InSlot >= BladeData.OrbSlotCount)
	{
		return 0;
	}

	return BladeData.OrbItemIds[InSlot];
}

void GfDataBlade::SetOrbItemHandle(uint32 InBladeId, uint32 InSlot, GfItemHandle InItemHandle)
{
	if (not InBladeId)
	{
		return;
	}

	GetBladeData(InBladeId).OrbItemHandles[InSlot] = InItemHandle;
}

GfItemHandle GfDataBlade::GetOrbItemHandle(uint32 InBladeId, uint32 InSlot)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);

	if (InSlot >= BladeData.OrbSlotCount)
	{
		return GfItemHandle();
	}

	return BladeData.OrbItemHandles[InSlot];
}

void GfDataBlade::SetOutfitItemId(uint32 InBladeId, uint32 InItemId)
{
	GetBladeData(InBladeId).OutfitItemId = InItemId;
}

uint32 GfDataBlade::GetOutfitItemId(uint32 InBladeId)
{
	uint32 ItemId = GetBladeData(InBladeId).OutfitItemId;

	return ITM_Outfit->IsValidRowId(ItemId) ? ItemId : 0;
}

bool GfDataBlade::GetOrbEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InBladeId)
{
	return GetOrbEnhance(OutEnhanceIds, GetBladeData(InBladeId));
}

bool GfDataBlade::GetOrbEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfBladeData& InBladeData)
{
	for (uint32 i = 0; i < InBladeData.OrbSlotCount; ++i)
	{
		if (uint32 OrbItemId = InBladeData.OrbItemIds[i])
		{
			if (uint32 EnhanceId = ITM_OrbEquip_Enhance(OrbItemId))
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}
	}

	if (GfDataHana::IsValid(InBladeData.Id))
	{
		uint32 SkillSlotCount = GfDataHana::GetSkillSlotCount(InBladeData.Id);

		for (uint32 i = 0; i < SkillSlotCount; ++i)
		{
			if (uint32 EnhanceId = GfDataHana::GetSkillEnhance(InBladeData.Id, i))
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}

		uint32 SkillExSlotCount = GfDataHana::GetSkillExSlotCount(InBladeData.Id);

		for (uint32 i = 0; i < SkillExSlotCount; ++i)
		{
			if (GfDataHana::IsOpenCircuit(InBladeData.Id, GF_HANA_ARTS_ENHANCE_MAX + i))
			{
				if (uint32 EnhanceId = GfDataHana::GetSkillExEnhance(InBladeData.Id, i))
				{
					OutEnhanceIds.Add(EnhanceId);
				}
			}
		}
	}

	return not OutEnhanceIds.IsEmpty();
}

bool GfDataBlade::GetWeaponEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InBladeId)
{
	return GetWeaponEnhance(OutEnhanceIds, GetBladeData(InBladeId));
}

bool GfDataBlade::GetWeaponEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfBladeData& InBladeData)
{
	if (uint32 EnhanceId = GfDataWeapon::GetEnhance(InBladeData.WeaponItemId))
	{
		OutEnhanceIds.Add(EnhanceId);
	}

	return not OutEnhanceIds.IsEmpty();
}

bool GfDataBlade::GetSkillEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InBladeId)
{
	return GetSkillEnhance(OutEnhanceIds, GetBladeData(InBladeId));
}

bool GfDataBlade::GetSkillEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfBladeData& InBladeData)
{
	for (uint32 i = 0; i < GF_BLADE_SKILL_MAX; ++i)
	{
		const GfBladeSkillData& SkillData = InBladeData.Skills[i];

		if (SkillData.Id and SkillData.Level)
		{
			if (uint32 EnhanceId = GfDataBladeSkill::GetEnhance(SkillData.Id, SkillData.Level))
			{
				OutEnhanceIds.Add(EnhanceId);
			}
		}
	}

	return not OutEnhanceIds.IsEmpty();
}

static void FilterEnhanceCondition(mm::InlineVector<uint16, 64>& OutEnhanceIds, bool bInActiveBlade)
{
	if (bInActiveBlade)
	{
		return;
	}

	for (auto Iter = OutEnhanceIds.Iter(); Iter; ++Iter)
	{
		uint32 EnhanceId = *Iter;
		uint32 EffectId = BTL_Enhance_EnhanceEffect(EnhanceId);

		if (BTL_EnhanceEff_Condition(EffectId))
		{
			Iter.RemoveCurrent();
		}
	}
}

bool GfDataBlade::GetEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, uint32 InBladeId, bool bInForceActive)
{
	return GetEnhance(OutEnhanceIds, GetBladeData(InBladeId), bInForceActive);
}

bool GfDataBlade::GetEnhance(mm::InlineVector<uint16, 64>& OutEnhanceIds, const GfBladeData& InBladeData, bool bInForceActive)
{
	mm::InlineVector<uint16, 64> EnhanceIds;

	GetOrbEnhance(EnhanceIds, InBladeData);
	GetSkillEnhance(EnhanceIds, InBladeData);
	GetWeaponEnhance(EnhanceIds, InBladeData);

	bool bActive = bInForceActive or InBladeData.Id == GfDataDriver::GetBladeId(InBladeData.DriverId, NO_INDEX);

	FilterEnhanceCondition(EnhanceIds, bActive);

	for (uint16 EnhanceId : EnhanceIds)
	{
		OutEnhanceIds.Add(EnhanceId);
	}

	return not OutEnhanceIds.IsEmpty();
}

uint32 GfDataBlade::GetArtsEnhance(uint32 InBladeId, uint32 InSlot)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return 0;
	}

	return GfDataHana::GetArtsEnhance(InBladeId, InSlot);
}

int32 GfDataBlade::GetAutoHate(uint32 InBladeId)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return 0;
	}

	return GfDataHana::GetAutoHate(InBladeId);
}

int32 GfDataBlade::GetArtsHate(uint32 InBladeId)
{
	if (not GfDataHana::IsValid(InBladeId))
	{
		return 0;
	}

	return GfDataHana::GetArtsHate(InBladeId);
}

uint32 GfDataBlade::GetEnhanceValue(uint32 InBaseValue, const GfBladeData& InBladeData, uint32 InMulEffectId, uint32 InAddEffectId, bool bInForceActive)
{
	mm::InlineVector<uint16, 64> EnhanceIds;

	GfDataBlade::GetEnhance(EnhanceIds, InBladeData, bInForceActive);

	float Value = InBaseValue;

	for (uint16 EnhanceId : EnhanceIds)
	{
		if (BTL_Enhance_EnhanceEffect(EnhanceId) == InAddEffectId)
		{
			Value += BTL_Enhance_Param1(EnhanceId);
		}
	}

	float ValueRev = 0.0f;

	for (uint16 EnhanceId : EnhanceIds)
	{
		if (BTL_Enhance_EnhanceEffect(EnhanceId) == InMulEffectId)
		{
			ValueRev += BTL_Enhance_Param1(EnhanceId) / 100.f;
		}
	}

	return mm::Math::Trunc(Value + (Value * ValueRev));
}

uint32 GfDataBlade::GetKizunaRingCompleteCount(uint32 InBladeId)
{
	uint32 CompleteCount = 0;

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		const GfBladeAchievementData& AchievementData = GetAchievementData(InBladeId, i);

		if (AchievementData.SetId)
		{
			for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
			{
				if (AchievementData.Quests[j].AchievementId and (AchievementData.Quests[j].Flags & GfBladeAchievementQuestFlag_Clear))
				{
					CompleteCount++;
				}
			}
		}
	}

	return CompleteCount;
}

uint32 GfDataBlade::GetKizunaRingCount(uint32 InBladeId)
{
	uint32 Count = 0;

	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		const GfBladeAchievementData& AchievementData = GetAchievementData(InBladeId, i);

		if (AchievementData.SetId)
		{
			for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
			{
				if (AchievementData.Quests[j].AchievementId)
				{
					Count++;
				}
			}
		}
	}

	return Count;
}

void GfDataBlade::SetKizunaRingComplete(uint32 InBladeId)
{
	GetBladeData(InBladeId).bKizunaRingComplete = true;
}

bool GfDataBlade::IsKizunaRingComplete(uint32 InBladeId)
{
	return GetBladeData(InBladeId).bKizunaRingComplete;
}

uint32 GfDataBlade::GetKizunaLinkKeyLevel(uint32 InBladeId)
{
	if (uint32 KizunaLinkSetId = GetBladeData(InBladeId).KizunaLinkSetId)
	{
		return BTL_Bl_KizunaLinkSet_LinkChNum(KizunaLinkSetId);
	}

	return 0;
}

GfActivateType GfDataBlade::GetActivateType(const GfBladeData& InBladeData)
{
	if (InBladeData.State == GfBladeState_Active)
	{
		if (InBladeData.DriverId)
		{
			return GfActivateType_Party;
		}
		else
		{
			return GfActivateType_Reserve;
		}
	}
	else if (InBladeData.State == GfBladeState_MercenaryTeam)
	{
		return GfActivateType_Mercenary;
	}
	else
	{
		return GfActivateType_Unuse;
	}
}

GfActivateType GfDataBlade::GetActivateType(uint32 InBladeId)
{
	return GetActivateType(GetBladeData(InBladeId));
}

bool GfDataBlade::IsNeedAttributeResource(uint32 InBladeId)
{
	return GfDataHana::IsValid(InBladeId) or IsCommonTemplateBlade(InBladeId) or IsCommonBlade(InBladeId) or IsCommonEnemyBlade(InBladeId);
}

bool GfDataBlade::IsNeedChangeWeapon(uint32 InBladeId)
{
	return InBladeId == GfBladeId_KOS_MOS or IsIraBlade(InBladeId);
}

bool GfDataBlade::IsUnselect(uint32 InBladeId)
{
	return GetBladeData(InBladeId).bUnselect;
}

bool GfDataBlade::IsAttachedParty(uint32 InBladeId)
{
	return GetBladeData(InBladeId).AcquireState != GfBladeAcquireState_Unknown;
}

bool GfDataBlade::IsReleasedRareBlade(uint32 InBladeId)
{
	return GetBladeData(InBladeId).AcquireState == GfBladeAcquireState_Released;
}

bool GfDataBlade::SetActivateUnuse(uint32 InBladeId)
{
	if (IsActivateUnuse(InBladeId))
	{
		return false;
	}

	GfBladeData& BladeData = GetBladeData(InBladeId);
	GfActivateType PrevActivateType = GetActivateType(BladeData);

	if (InBladeId == GfBladeId_Homura)
	{
		if (GfDataDriver::GetBladeSlot(GfDriverId_Rex, GfBladeId_Hikari) != NO_INDEX)
		{
			SetHikariCurrent(true);
		}
	}
	else if (InBladeId == GfBladeId_Hikari)
	{
		if (GfDataDriver::GetBladeSlot(GfDriverId_Rex, GfBladeId_Homura) != NO_INDEX)
		{
			SetHikariCurrent(false);
		}
	}

	bool bWasActive = false;

	if (BladeData.State != GfBladeState_Inactive)
	{
		BladeData.State = GfBladeState_Inactive;

		bWasActive = true;
	}

	uint32 DriverId = GetDriverId(InBladeId);
	uint32 BladeSlot = GetBladeSlot(InBladeId);

	if (GfDataDriver::UnsetBlade(InBladeId))
	{
		if (GfDataDriver::GetActiveBladeSlot(DriverId) == NO_INDEX)
		{
			if (uint32 DummyBladeId = GfDataDriver::GetDummyBladeId(DriverId))
			{
				GfDataBlade::SetActivateReserve(DummyBladeId);
				GfDataDriver::SetBlade(DriverId, DummyBladeId, NO_INDEX);
			}
		}

		if (InBladeId == GfBladeId_Homura and GfDataBlade::GetBladeSlot(GfBladeId_Hikari) == GF_DRIVER_BLADE_SLOT_HIKARI)
		{
			GfDriverData& DriverData = GfDataDriver::GetDriverData(DriverId);

			DriverData.BladeIds[BladeSlot] = GfBladeId_Hikari;
			DriverData.BladeIds[GF_DRIVER_BLADE_SLOT_HIKARI] = 0;

			if (DriverData.ActiveBladeSlot == GF_DRIVER_BLADE_SLOT_HIKARI)
			{
				DriverData.ActiveBladeSlot = BladeSlot;
			}
		}
	}

	if (IsCommonBlade(InBladeId))
	{
		GfGameData& GameData = GfDataManager::GetGameData();

		if (BladeData.MercIndex != NO_INDEX)
		{
			if (GameData.MercCommonBladeIds[BladeData.MercIndex] == InBladeId)
			{
				GameData.MercCommonBladeIds[BladeData.MercIndex] = 0;
			}

			BladeData.MercIndex = NO_INDEX;
		}

		BladeData.AcquireState = GfBladeAcquireState_Unknown;
	}

	GfEventManager::CallBladeActivate(InBladeId, PrevActivateType, GfActivateType_Unuse);

	return bWasActive;
}

bool GfDataBlade::IsActivateUnuse(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return true;
	}

	const GfBladeData& BladeData = GetBladeData(InBladeId);

	return BladeData.State == GfBladeState_Inactive;
}

static bool SetupActivate(uint32 InBladeId)
{
	GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);
	GfActivateType PrevActivateType = GfDataBlade::GetActivateType(BladeData);

	BladeData.State = GfBladeState_Active;

	if (GfDataBlade::IsCommonBlade(InBladeId))
	{
		GfGameData& GameData = GfDataManager::GetGameData();
		uint32 ReserveMax = GfDataMercenaries::GetReserveMax();

		if (not mm::Algo::Any(GameData.MercCommonBladeIds, GameData.MercCommonBladeIds + ReserveMax, InBladeId))
		{
			uint32 FreeIndex = mm::Algo::IndexOf(GameData.MercCommonBladeIds, GameData.MercCommonBladeIds + ReserveMax, 0);

			if (FreeIndex != NO_INDEX)
			{
				BladeData.MercIndex = FreeIndex;
				GameData.MercCommonBladeIds[FreeIndex] = InBladeId;
			}
		}
	}

	BladeData.AcquireState = GfBladeAcquireState_Acquired;
	BladeData.bUnselect = false;

	GfActivateType NewActivateType = GfDataBlade::GetActivateType(BladeData);

	if (PrevActivateType == GfActivateType_Unuse and NewActivateType != GfActivateType_Unuse)
	{
		GfEventManager::CallBladeEnable(InBladeId);
		GfEventManager::CallBladeActivate(InBladeId, PrevActivateType, NewActivateType);
	}

	return PrevActivateType != NewActivateType;
}

bool GfDataBlade::SetActivateReserve(uint32 InBladeId)
{
	if (IsActivateReserve(InBladeId))
	{
		return false;
	}

	uint32 DriverId = GetDriverId(InBladeId);
	uint32 BladeSlot = GetBladeSlot(InBladeId);

	if (GfDataDriver::UnsetBlade(InBladeId))
	{
		uint32 DummyBladeId = GfDataDriver::GetDummyBladeId(DriverId);

		if (DummyBladeId)
		{
			GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

			if (DriverDataAcc.GetActiveBladeSlot() == NO_INDEX)
			{
				GfDataDriver::SetBlade(DriverId, DummyBladeId, NO_INDEX);
			}
		}

		if (InBladeId == GfBladeId_Homura and GetBladeSlot(GfBladeId_Hikari) == GF_DRIVER_BLADE_SLOT_HIKARI)
		{
			GfDriverData& DriverData = GfDataDriver::GetDriverData(DriverId);

			DriverData.BladeIds[BladeSlot] = GfBladeId_Hikari;
			DriverData.BladeIds[GF_DRIVER_BLADE_SLOT_HIKARI] = 0;
		}
	}

	return SetupActivate(InBladeId);
}

bool GfDataBlade::IsActivateReserve(uint32 InBladeId)
{
	const GfBladeData& BladeData = GetBladeData(InBladeId);

	if (BladeData.State != GfBladeState_Active)
	{
		return false;
	}

	if (not BladeData.DriverId)
	{
		return true;
	}

	uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(BladeData.DriverId);

	return PartyIndex != NO_INDEX and PartyIndex >= GF_PARTY_ACTIVE_MAX;
}

bool GfDataBlade::IsActivateParty(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return false;
	}

	const GfBladeData& BladeData = GetBladeData(InBladeId);

	if (BladeData.State != GfBladeState_Active)
	{
		return false;
	}

	uint32 PartyIndex = GfDataParty::GetDriverPartyIndex(BladeData.DriverId);

	return PartyIndex < GF_PARTY_ACTIVE_MAX;
}

bool GfDataBlade::SetActivateDriver(uint32 InBladeId, uint32 InBladeSlot, uint32 InDriverId, uint32 InBladeSlotCount)
{
	if (InBladeId == GfBladeId_Homura)
	{
		if (not InDriverId)
		{
			InDriverId = GfDriverId_Rex;
		}

		if (GfDataDriver::GetBladeSlot(InDriverId, GfBladeId_Hikari) == NO_INDEX)
		{
			SetHikariCurrent(false);
		}
	}
	else if (InBladeId == GfBladeId_Hikari)
	{
		if (not InDriverId)
		{
			InDriverId = GfDriverId_Rex;
		}

		if (GfDataDriver::GetBladeSlot(InDriverId, GfBladeId_Homura) == NO_INDEX)
		{
			SetHikariCurrent(true);
		}
		else
		{
			InBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
		}
	}

	if (InBladeId == GfBladeId_Homura)
	{
		uint32 HikariBladeSlot = GetBladeSlot(GfBladeId_Hikari);

		if (HikariBladeSlot < GF_DRIVER_BLADE_SLOT_MAX)
		{
			GfDriverData& DriverData = GfDataDriver::GetDriverData(InDriverId);

			DriverData.BladeIds[HikariBladeSlot] = 0;
			DriverData.BladeIds[GF_DRIVER_BLADE_SLOT_HIKARI] = GfBladeId_Hikari;

			if (DriverData.ActiveBladeSlot == HikariBladeSlot)
			{
				DriverData.ActiveBladeSlot = GF_DRIVER_BLADE_SLOT_HIKARI;
			}
		}
	}

	SetupActivate(InBladeId);

	if (InDriverId and IsFreeEngage(InBladeId))
	{
		SetCreatorDriverId(InBladeId, InDriverId);
	}

	uint32 CreatorDriverId = GetCreatorDriverId(InBladeId);

	if (not InDriverId)
	{
		InDriverId = CreatorDriverId;
	}
	else if (not CreatorDriverId)
	{
		SetCreatorDriverId(InBladeId, InDriverId);
	}

	if (not InDriverId)
	{
		InDriverId = GfDriverId_Rex;
	}

	if (InBladeId == GfDataDriver::GetBladeId(InDriverId, InBladeSlot))
	{
		if (not GetDriverId(InBladeId))
		{
			SetDriverId(InBladeId, InDriverId);
		}

		return false;
	}

	if (InBladeSlotCount > 0
		and not mm::OneOf(InBladeId, GfBladeId_Homura, GfBladeId_Hikari, GfBladeId_Pneuma))
	{
		if (InBladeSlot == NO_INDEX)
		{
			uint32 BladeCount = 0;

			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				if (GfDataDriver::GetBladeId(InDriverId, i))
				{
					BladeCount++;
				}
			}

			if (BladeCount >= InBladeSlotCount)
			{
				return true;
			}
		}
		else if (InBladeSlot >= InBladeSlotCount and InBladeSlot < GF_DRIVER_BLADE_SLOT_MAX)
		{
			return true;
		}
	}

	GfDriverData& DriverData = GfDataDriver::GetDriverData(InDriverId);

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		uint32 BladeId = DriverData.BladeIds[i];

		if (IsDummyBlade(BladeId))
		{
			GfDataDriver::UnsetBlade(GfDataDriver::GetDummyBladeId(InDriverId));

			break;
		}
	}

	InBladeSlot = GfDataDriver::GetRuleBladeSlot(InDriverId, InBladeId, InBladeSlot);

	if (InBladeSlot < GF_DRIVER_BLADE_SLOT_MAX)
	{
		if (InBladeSlot < 2 and GfDataDriver::GetBladeId(InDriverId, InBladeSlot))
		{
			if (not GfDataDriver::GetBladeId(InDriverId, 2))
			{
				if (InBladeSlotCount and InBladeSlotCount <= 2 and DriverData.BladeIds[1])
				{
					GfDataDriver::UnsetBlade(DriverData.BladeIds[1]);
				}
				else
				{
					DriverData.BladeIds[2] = DriverData.BladeIds[1];
					DriverData.BladeIds[1] = 0;
				}
			}

			if (InBladeSlot == 0 and not GfDataDriver::GetBladeId(InDriverId, 1))
			{
				DriverData.BladeIds[1] = DriverData.BladeIds[0];
				DriverData.BladeIds[0] = 0;
			}
		}

		if (not GfDataDriver::IsEmptyBladeSlot(InDriverId, InBladeId, InBladeSlot))
		{
			for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
			{
				if (GfDataDriver::IsEmptyBladeSlot(InDriverId, InBladeId, i))
				{
					InBladeSlot = i;

					break;
				}
			}
		}
	}

	for (uint32 i = 0; i < GfDataDriver::GetBladeSlotCount(InDriverId); ++i)
	{
		if (i != InBladeSlot)
		{
			if (InBladeId == GfDataDriver::GetBladeId(InDriverId, i))
			{
				DriverData.BladeIds[i] = 0;
			}
		}
	}

	if (GetDriverId(InBladeId))
	{
		GfDataDriver::UnsetBlade(InBladeId);
	}

	if (not GfDataDriver::IsEmptyBladeSlot(InDriverId, InBladeId, InBladeSlot))
	{
		bool bMoved = false;

		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
		{
			if (i != InBladeSlot and not DriverData.BladeIds[i])
			{
				DriverData.BladeIds[i] = DriverData.BladeIds[InBladeSlot];

				bMoved = true;

				break;
			}
		}

		if (not bMoved)
		{
			if (not GfDataDriver::LeaveOneCommonBlade(InDriverId)
				and not GfDataDriver::LeaveOneRareBlade(InDriverId)
				and not GfDataDriver::LeaveOneScenarioBlade(InDriverId))
			{
				return false;
			}
		}
	}

	if (InBladeSlot != NO_INDEX and GfDataDriver::IsEmptyBladeSlot(InDriverId, InBladeId, InBladeSlot))
	{
		return GfDataDriver::SetBlade(InDriverId, InBladeId, InBladeSlot);
	}

	for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX; ++i)
	{
		if (not GfDataDriver::GetBladeId(InDriverId, i))
		{
			return GfDataDriver::SetBlade(InDriverId, InBladeId, i);
		}
	}

	if (InBladeSlot != NO_INDEX)
	{
		return GfDataDriver::SetBlade(InDriverId, InBladeId, InBladeSlot);
	}

	return false;
}

bool GfDataBlade::IsActivateDriver(uint32 InBladeId)
{
	return GetBladeData(InBladeId).DriverId != 0;
}

bool GfDataBlade::SetActivateMercenaryTeam(uint32 InBladeId)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);

	BladeData.State = GfBladeState_MercenaryTeam;

	return true;
}

bool GfDataBlade::IsActivateMercenaryTeam(uint32 InBladeId)
{
	if (not InBladeId)
	{
		return true;
	}

	const GfBladeData& BladeData = GetBladeData(InBladeId);

	return BladeData.State == GfBladeState_MercenaryTeam;
}

void GfDataBlade::ResetAttachedParty(uint32 InBladeId)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);

	BladeData.AcquireState = GfBladeAcquireState_Released;

	if (IsRareBlade(InBladeId))
	{
		BladeData.WeaponItemId = GetDefaultWeaponId(InBladeId);
	}
}

void GfDataBlade::SetFavorite(uint32 InBladeId, bool bInEnable)
{
	GetBladeData(InBladeId).Favorite = bInEnable ? 1 : 0;
}

bool GfDataBlade::IsFavorite(uint32 InBladeId)
{
	return GetBladeData(InBladeId).Favorite != 0;
}

bool GfDataBlade::IsExtraPart(uint32 InBladeId, uint32 InIndex)
{
	return IsExtraPart(GetBladeData(InBladeId), InIndex);
}

bool GfDataBlade::IsExtraPart(const GfBladeData& InBladeData, uint32 InIndex)
{
	if (mm::Bit::Test(InBladeData.ExtraPartDispBitmap, InIndex))
	{
		return true;
	}

	return InBladeData.bExtraParts[InIndex];
}

bool GfDataBlade::IsFreeEngage(uint32 InBladeId)
{
	if (CHR_Bl->IsValidRowId(InBladeId))
	{
		return CHR_Bl_FreeEngage(InBladeId);
	}
	else
	{
		return false;
	}
}

bool GfDataBlade::IsReleaseLock(uint32 InBladeId)
{
	return GetBladeData(InBladeId).bReleaseLock;
}

void GfDataBlade::SetEnableEngageRex(uint32 InBladeId, bool bInEnable)
{
	GetBladeData(InBladeId).bEnableEngageRex = bInEnable;
}

bool GfDataBlade::IsEnableEngageRex(uint32 InBladeId)
{
	return GetBladeData(InBladeId).bEnableEngageRex;
}

bool GfDataBlade::IsMatchIdeaAttribute(uint32 InBladeId, GfIdea InIdea)
{
	GfAttribute Attribute = GetAttribute(InBladeId);

	switch (Attribute)
	{
		case GfAttribute_Fire:
		case GfAttribute_Water:
			return InIdea == GfIdea_Bravery;
		case GfAttribute_Wind:
		case GfAttribute_Ice:
			return InIdea == GfIdea_Truth;
		case GfAttribute_Earth:
		case GfAttribute_Volt:
			return InIdea == GfIdea_Compassion;
		case GfAttribute_Light:
		case GfAttribute_Dark:
			return InIdea == GfIdea_Justice;
	}

	return false;
}

bool GfDataBlade::IsDisableHomuraHikari(uint32 InBladeId)
{
	if (GfDataParty::IsExistBlade(GfBladeId_Homura) != GfDataParty::IsExistBlade(GfBladeId_Hikari))
	{
		return false;
	}

	if (InBladeId == GfBladeId_Homura and IsHikariCurrent())
	{
		return true;
	}

	if (InBladeId == GfBladeId_Hikari and not IsHikariCurrent())
	{
		return true;
	}

	return false;
}

void GfDataBlade::SetHikariCurrent(bool bInEnable)
{
	GfDataManager::GetGameData().bHikariCurrent = bInEnable;
}

bool GfDataBlade::IsHikariCurrent()
{
	return IsHikariCurrent(GfDataManager::GetGameData());
}

bool GfDataBlade::IsHikariCurrent(const GfGameData& InGameData)
{
	return InGameData.bHikariCurrent;
}

void GfDataBlade::SetMomoImaginaryCurrent(bool bInEnable)
{
	GfDataManager::GetGameData().bMomoImaginaryCurrent = bInEnable;
}

bool GfDataBlade::IsMomoImaginaryCurrent()
{
	return GfDataManager::GetGameData().bMomoImaginaryCurrent;
}

bool GfDataBlade::IsDisableMomo(uint32 InBladeId)
{
	if (InBladeId == GfBladeId_Momo)
	{
		return IsMomoImaginaryCurrent();
	}
	else if (InBladeId == GfBladeId_MomoImaginary)
	{
		return not IsMomoImaginaryCurrent();
	}

	return false;
}

bool GfDataBlade::IsPneumaNameHikari()
{
	return IsPneumaNameHikari(GfDataManager::GetGameData());
}

void GfDataBlade::SetPneumaNameHikari(bool bInEnable)
{
	GfDataFlags::Set(GfFlag1_PneumaNameHikari, bInEnable);
}

bool GfDataBlade::IsPneumaNameHikari(const GfGameData& InGameData)
{
	return GfDataFlags::Get(InGameData.Flags, GfFlag1_PneumaNameHikari);
}

void GfDataBlade::SetUnselect(uint32 InBladeId, bool bInEnable)
{
	GetBladeData(InBladeId).bUnselect = bInEnable;

	GfEventManager::CallBladeUnselect(InBladeId, bInEnable);
}

uint32 GfDataBlade::GetBladeByWeaponType(uint32 InWeaponTypeId, uint32 InDriverId)
{
	if (not InWeaponTypeId)
	{
		return 0;
	}

	switch (InWeaponTypeId)
	{
		case GfWeaponTypeId_HanaShield:
		{
			return GfBladeId_HanaJS;
		}
		case GfWeaponTypeId_HanaArms:
		{
			return GfBladeId_HanaJK;
		}
		case GfWeaponTypeId_HanaSaber:
		{
			return GfBladeId_HanaJD;
		}
		case GfWeaponTypeId_Broadsword:
		{
			return GfBladeId_RexDummy;
		}
		case GfWeaponTypeId_Nodachi:
		{
			switch (InDriverId)
			{
				case GfDriverId_Shin_Pc:
					return GfBladeId_ShinDummy_Pc;
				case GfDriverId_Shin_Challenge:
					return GfBladeId_ShinDummy_Challenge;
				default:
					return GfBladeId_ShinDummy;
			}
		}
	}

	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		if (uint32 BladeId = GetBladeId(i))
		{
			if (GetWeaponTypeId(BladeId) == InWeaponTypeId)
			{
				return BladeId;
			}
		}
	}

	return 0;
}

uint32 GfDataBlade::GetChipWeapon(uint32 InBladeId, uint32 InChipItemId)
{
	uint32 WeaponTypeId = GetWeaponTypeId(InBladeId);

	if (not WeaponTypeId)
	{
		return 0;
	}

	return ITM_PcWpnChip_CreateWpn(InChipItemId, WeaponTypeId - 1);
}

void GfDataBlade::SetUICommonBlade(const GfBladeData& InBladeData, uint32 InBladeId)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);

	BladeData = InBladeData;
	BladeData.Id = InBladeId;
}

GfBladeAchievementData& GfDataBlade::GetAchievementData(GfBladeData& InBladeData, uint32 InLine)
{
	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex);

	switch (AchievementType)
	{
		case GfBladeAchievementType_Art:
			return InBladeData.ArtsAchievements[AchievementIndex];
		case GfBladeAchievementType_Skill:
			return InBladeData.SkillAchievements[AchievementIndex];
		case GfBladeAchievementType_FieldSkill:
			return InBladeData.FieldSkillAchievements[AchievementIndex];
		case GfBladeAchievementType_Key:
			return InBladeData.KeyAchievement;
		default:
			MM_UNREACHABLE();
	}
}

GfBladeAchievementData& GfDataBlade::GetAchievementData(uint32 InBladeId, uint32 InLine)
{
	return GetAchievementData(GetBladeData(InBladeId), InLine);
}

uint32 GfDataBlade::GetAchievementId(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	const GfBladeAchievementData& AchievementData = GetAchievementData(InBladeId, InLine);

	if (AchievementData.SetId)
	{
		return AchievementData.Quests[InLevel - 1].AchievementId;
	}

	return 0;
}

void GfDataBlade::SetAchievementLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);
	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex);

	switch (AchievementType)
	{
		case GfBladeAchievementType_Art:
		{
			GfBladeArtData& ArtsData = BladeData.Arts[AchievementIndex];

			ArtsData.Level = InLevel;

			if (InLevel == 0)
			{
				ArtsData.AchievementReleaseLevel = 0;
			}

			break;
		}
		case GfBladeAchievementType_Skill:
		{
			GfBladeSkillData& SkillData = BladeData.Skills[AchievementIndex];

			SkillData.Level = InLevel;

			if (InLevel == 0)
			{
				SkillData.AchievementReleaseLevel = 0;
			}

			break;
		}
		case GfBladeAchievementType_FieldSkill:
		{
			GfBladeSkillData& FieldSkillData = BladeData.FieldSkills[AchievementIndex];

			FieldSkillData.Level = InLevel;

			if (InLevel == 0)
			{
				FieldSkillData.AchievementReleaseLevel = 0;
			}

			break;
		}
	}
}

bool GfDataBlade::SetAchievementReleaseLevel(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);
	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex);

	switch (AchievementType)
	{
		case GfBladeAchievementType_Art:
		{
			GfBladeArtData& ArtsData = BladeData.Arts[AchievementIndex];

			if (ArtsData.AchievementReleaseLevel < InLevel)
			{
				ArtsData.AchievementReleaseLevel = InLevel;
				ArtsData.Level = mm::Math::Min(ArtsData.Level + 1, ArtsData.LevelMax);

				return true;
			}

			break;
		}
		case GfBladeAchievementType_Skill:
		{
			GfBladeSkillData& SkillData = BladeData.Skills[AchievementIndex];

			if (SkillData.AchievementReleaseLevel < InLevel)
			{
				SkillData.AchievementReleaseLevel = InLevel;
				SkillData.Level = mm::Math::Min(SkillData.Level + 1, SkillData.LevelMax);

				return true;
			}

			break;
		}
		case GfBladeAchievementType_FieldSkill:
		{
			GfBladeSkillData& FieldSkillData = BladeData.FieldSkills[AchievementIndex];

			if (FieldSkillData.AchievementReleaseLevel < InLevel)
			{
				FieldSkillData.AchievementReleaseLevel = InLevel;
				FieldSkillData.Level = mm::Math::Min(FieldSkillData.Level + 1, FieldSkillData.LevelMax);

				return true;
			}

			break;
		}
		case GfBladeAchievementType_Key:
		{
			if (BladeData.KeyAchievementReleaseLevel < InLevel)
			{
				BladeData.KeyAchievementReleaseLevel = InLevel;

				return true;
			}

			break;
		}
		default:
		{
			MM_UNREACHABLE();
		}
	}

	return false;
}

uint32 GfDataBlade::GetAchievementReleaseLevel(uint32 InBladeId, uint32 InLine)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);
	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex);

	switch (AchievementType)
	{
		case GfBladeAchievementType_Art:
			return BladeData.Arts[AchievementIndex].AchievementReleaseLevel;
		case GfBladeAchievementType_Skill:
			return BladeData.Skills[AchievementIndex].AchievementReleaseLevel;
		case GfBladeAchievementType_FieldSkill:
			return BladeData.FieldSkills[AchievementIndex].AchievementReleaseLevel;
		case GfBladeAchievementType_Key:
			return BladeData.KeyAchievementReleaseLevel;
		default:
			MM_UNREACHABLE();
	}
}

bool GfDataBlade::IsAchievementComplete(uint32 InBladeId)
{
	for (uint32 i = 0; i < GF_BLADE_ACHIEV_LINE_MAX; ++i)
	{
		const GfBladeAchievementData& AchievementData = GetAchievementData(InBladeId, i);

		for (uint32 j = 0; j < GF_BLADE_ACHIEV_LEVEL_MAX; ++j)
		{
			if (AchievementData.Quests[j].QuestHandle and not (AchievementData.Quests[j].Flags & GfBladeAchievementQuestFlag_Clear))
			{
				return false;
			}
		}
	}

	return true;
}

ui::Str GfDataBlade::GetTaskTitleMessage(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	const GfBladeAchievementData& AchievementData = GetAchievementData(InBladeId, InLine);
	const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[InLevel - 1];

	if (not AchievementQuestData.QuestHandle)
	{
		return ui::Str();
	}

	return GfDataQuest::GetTaskLogText(GfDataQuest::GetNextQuestA(AchievementQuestData.QuestHandle), 0);
}

ui::Str GfDataBlade::GetTaskSkillMessage(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	GfBladeData& BladeData = GetBladeData(InBladeId);
	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	GfDataAchievement::GetType(InLine, AchievementType, AchievementIndex);

	if (AchievementType == GfBladeAchievementType_Art)
	{
		return ui::Str(btl_arts_bl_ms, BTL_Arts_Bl_Name(BladeData.Arts[AchievementIndex].Id));
	}
	else if (AchievementType == GfBladeAchievementType_Skill)
	{
		return ui::Str(btl_skill_bl_name, BTL_Skill_Bl_Name(BladeData.Skills[AchievementIndex].Id));
	}
	else if (AchievementType == GfBladeAchievementType_FieldSkill)
	{
		if (uint32 FieldSkillId = BladeData.FieldSkills[AchievementIndex].Id)
		{
			return ui::Str(fld_fieldskilltxt, FLD_FieldSkillList_Name(FieldSkillId));
		}
	}
	else if (AchievementType == GfBladeAchievementType_Key)
	{
		return ui::Str(fld_achievementtxt, 1);
	}

	return ui::Str();
}

ui::Str GfDataBlade::GetTaskResultMessage(uint32 InBladeId, uint32 InLine, uint32 InLevel)
{
	const GfBladeAchievementData& AchievementData = GetAchievementData(InBladeId, InLine);
	const GfBladeAchievementQuestData& AchievementQuestData = AchievementData.Quests[InLevel - 1];

	if (not AchievementQuestData.QuestHandle)
	{
		return ui::Str();
	}

	return GfDataQuest::GetResultTextA(AchievementQuestData.QuestHandle);
}

bool GfDataBlade::IsNoMapRev(uint32 InBladeId)
{
	if (CHR_Bl->IsValidRowId(InBladeId))
	{
		return CHR_Bl_NoMapRev(InBladeId);
	}
	else
	{
		return false;
	}
}

bool GfDataBlade::IsIraBlade(uint32 InBladeId)
{
	switch (InBladeId)
	{
		case GfBladeId_Yoshitsune:
		case GfBladeId_Benkei:
		case GfBladeId_Satahiko:
		case GfBladeId_Kamui:
		case GfBladeId_Ragou:
		case GfBladeId_Ootsuchi:
		case GfBladeId_Zantetsu:
			return true;
	}

	return false;
}

uint32 GfDataBlade::GetFavorite(uint32 InBladeId, GfFavoriteType InType)
{
	const GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);

	switch (InType)
	{
		case GfFavoriteType_Category1:
			return BladeData.Favorites[0].Category;
		case GfFavoriteType_Category2:
			return BladeData.Favorites[1].Category;
		case GfFavoriteType_Item1:
			return BladeData.Favorites[0].Item;
		case GfFavoriteType_Item2:
			return BladeData.Favorites[1].Item;
	}

	return 0;
}

bool GfDataBlade::IsFavoriteCategory(uint32 InBladeId, uint32 InItemId)
{
	if (not InBladeId)
	{
		return false;
	}

	if (not InItemId)
	{
		return false;
	}

	uint32 Category = GfDataItem::GetCategory(InItemId);

	return mm::OneOf(Category, GetFavorite(InBladeId, GfFavoriteType_Category1), GetFavorite(InBladeId, GfFavoriteType_Category2));
}

bool GfDataBlade::IsFavoriteItem(uint32 InBladeId, uint32 InItemId)
{
	if (not InBladeId)
	{
		return false;
	}

	if (not InItemId)
	{
		return false;
	}

	return mm::OneOf(InItemId, GetFavorite(InBladeId, GfFavoriteType_Item1), GetFavorite(InBladeId, GfFavoriteType_Item2));
}

bool GfDataBlade::IsFavoriteKnown(uint32 InBladeId, GfFavoriteType InType)
{
	const GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);

	switch (InType)
	{
		case GfFavoriteType_Category1:
			return BladeData.Favorites[0].CategoryKnown != 0;
		case GfFavoriteType_Category2:
			return BladeData.Favorites[1].CategoryKnown != 0;
		case GfFavoriteType_Item1:
			return BladeData.Favorites[0].ItemKnown != 0;
		case GfFavoriteType_Item2:
			return BladeData.Favorites[1].ItemKnown != 0;
	}

	return false;
}

void GfDataBlade::SetFavoriteItemKnown(uint32 InBladeId, uint32 InItemId)
{
	if (not InBladeId)
	{
		return;
	}

	if (not InItemId)
	{
		return;
	}

	if (InBladeId == GfBladeId_Homura)
	{
		if (IsHikariCurrent())
		{
			return;
		}
	}
	else if (InBladeId == GfBladeId_Hikari)
	{
		if (not IsHikariCurrent())
		{
			return;
		}
	}
	else if (IsDisableMomo(InBladeId))
	{
		return;
	}

	GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);
	uint32 ItemCategory = GfDataItem::GetCategory(InItemId);

	if (BladeData.Favorites[0].Category == ItemCategory)
	{
		BladeData.Favorites[0].CategoryKnown = 1;
	}

	if (BladeData.Favorites[1].Category == ItemCategory)
	{
		BladeData.Favorites[1].CategoryKnown = 1;
	}

	if (BladeData.Favorites[0].Item == InItemId)
	{
		BladeData.Favorites[0].ItemKnown = 1;
	}

	if (BladeData.Favorites[1].Item == InItemId)
	{
		BladeData.Favorites[1].ItemKnown = 1;
	}
}
