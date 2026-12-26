#include "GfMenuMissionAdapter.h"

#include "GfBdat_MNU_Msg_Attr.h"
#include "GfBdat_MNU_Msg_Gender.h"
#include "GfBdat_MNU_Msg_Mercenaries.h"
#include "GfBdat_MNU_Msg_Race.h"
#include "GfBdat_MNU_Msg_Weapon_Type.h"
#include "GfBdat_MSG_itm_pcwpntype_ms.h"
#include "GfBdat_MSG_menu_attr_ms.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfDataBladeArts.h"
#include "GfDataFieldSkill.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfGameMercenaries.h"
#include "GfMenuBladeList.h"
#include "GfMenuIdList.h"
#include "GfMenuMissionList.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"
#include "GfTime.h"

#include "mm/Time.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

class GfMenuMissionIdListConverter : public IGfMenuMissionConverter
{
public:
	MM_RTTI_CHILD(GfMenuMissionIdListConverter, IGfMenuMissionConverter);

	virtual uint32 GetMissionId() override
	{
		if (Index >= List->GetSize())
		{
			return 0;
		}

		return List->GetId(Index, true);
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = 0;
};

class GfMenuMissionListConverter : public IGfMenuMissionConverter
{
public:
	MM_RTTI_CHILD(GfMenuMissionListConverter, IGfMenuMissionConverter);

	virtual uint32 GetMissionId() override
	{
		if (Index >= List->GetSize())
		{
			return 0;
		}

		return List->GetContents(Index).Id;
	}

	mm::Ref<GfMenuMissionList> List;
	uint32 Index = 0;
};

class GfMenuMissionReferenceConverter : public IGfMenuMissionConverter
{
public:
	MM_RTTI_CHILD(GfMenuMissionReferenceConverter, IGfMenuMissionConverter);

	virtual uint32 GetMissionId() override
	{
		return NumberRef->GetValue();
	}

	mm::Ref<GfMenuReferenceNumber> NumberRef;
};

class GfMenuMissionReferenceMissionConverter : public IGfMenuMissionConverter
{
public:
	MM_RTTI_CHILD(GfMenuMissionReferenceMissionConverter, IGfMenuMissionConverter);

