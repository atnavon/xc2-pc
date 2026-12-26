#include "GfMenuMercenariesAdapter.h"

#include "GfBdat_MNU_Msg_Mercenaries.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfDataBlade.h"
#include "GfDataMenu.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfMenuBladeList.h"
#include "GfMenuFieldSkillList.h"
#include "GfMenuObjUtil.h"
#include "GfMenuReference.h"
#include "GfSaveData.h"
#include "GfTime.h"

#include "mm/Time.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

class GfMenuMercenariesReferenceTeamConverter : public IGfMenuMercenariesConverter
{
public:
	MM_RTTI_CHILD(GfMenuMercenariesReferenceTeamConverter, IGfMenuMercenariesConverter);

	virtual uint32 GetTeamId() override
	{
		return GfMenuReference::GetTeamId();
	}
};

class GfMenuMercenariesReferenceBladeConverter : public IGfMenuMercenariesConverter
{
public:
	MM_RTTI_CHILD(GfMenuMercenariesReferenceBladeConverter, IGfMenuMercenariesConverter);

	virtual uint32 GetTeamId() override
	{
		uint32 BladeId = GfMenuReference::GetBlade(ReferenceIndex);

		if (not BladeId)
		{
			return 0;
		}

		return GfDataMercenaries::GetTeamIdByBlade(BladeId);
	}

	uint32 ReferenceIndex = 0;
};