	virtual uint32 GetMissionId() override
	{
		return GfMenuReference::GetMissionId();
	}
};

enum MissionState : uint8
{
	MissionState_Ready,
	MissionState_Active,
	MissionState_Reward,
	MissionState_Complete,
};

static uint32 GetMissionState(uint32 InMissionId, bool bInWithParty)
{
	uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(InMissionId);

	if (not TeamId and bInWithParty and GfDataMercenaries::IsMissionOrderParty(InMissionId))
	{
		return MissionState_Active;
	}

	if (TeamId)
	{
		if (GfDataMercenaries::IsTeamStateReward(TeamId))
		{
			return MissionState_Reward;
		}
		else
		{
			return MissionState_Active;
		}
	}

	if (GfDataMercenaries::IsMissionComplete(InMissionId))
	{
		return MissionState_Complete;
	}

	return MissionState_Ready;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::Create(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, uint32 InMissionId, bool bInAutoUpdate)
{
	bool (GfMenuMissionAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuMissionAdapterMode_Text_Name:
			Callback = &GfMenuMissionAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMissionAdapterMode_Text_Summary:
			Callback = &GfMenuMissionAdapter::Update_Text_Summary;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMissionAdapterMode_Text_Summary2:
			Callback = &GfMenuMissionAdapter::Update_Text_Summary2;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMissionAdapterMode_Img_CategoryIcon:
			Callback = &GfMenuMissionAdapter::Update_Img_CategoryIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMissionAdapterMode_Time_Duration:
			Callback = &GfMenuMissionAdapter::Update_Time_Duration;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		case GfMenuMissionAdapterMode_Time_Remaining:
			Callback = &GfMenuMissionAdapter::Update_Time_Remaining;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		case GfMenuMissionAdapterMode_Num_RewardMoney:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardMoney;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_RewardMoneyBonus:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardMoneyBonus;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_RewardExp:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardExp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_EXP_MAX;
			break;
		case GfMenuMissionAdapterMode_Text_RewardZone:
			Callback = &GfMenuMissionAdapter::Update_Text_RewardZone;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMissionAdapterMode_Num_RewardDevelopPoints:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardDevelopPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DEVELOP_POINT_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_RewardDevelopPointsBonus:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardDevelopPointsBonus;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DEVELOP_POINT_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_RewardTrustPoints:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardTrustPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_TRUST_POINT_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_RewardMercPoints:
			Callback = &GfMenuMissionAdapter::Update_Num_RewardMercPoints;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_POINT_MAX;
			break;
		case GfMenuMissionAdapterMode_Text_FieldSkill:
			Callback = &GfMenuMissionAdapter::Update_Text_FieldSkill;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMissionAdapterMode_Text_Condition:
			Callback = &GfMenuMissionAdapter::Update_Text_Condition;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMissionAdapterMode_Img_ConditionIcon:
			Callback = &GfMenuMissionAdapter::Update_Img_ConditionIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMissionAdapterMode_Num_ConditionParam:
			Callback = &GfMenuMissionAdapter::Update_Num_ConditionParam;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuMissionAdapterMode_Num_ConditionLevel:
			Callback = &GfMenuMissionAdapter::Update_Num_ConditionLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9;
			break;
		case GfMenuMissionAdapterMode_Num_ConditionBladeMax:
			Callback = &GfMenuMissionAdapter::Update_Num_ConditionBladeMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_TEAM_BLADE_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_ConditionBladeCount:
			Callback = &GfMenuMissionAdapter::Update_Num_ConditionBladeCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 144;
			break;
		case GfMenuMissionAdapterMode_Img_ConditionCheckIcon:
			Callback = &GfMenuMissionAdapter::Update_Img_ConditionCheckIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMissionAdapterMode_Disp_ConditionCheck:
			Callback = &GfMenuMissionAdapter::Update_Disp_ConditionCheck;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMissionAdapterMode_Img_TeamIcon:
			Callback = &GfMenuMissionAdapter::Update_Img_TeamIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMissionAdapterMode_Img_PartyIcon:
			Callback = &GfMenuMissionAdapter::Update_Img_PartyIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMissionAdapterMode_Img_StateIcon:
			Callback = &GfMenuMissionAdapter::Update_Img_StateIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMissionAdapterMode_Disp_New:
			Callback = &GfMenuMissionAdapter::Update_Disp_New;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMissionAdapterMode_Disp_Progress:
			Callback = &GfMenuMissionAdapter::Update_Disp_Progress;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMissionAdapterMode_Disp_FieldSkill:
			Callback = &GfMenuMissionAdapter::Update_Disp_FieldSkill;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMissionAdapterMode_Num_MemberFieldSkillLevel:
			Callback = &GfMenuMissionAdapter::Update_Num_MemberFieldSkillLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 0;
			break;
		case GfMenuMissionAdapterMode_Time_Original:
			Callback = &GfMenuMissionAdapter::Update_Time_Original;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		case GfMenuMissionAdapterMode_Time_Adjusted:
			Callback = &GfMenuMissionAdapter::Update_Time_Adjusted;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		case GfMenuMissionAdapterMode_Num_FieldSkillLevelCount:
			Callback = &GfMenuMissionAdapter::Update_Num_FieldSkillLevelCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99 * GF_MERC_TEAM_BLADE_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_FieldSkillBladeCount:
			Callback = &GfMenuMissionAdapter::Update_Num_FieldSkillBladeCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_TEAM_BLADE_MAX;
			break;
		case GfMenuMissionAdapterMode_Num_FieldSkillBladeMax:
			Callback = &GfMenuMissionAdapter::Update_Num_FieldSkillBladeMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_TEAM_BLADE_MAX;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuMissionAdapter* Adapter = mm::New<GfMenuMissionAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->MissionId = InMissionId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, IGfMenuMissionConverter* InConverter, bool bInAutoUpdate)
{
	GfMenuMissionAdapter* Adapter = Create(InObjHandle, InMode, InConverter->GetMissionId(), bInAutoUpdate);

	if (Adapter)
	{
		Adapter->Converter = InConverter;
	}
	else
	{
		mm::Delete(GfMem_Program, InConverter);
	}

	return Adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, GfMenuBladeList* InBladeList, bool bInAutoUpdate)
{
	GfMenuMissionIdListConverter* Converter = mm::New<GfMenuMissionIdListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	GfMenuMissionAdapter* Adapter = CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);

	if (Adapter and InBladeList)
	{
		Adapter->BladeList = InBladeList;
	}

	return Adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromMissionList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuMissionList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	GfMenuMissionListConverter* Converter = mm::New<GfMenuMissionListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuReferenceNumber* InNumberRef, bool bInAutoUpdate)
{
	GfMenuMissionReferenceConverter* Converter = mm::New<GfMenuMissionReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->NumberRef = InNumberRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromReferenceMission(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, bool bInAutoUpdate)
{
	GfMenuMissionReferenceMissionConverter* Converter = mm::New<GfMenuMissionReferenceMissionConverter>(MM_TAG_ALLOC(GfMem_Program));

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromBladeList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, uint32 InMissionId, GfMenuBladeList* InList, bool bInAutoUpdate)
{
	GfMenuMissionAdapter* Adapter = Create(InObjHandle, InMode, InMissionId, bInAutoUpdate);

	if (Adapter)
	{
		Adapter->BladeList = InList;
	}

	return Adapter;
}

GfMenuMissionAdapter* GfMenuMissionAdapter::CreateFromReferenceMissionBladeList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuBladeList* InList, bool bInAutoUpdate)
{
	GfMenuMissionReferenceMissionConverter* Converter = mm::New<GfMenuMissionReferenceMissionConverter>(MM_TAG_ALLOC(GfMem_Program));
	GfMenuMissionAdapter* Adapter = CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);

	if (Adapter)
	{
		Adapter->BladeList = InList;
	}

	return Adapter;
}

GfMenuMissionAdapter::GfMenuMissionAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuMissionAdapter::~GfMenuMissionAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuMissionAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewMissionId = Converter->GetMissionId();

		if (MissionId != NewMissionId)
		{
			MissionId = NewMissionId;

			SetUpdate();
		}
	}

	uint32 NewMissionState = GetMissionState(MissionId, false);

	if (MissionState != NewMissionState)
	{
		MissionState = NewMissionState;

		SetUpdate();
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (MissionId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuMissionAdapter::SetIndex(uint32 InIndex)
{
	Index = InIndex;
}

bool GfMenuMissionAdapter::Update_Text_Name()
{
	ui::Str Text = GfDataMercenaries::GetMissionTitle(MissionId);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuMissionAdapter::Update_Text_Summary()
{
	uint32 Status = GetMissionState(MissionId, false);
	ui::Str Text;

	if (mm::OneOf(Status, MissionState_Reward, MissionState_Complete))
	{
		Text = GfQuestUtil::GetResultText(GfDataMercenaries::GetMissionQuestHandle(MissionId));
	}
	else
	{
		Text = GfDataMercenaries::GetMissionSummary(MissionId);
	}

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuMissionAdapter::Update_Text_Summary2()
{
	uint32 Status = GetMissionState(MissionId, false);
	ui::Str Text;

	if (Status == MissionState_Complete)
	{
		Text = GfQuestUtil::GetResultText(GfDataMercenaries::GetMissionQuestHandle(MissionId));
	}
	else
	{
		Text = GfDataMercenaries::GetMissionSummary(MissionId);
	}

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuMissionAdapter::Update_Img_CategoryIcon()
{
	SetNumber(GfDataMercenaries::IsOrderOnlyOne(MissionId) ? 2 : 1);

	return true;
}

bool GfMenuMissionAdapter::Update_Time_Duration()
{
	uint32 Status = GetMissionState(MissionId, false);
	mm::DateTime Time;

	if (Status == MissionState_Active)
	{
		uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionId);
		GfElapsedTime RemainingTime = GfDataMercenaries::GetTeamMissionTime(TeamId);

		Time.Hour = RemainingTime.Hour;
		Time.Minute = RemainingTime.Minute;
		Time.Second = RemainingTime.Second;
	}
	else if (Status == MissionState_Ready)
	{
		uint32 Minutes = GfDataMercenaries::GetMissionTime(MissionId);

		Time.Hour = Minutes / 60;
		Time.Minute = Minutes % 60;
	}
	else
	{
		return false;
	}

	SetTime(Time);

	return true;
}

bool GfMenuMissionAdapter::Update_Time_Remaining()
{
	if (GetMissionState(MissionId, false) != MissionState_Active)
	{
		return false;
	}

	uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionId);
	GfElapsedTime RemainingTime = GfDataMercenaries::GetTeamMissionTime(TeamId);

	if (RemainingTime.Hour == 0 and RemainingTime.Minute == 0 and RemainingTime.Second == 0)
	{
		return false;
	}

	mm::DateTime Time;

	Time.Hour = RemainingTime.Hour;
	Time.Minute = RemainingTime.Minute;
	Time.Second = RemainingTime.Second;

	SetTime(Time);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardMoney()
{
	SetNumber(GfGameMercenaries::GetRewardGold(MissionId));

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardMoneyBonus()
{
	SetNumber(GfGameMercenaries::GetRewardGoldBonus(MissionId));

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardExp()
{
	SetNumber(GfGameMercenaries::GetRewardExp(MissionId));

	return true;
}

bool GfMenuMissionAdapter::Update_Text_RewardZone()
{
	ui::Str Text = GfDataMercenaries::GetMissionZoneName(MissionId);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardDevelopPoints()
{
	uint32 Points = GfGameMercenaries::GetRewardDevelop(MissionId);
	uint32 Bonus = GfGameMercenaries::GetRewardDevelopBonus(MissionId);

	SetNumber(Points - Bonus);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardDevelopPointsBonus()
{
	SetNumber(GfGameMercenaries::GetRewardDevelopBonus(MissionId));

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardTrustPoints()
{
	SetNumber(GfGameMercenaries::GetRewardTrust(MissionId));

	return true;
}

bool GfMenuMissionAdapter::Update_Num_RewardMercPoints()
{
	SetNumber(GfGameMercenaries::GetRewardMercenariesPoint(MissionId));

	return true;
}

bool GfMenuMissionAdapter::Update_Text_FieldSkill()
{
	ui::Str Text = GfDataMercenaries::GetMissionFieldSkillName(MissionId, Index);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuMissionAdapter::Update_Text_Condition()
{
	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	ui::Str Text;

	switch (ConditionInfo.ConditionType)
	{
		case GfMercenariesRequestConditionType_WeaponType:
		{
			Text = ui::Str(itm_pcwpntype_ms, MNU_Msg_Weapon_Type_name(ConditionInfo.Param1));

			break;
		}
		case GfMercenariesRequestConditionType_Power:
		{
			Text = ui::Str(menu_ms, MNU_Msg_Mercenaries_name(19));

			break;
		}
		case GfMercenariesRequestConditionType_Race:
		{
			Text = ui::Str(menu_ms, MNU_Msg_Race_name(ConditionInfo.Param1));

			break;
		}
		case GfMercenariesRequestConditionType_Gender:
		{
			Text = ui::Str(menu_ms, MNU_Msg_Gender_name(ConditionInfo.Param1));

			break;
		}
		case GfMercenariesRequestConditionType_Arts:
		{
			Text = GfDataBladeArts::GetName(ConditionInfo.Param1);

			break;
		}
		case GfMercenariesRequestConditionType_FieldSkill:
		{
			Text = GfDataFieldSkill::GetName(ConditionInfo.Param1);

			break;
		}
		case GfMercenariesRequestConditionType_Attribute:
		{
			Text = ui::Str(menu_attr_ms, MNU_Msg_Attr_name(ConditionInfo.Param1 + 1));

			break;
		}
	}

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuMissionAdapter::Update_Img_ConditionIcon()
{
	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	SetNumber(ConditionInfo.ConditionType - 1);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_ConditionParam()
{
	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	if (ConditionInfo.ConditionType != GfMercenariesRequestConditionType_Power)
	{
		return false;
	}

	SetNumber(ConditionInfo.Param2);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_ConditionLevel()
{
	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	if (not mm::OneOf(ConditionInfo.ConditionType, GfMercenariesRequestConditionType_Arts, GfMercenariesRequestConditionType_FieldSkill))
	{
		return false;
	}

	SetNumber(ConditionInfo.Param2);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_ConditionBladeMax()
{
	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	SetNumber(ConditionInfo.RequiredBladeCount);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_ConditionBladeCount()
{
	if (not BladeList or BladeList->IsEmpty())
	{
		return false;
	}

	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	SetNumber(GfMenuObjUtil::GetMissionConditionBladeCount(ConditionInfo, BladeList));

	return true;
}

bool GfMenuMissionAdapter::Update_Img_ConditionCheckIcon()
{
	if (not BladeList or BladeList->IsEmpty())
	{
		return false;
	}

	if (Index > GF_MERC_MISSION_COND_MAX)
	{
		return false;
	}

	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	uint32 Count = GfMenuObjUtil::GetMissionConditionBladeCount(ConditionInfo, BladeList);

	SetNumber(Count >= ConditionInfo.RequiredBladeCount);

	return true;
}

bool GfMenuMissionAdapter::Update_Disp_ConditionCheck()
{
	if (not BladeList or BladeList->IsEmpty())
	{
		return false;
	}

	if (Index == NO_INDEX)
	{
		return GfMenuObjUtil::CheckMissionCondition(MissionId, BladeList);
	}

	if (Index > GF_MERC_MISSION_COND_MAX)
	{
		return false;
	}

	GfMercenariesMissionConditionInfo ConditionInfo;

	if (not GfDataMercenaries::GetMissionCondition(ConditionInfo, MissionId, Index))
	{
		return false;
	}

	uint32 Count = GfMenuObjUtil::GetMissionConditionBladeCount(ConditionInfo, BladeList);

	return Count >= ConditionInfo.RequiredBladeCount;
}

bool GfMenuMissionAdapter::Update_Img_TeamIcon()
{
	uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionId);

	if (not TeamId)
	{
		return false;
	}

	SetNumber(TeamId - 1);

	return true;
}

bool GfMenuMissionAdapter::Update_Img_PartyIcon()
{
	if (not GfDataMercenaries::IsMissionOrderParty(MissionId))
	{
		return false;
	}

	SetNumber(0);

	return true;
}

bool GfMenuMissionAdapter::Update_Img_StateIcon()
{
	if (GfDataMercenaries::IsMissionCompleteFlag(MissionId))
	{
		SetNumber(2);
	}
	else if (GfDataMercenaries::IsNewMission(MissionId))
	{
		SetNumber(0);
	}
	else if (GfDataMercenaries::IsMissionOrderTeam(MissionId))
	{
		SetNumber(1);
	}
	else
	{
		return false;
	}

	return true;
}

bool GfMenuMissionAdapter::Update_Disp_New()
{
	if (not MissionId)
	{
		return false;
	}

	return GfDataMercenaries::IsNewMission(MissionId);
}

bool GfMenuMissionAdapter::Update_Disp_Progress()
{
	if (not MissionId)
	{
		return false;
	}

	uint32 Status = GetMissionState(MissionId, false);

	return Status != MissionState_Ready;
}

bool GfMenuMissionAdapter::Update_Disp_FieldSkill()
{
	return GfDataMercenaries::GetMissionFieldSkill(MissionId, Index) != 0;
}

bool GfMenuMissionAdapter::Update_Num_MemberFieldSkillLevel()
{
	uint32 FieldSkillId = GfDataMercenaries::GetMissionFieldSkill(MissionId, Index);

	if (not FieldSkillId)
	{
		return false;
	}

	const GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(GfMenuReference::GetTeamId());

	if (not TeamData)
	{
		return false;
	}

	uint32 BladeId = TeamData->BladeIds[BladeIndex];

	if (not BladeId)
	{
		return false;
	}

	GfDataObjAcc DataAcc(GfObjType_Blade, BladeId);

	for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
	{
		if (DataAcc.GetBladeFieldSkillId(i) == FieldSkillId)
		{
			SetNumber(DataAcc.GetBladeFieldSkillLevel(i));

			return true;
		}
	}

	return false;
}

bool GfMenuMissionAdapter::Update_Time_Original()
{
	uint32 Minutes = GfDataMercenaries::GetMissionTime(MissionId);
	mm::DateTime Time;

	Time.Hour = Minutes / 60;
	Time.Minute = Minutes % 60;

	if (Time.Hour == 0 and Time.Minute == 0)
	{
		return false;
	}

	SetTime(Time);

	return true;
}

bool GfMenuMissionAdapter::Update_Time_Adjusted()
{
	uint32 TeamId = GfDataMercenaries::GetTeamIdByMissionId(MissionId);

	if (not TeamId)
	{
		return false;
	}

	uint32 Minutes = GfDataMercenaries::GetTeamMissionTime(TeamId, MissionId);
	mm::DateTime Time;

	Time.Hour = Minutes / 60;
	Time.Minute = Minutes % 60;

	SetTime(Time);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_FieldSkillLevelCount()
{
	if (not BladeList or BladeList->IsEmpty())
	{
		return false;
	}

	uint32 FieldSkillId = GfDataMercenaries::GetMissionFieldSkill(MissionId, Index);

	if (not FieldSkillId)
	{
		return false;
	}

	uint32 Count = 0;

	for (uint32 i = 0; i < BladeList->GetSize(); ++i)
	{
		GfDataObjAcc DataAcc(GfObjType_Blade, BladeList->GetId(i));

		for (uint32 j = 0; j < GF_BLADE_FIELD_SKILL_MAX; ++j)
		{
			if (DataAcc.GetBladeFieldSkillId(j) == FieldSkillId)
			{
				Count += DataAcc.GetBladeFieldSkillLevel(j);

				break;
			}
		}
	}

	SetNumber(Count);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_FieldSkillBladeCount()
{
	if (not BladeList or BladeList->IsEmpty())
	{
		return false;
	}

	uint32 FieldSkillId = GfDataMercenaries::GetMissionFieldSkill(MissionId, Index);

	if (not FieldSkillId)
	{
		return false;
	}

	uint32 Count = 0;

	for (uint32 i = 0; i < BladeList->GetSize(); ++i)
	{
		GfDataObjAcc DataAcc(GfObjType_Blade, BladeList->GetId(i));

		for (uint32 j = 0; j < GF_BLADE_FIELD_SKILL_MAX; ++j)
		{
			if (DataAcc.GetBladeFieldSkillId(j) == FieldSkillId)
			{
				Count++;

				break;
			}
		}
	}

	SetNumber(Count);

	return true;
}

bool GfMenuMissionAdapter::Update_Num_FieldSkillBladeMax()
{
	if (not GfDataMercenaries::GetMissionFieldSkill(MissionId, Index))
	{
		return false;
	}

	SetNumber(GF_MERC_TEAM_BLADE_MAX);

	return true;
}