GfMenuMercenariesAdapter* GfMenuMercenariesAdapter::Create(ui::ObjHandle InObjHandle, GfMenuMercenariesAdapterMode InMode, uint32 InTeamId, bool bInAutoUpdate)
{
	bool (GfMenuMercenariesAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuMercenariesAdapterMode_Text_TeamName:
			Callback = &GfMenuMercenariesAdapter::Update_Text_TeamName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMercenariesAdapterMode_Img_TeamBladeFace:
			Callback = &GfMenuMercenariesAdapter::Update_Img_TeamBladeFace;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMercenariesAdapterMode_Img_TeamIcon:
			Callback = &GfMenuMercenariesAdapter::Update_Img_TeamIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMercenariesAdapterMode_Text_TeamStatus:
			Callback = &GfMenuMercenariesAdapter::Update_Text_TeamStatus;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMercenariesAdapterMode_Disp_TeamWait:
			Callback = &GfMenuMercenariesAdapter::Update_Disp_TeamWait;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMercenariesAdapterMode_Disp_TeamMissionInfo:
			Callback = &GfMenuMercenariesAdapter::Update_Disp_TeamMissionInfo;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMercenariesAdapterMode_Text_TeamMissionZone:
			Callback = &GfMenuMercenariesAdapter::Update_Text_TeamMissionZone;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMercenariesAdapterMode_Img_TeamMissionZoneIcon:
			Callback = &GfMenuMercenariesAdapter::Update_Img_TeamMissionZoneIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMercenariesAdapterMode_Text_TeamMissionName:
			Callback = &GfMenuMercenariesAdapter::Update_Text_TeamMissionName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMercenariesAdapterMode_Time_TeamMissionTime:
			Callback = &GfMenuMercenariesAdapter::Update_Time_TeamMissionTime;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_HourMinuteSecond;
			break;
		case GfMenuMercenariesAdapterMode_Disp_TeamMissionComplete:
			Callback = &GfMenuMercenariesAdapter::Update_Disp_TeamMissionComplete;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuMercenariesAdapterMode_Num_TeamPower:
			Callback = &GfMenuMercenariesAdapter::Update_Num_TeamPower;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999;
			break;
		case GfMenuMercenariesAdapterMode_Num_TeamMale:
			Callback = &GfMenuMercenariesAdapter::Update_Num_TeamMale;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 18;
			break;
		case GfMenuMercenariesAdapterMode_Num_TeamFemale:
			Callback = &GfMenuMercenariesAdapter::Update_Num_TeamFemale;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 18;
			break;
		case GfMenuMercenariesAdapterMode_Num_TeamAnimal:
			Callback = &GfMenuMercenariesAdapter::Update_Num_TeamAnimal;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 18;
			break;
		case GfMenuMercenariesAdapterMode_Text_TeamReserveName:
			Callback = &GfMenuMercenariesAdapter::Update_Text_TeamReserveName;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuMercenariesAdapterMode_Img_TeamReserveIcon:
			Callback = &GfMenuMercenariesAdapter::Update_Img_TeamReserveIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuMercenariesAdapterMode_Img_TeamReserveFace:
			Callback = &GfMenuMercenariesAdapter::Update_Img_TeamReserveFace;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuMercenariesAdapter* Adapter = mm::New<GfMenuMercenariesAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->TeamId = InTeamId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuMercenariesAdapter* GfMenuMercenariesAdapter::CreateFromReferenceTeam(ui::ObjHandle InObjHandle, GfMenuMercenariesAdapterMode InMode, bool bInAutoUpdate)
{
	GfMenuMercenariesReferenceTeamConverter* Converter = mm::New<GfMenuMercenariesReferenceTeamConverter>(MM_TAG_ALLOC(GfMem_Program));
	GfMenuMercenariesAdapter* Adapter = Create(InObjHandle, InMode, Converter->GetTeamId(), bInAutoUpdate);

	if (Adapter)
	{
		Adapter->Converter = Converter;
	}

	return Adapter;
}

GfMenuMercenariesAdapter* GfMenuMercenariesAdapter::CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuMercenariesAdapterMode InMode, uint32 InReferenceIndex, bool bInAutoUpdate)
{
	GfMenuMercenariesReferenceBladeConverter* Converter = mm::New<GfMenuMercenariesReferenceBladeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->ReferenceIndex = InReferenceIndex;

	GfMenuMercenariesAdapter* Adapter = Create(InObjHandle, InMode, Converter->GetTeamId(), bInAutoUpdate);

	if (Adapter)
	{
		Adapter->Converter = Converter;
	}

	return Adapter;
}

GfMenuMercenariesAdapter::GfMenuMercenariesAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuMercenariesAdapter::~GfMenuMercenariesAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuMercenariesAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewTeamId = Converter->GetTeamId();

		if (TeamId != NewTeamId)
		{
			TeamId = NewTeamId;

			SetUpdate();
		}
	}

	uint32 NewMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (MissionId != NewMissionId)
	{
		MissionId = NewMissionId;

		SetUpdate();
	}

	if (BladeList)
	{
		if (BladeList->IsContentsChange() or BladeList->IsPositionChange())
		{
			SetUpdate();
		}
	}

	if (FieldSkillList)
	{
		if (FieldSkillList->IsContentsChange() or FieldSkillList->IsPositionChange())
		{
			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (TeamId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuMercenariesAdapter::Update_Text_TeamName()
{
	if (not TeamId or not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 LeaderBladeId = GfDataMercenaries::GetTeamLeader(TeamId);

	if (not LeaderBladeId)
	{
		return false;
	}

	ui::Str Name = GfMenuObjUtil::GetBladeTeamName(LeaderBladeId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Img_TeamBladeFace()
{
	if (not TeamId or not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 LeaderId = GfDataMercenaries::GetTeamLeader(TeamId);

	if (not LeaderId)
	{
		return false;
	}

	GfDataObjAcc DataAcc(GfObjType_Blade, LeaderId);

	if (not DataAcc.IsValid())
	{
		return false;
	}

	uint32 IconId = GfMenuObjUtil::GetFaceIconId(DataAcc.GetType(), DataAcc.GetId());

	if (not IconId)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(IconId));

	return true;
}

bool GfMenuMercenariesAdapter::Update_Img_TeamIcon()
{
	SetNumber(TeamId - 1);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Text_TeamStatus()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);
	uint32 TextId = 11;

	if (TeamMissionId and (GfDataMercenaries::IsMissionOrderTeam(TeamMissionId) or GfDataMercenaries::IsMissionOrderParty(TeamMissionId)))
	{
		TextId = GfDataMercenaries::IsTeamStateReward(TeamId) ? 13 : 12;
	}

	SetText(ui::Str(menu_ms, MNU_Msg_Mercenaries_name(TextId)));

	return true;
}

bool GfMenuMercenariesAdapter::Update_Disp_TeamWait()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (not TeamMissionId)
	{
		return true;
	}

	return not GfDataMercenaries::IsMissionOrderTeam(TeamMissionId) and not GfDataMercenaries::IsMissionOrderParty(TeamMissionId);
}

bool GfMenuMercenariesAdapter::Update_Disp_TeamMissionInfo()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (not TeamMissionId)
	{
		return false;
	}

	return GfDataMercenaries::IsMissionOrderTeam(TeamMissionId) or GfDataMercenaries::IsMissionOrderParty(TeamMissionId);
}

bool GfMenuMercenariesAdapter::Update_Text_TeamMissionZone()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (not TeamMissionId)
	{
		return false;
	}

	ui::Str ZoneName = GfDataMercenaries::GetMissionZoneName(TeamMissionId);

	if (not ZoneName)
	{
		return false;
	}

	SetText(ZoneName);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Img_TeamMissionZoneIcon()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (not TeamMissionId)
	{
		return false;
	}

	uint32 ZoneId = GfDataMercenaries::GetMissionZoneId(TeamMissionId);

	if (not ZoneId)
	{
		return false;
	}

	SetNumber(ZoneId - 1);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Text_TeamMissionName()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (not TeamMissionId)
	{
		return false;
	}

	ui::Str TitleName = GfDataMercenaries::GetMissionTitle(TeamMissionId);

	if (not TitleName)
	{
		return false;
	}

	SetText(TitleName);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Time_TeamMissionTime()
{
	if (not GfDataMercenaries::IsValidTeamId(TeamId))
	{
		return false;
	}

	uint32 TeamMissionId = GfDataMercenaries::GetTeamMission(TeamId);

	if (not TeamMissionId or (not GfDataMercenaries::IsMissionOrderTeam(TeamMissionId) and not GfDataMercenaries::IsMissionOrderParty(TeamMissionId)))
	{
		return false;
	}

	GfElapsedTime RemainingTime = GfDataMercenaries::GetTeamMissionTime(TeamId);

	if (not RemainingTime.Hour and not RemainingTime.Minute and not RemainingTime.Second)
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

bool GfMenuMercenariesAdapter::Update_Disp_TeamMissionComplete()
{
	return GfDataMercenaries::IsValidTeamId(TeamId) and GfDataMercenaries::IsTeamStateReward(TeamId);
}

bool GfMenuMercenariesAdapter::Update_Num_TeamPower()
{
	uint32 Power = 0;

	if (BladeList)
	{
		for (uint32 i = 0; i < BladeList->GetSize(); ++i)
		{
			Power += GfDataBlade::GetPower(BladeList->GetId(i));
		}
	}
	else
	{
		if (not GfDataMercenaries::IsValidTeamId(TeamId))
		{
			return false;
		}

		Power = GfDataMercenaries::GetTeamPower(TeamId);
	}

	SetNumber(Power);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Num_TeamMale()
{
	uint32 Count = 0;

	if (BladeList)
	{
		for (uint32 i = 0; i < BladeList->GetSize(); ++i)
		{
			Count += GfDataBlade::IsMale(BladeList->GetId(i));
		}
	}
	else
	{
		if (not GfDataMercenaries::IsValidTeamId(TeamId))
		{
			return false;
		}

		Count = GfDataMercenaries::GetTeamMaleCount(TeamId);
	}

	SetNumber(Count);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Num_TeamFemale()
{
	uint32 Count = 0;

	if (BladeList)
	{
		for (uint32 i = 0; i < BladeList->GetSize(); ++i)
		{
			Count += GfDataBlade::IsFemale(BladeList->GetId(i));
		}
	}
	else
	{
		if (not GfDataMercenaries::IsValidTeamId(TeamId))
		{
			return false;
		}

		Count = GfDataMercenaries::GetTeamFemaleCount(TeamId);
	}

	SetNumber(Count);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Num_TeamAnimal()
{
	uint32 Count = 0;

	if (BladeList)
	{
		for (uint32 i = 0; i < BladeList->GetSize(); ++i)
		{
			Count += GfDataBlade::IsAnimal(BladeList->GetId(i));
		}
	}
	else
	{
		if (not GfDataMercenaries::IsValidTeamId(TeamId))
		{
			return false;
		}

		Count = GfDataMercenaries::GetTeamAnimalCount(TeamId);
	}

	SetNumber(Count);

	return true;
}

bool GfMenuMercenariesAdapter::Update_Text_TeamReserveName()
{
	if (not BladeList)
	{
		return false;
	}

	uint32 Index = ListIndex + BladeList->GetRowOffset();

	switch (GfMenuReference::GetNumber(0))
	{
		case 0:
		{
			uint32 DriverId = GfDataParty::GetMemberData(Index).DriverId;
			GfDataObjAcc DataAcc(GfObjType_Driver, DriverId);

			if (not DataAcc.IsValid())
			{
				return false;
			}

			SetText(DataAcc.GetName());

			return true;
		}
		case 1:
		{
			SetText(ui::Str(menu_ms, MNU_Msg_Mercenaries_name(Index + 1)));

			return true;
		}
		default:
		{
			return false;
		}
	}
}

bool GfMenuMercenariesAdapter::Update_Img_TeamReserveIcon()
{
	if (not BladeList)
	{
		return false;
	}

	uint32 Index = ListIndex + BladeList->GetRowOffset();

	switch (GfMenuReference::GetNumber(0))
	{
		case 1:
			SetNumber(Index);
			return true;
		case 2:
			SetNumber(10);
			return true;
		default:
			return false;
	}
}

bool GfMenuMercenariesAdapter::Update_Img_TeamReserveFace()
{
	if (not BladeList or GfMenuReference::GetNumber(0) != 0)
	{
		return false;
	}

	uint32 Index = ListIndex + BladeList->GetRowOffset();
	uint32 DriverId = GfDataParty::GetMemberData(Index).DriverId;
	GfDataObjAcc DataAcc(GfObjType_Driver, DriverId);

	if (not DataAcc.IsValid())
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(DataAcc.GetFaceIconId()));

	return true;
}
