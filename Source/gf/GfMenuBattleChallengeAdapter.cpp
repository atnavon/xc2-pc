#include "GfMenuBattleChallengeAdapter.h"

#include "GfArenaBattle.h"
#include "GfArenaCommon.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfBdat_MSG_btl_chbtl_ms.h"
#include "GfGameArena.h"
#include "GfGameCondition.h"
#include "GfMenuIdList.h"
#include "GfMenuReference.h"
#include "GfMenuReferenceNumber.h"

#include "ui/ObjPluginTime.h"
#include "ui/Str.h"

class GfMenuBattleChallengeReferenceConverter : public IGfMenuBattleChallengeConverter
{
public:
	MM_RTTI_CHILD(GfMenuBattleChallengeReferenceConverter, IGfMenuBattleChallengeConverter);

	virtual uint32 GetChallengeId() override
	{
		return ChallengeIdRef->GetValue();
	}

	mm::Ref<GfMenuReferenceNumber> ChallengeIdRef;
};

class GfMenuBattleChallengeListConverter : public IGfMenuBattleChallengeConverter
{
public:
	MM_RTTI_CHILD(GfMenuBattleChallengeListConverter, IGfMenuBattleChallengeConverter);

	virtual uint32 GetChallengeId() override
	{
		return List->GetId(Index, true);
	}

	mm::Ref<GfMenuIdList> List;
	uint32 Index = NO_INDEX;
};

GfMenuBattleChallengeAdapter* GfMenuBattleChallengeAdapter::Create(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, uint32 InChallengeId, bool bInAutoUpdate)
{
	bool (GfMenuBattleChallengeAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuBattleChallengeAdapterMode_Text_Title:
			Callback = &GfMenuBattleChallengeAdapter::Update_Text_Title;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuBattleChallengeAdapterMode_Disp_Complete:
			Callback = &GfMenuBattleChallengeAdapter::Update_Disp_Complete;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuBattleChallengeAdapterMode_Num_Difficulty:
			Callback = &GfMenuBattleChallengeAdapter::Update_Num_Difficulty;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9;
			break;
		case GfMenuBattleChallengeAdapterMode_Text_Summary:
			Callback = &GfMenuBattleChallengeAdapter::Update_Text_Summary;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuBattleChallengeAdapterMode_Text_NotAvailable:
			Callback = &GfMenuBattleChallengeAdapter::Update_Text_NotAvailable;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuBattleChallengeAdapterMode_Time_Limit:
			Callback = &GfMenuBattleChallengeAdapter::Update_Time_Limit;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_MinuteSecond;
			break;
		case GfMenuBattleChallengeAdapterMode_Num_LimitLevel:
			Callback = &GfMenuBattleChallengeAdapter::Update_Num_LimitLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_DRIVER_LEVEL_MAX;
			break;
		case GfMenuBattleChallengeAdapterMode_Disp_LimitLevel:
			Callback = &GfMenuBattleChallengeAdapter::Update_Disp_LimitLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuBattleChallengeAdapterMode_Disp_WeaponLimit:
			Callback = &GfMenuBattleChallengeAdapter::Update_Disp_WeaponLimit;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuBattleChallengeAdapterMode_Disp_PartyLimit:
			Callback = &GfMenuBattleChallengeAdapter::Update_Disp_PartyLimit;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuBattleChallengeAdapterMode_Num_WaveCount:
			Callback = &GfMenuBattleChallengeAdapter::Update_Num_WaveCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuBattleChallengeAdapterMode_Time_Record:
			Callback = &GfMenuBattleChallengeAdapter::Update_Time_Record;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_MinuteSecond;
			break;
		case GfMenuBattleChallengeAdapterMode_Num_RecordEther:
			Callback = &GfMenuBattleChallengeAdapter::Update_Num_RecordEther;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ETHER_CUBE_MAX;
			break;
		case GfMenuBattleChallengeAdapterMode_Num_RecordScore:
			Callback = &GfMenuBattleChallengeAdapter::Update_Num_RecordScore;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_ARENA_SCORE_MAX;
			break;
		case GfMenuBattleChallengeAdapterMode_Time_Clear:
			Callback = &GfMenuBattleChallengeAdapter::Update_Time_Clear;
			PluginParams.Type = GfMenuAdapterPluginType_Time;
			PluginParams.Time.Mode = ui::ObjTimeFormat_MinuteSecond;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuBattleChallengeAdapter* Adapter = mm::New<GfMenuBattleChallengeAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->ChallengeId = InChallengeId;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuBattleChallengeAdapter* GfMenuBattleChallengeAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, IGfMenuBattleChallengeConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 ChallengeId = InConverter->GetChallengeId();
	GfMenuBattleChallengeAdapter* Adapter = GfMenuBattleChallengeAdapter::Create(InObjHandle, InMode, ChallengeId, bInAutoUpdate);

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

GfMenuBattleChallengeAdapter* GfMenuBattleChallengeAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, GfMenuReferenceNumber* InChallengeIdRef, bool bInAutoUpdate)
{
	GfMenuBattleChallengeReferenceConverter* Converter = mm::New<GfMenuBattleChallengeReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->ChallengeIdRef = InChallengeIdRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuBattleChallengeAdapter* GfMenuBattleChallengeAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuBattleChallengeListConverter* Converter = mm::New<GfMenuBattleChallengeListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuBattleChallengeAdapter::GfMenuBattleChallengeAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuBattleChallengeAdapter::~GfMenuBattleChallengeAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuBattleChallengeAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewChallengeId = Converter->GetChallengeId();

		if (ChallengeId != NewChallengeId)
		{
			ChallengeId = NewChallengeId;

			SetUpdate();
		}
	}

	GfGameDifficulty NewDifficulty = GfMenuReference::GetBattleChallengeDifficulty();

	if (Difficulty != NewDifficulty)
	{
		Difficulty = NewDifficulty;

		SetUpdate();
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (ChallengeId)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuBattleChallengeAdapter::Update_Text_Title()
{
	uint32 TextId = BTL_ChBtl_Name(ChallengeId);
	ui::Str Name = ui::Str(btl_chbtl_ms, TextId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Disp_Complete()
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	return MenuInfo.RecordClearTime != 0;
}

bool GfMenuBattleChallengeAdapter::Update_Num_Difficulty()
{
	uint32 Difficulty = BTL_ChBtl_Difficult(ChallengeId);

	if (Difficulty == 0)
	{
		return false;
	}

	SetNumber(Difficulty - 1);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Text_Summary()
{
	uint32 TextId = BTL_ChBtl_Caption(ChallengeId);
	ui::Str Caption = ui::Str(btl_chbtl_ms, TextId);

	if (not Caption)
	{
		return false;
	}

	SetText(Caption);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Text_NotAvailable()
{
	ui::Str Caption;
	uint32 ConditionId = BTL_ChBtl_Condition(ChallengeId);
	uint32 Condition2Id = BTL_ChBtl_Condition2(ChallengeId);

	if (ConditionId and not GfGameCondition::IsCondition(ConditionId))
	{
		uint32 TextId = BTL_ChBtl_ConditionCap(ChallengeId);

		Caption = ui::Str(btl_chbtl_ms, TextId);
	}
	else if (Condition2Id and not GfGameCondition::IsCondition(Condition2Id))
	{
		uint32 TextId = BTL_ChBtl_ConditionCap2(ChallengeId);

		Caption = ui::Str(btl_chbtl_ms, TextId);
	}

	if (not Caption)
	{
		return false;
	}

	SetText(Caption);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Time_Limit()
{
	uint32 TimeLimit = BTL_ChBtl_TimeLimit(ChallengeId);

	if (TimeLimit == 0)
	{
		return false;
	}

	mm::DateTime DateTime;

	DateTime.Minute = TimeLimit / 60;
	DateTime.Second = TimeLimit % 60;

	SetTime(DateTime);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Num_LimitLevel()
{
	uint32 LevelMax = BTL_ChBtl_MaxLevel(ChallengeId);

	if (LevelMax == 0)
	{
		return false;
	}

	SetNumber(LevelMax);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Disp_LimitLevel()
{
	if (BTL_ChBtl_Type(ChallengeId) == GfArenaChallengeType_ThirdParty)
	{
		return false;
	}

	if (BTL_ChBtl_MaxLevel(ChallengeId) == 0)
	{
		return false;
	}

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Disp_WeaponLimit()
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	return MenuInfo.Type != GfArenaChallengeType_ThirdParty and not MenuInfo.LimitInfo.Blades.IsEmpty();
}

bool GfMenuBattleChallengeAdapter::Update_Disp_PartyLimit()
{
	if (BTL_ChBtl_JoinNumber(ChallengeId) < GF_PARTY_ACTIVE_MAX)
	{
		return true;
	}

	for (uint32 i = 0; i < BTL_ChBtl_Driver_COUNT; ++i)
	{
		if (BTL_ChBtl_Driver(ChallengeId, i))
		{
			return true;
		}
	}

	return false;
}

bool GfMenuBattleChallengeAdapter::Update_Num_WaveCount()
{
	uint32 WaveCount = BTL_ChBtl_Wave(ChallengeId);

	SetNumber(WaveCount);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Time_Record()
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	if (MenuInfo.RecordClearTime == 0)
	{
		return false;
	}

	mm::DateTime DateTime;

	DateTime.Minute = MenuInfo.RecordClearTime / 60;
	DateTime.Second = MenuInfo.RecordClearTime % 60;

	SetTime(DateTime);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Num_RecordEther()
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	SetNumber(MenuInfo.EtherCube);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Num_RecordScore()
{
	GfArenaMenuInfo MenuInfo = GfGameArena::GetMenuInfo(ChallengeId, GfMenuReference::GetBattleChallengeDifficulty());

	if (MenuInfo.Type == GfArenaChallengeType_Normal)
	{
		return false;
	}

	SetNumber(MenuInfo.Score);

	return true;
}

bool GfMenuBattleChallengeAdapter::Update_Time_Clear()
{
	if (not GfGameArena::GetBattle().IsWin())
	{
		return false;
	}

	uint32 ClearTime = GfGameArena::GetMenuInfo().ClearTime;
	mm::DateTime DateTime;

	DateTime.Minute = ClearTime / 60;
	DateTime.Second = ClearTime % 60;

	SetTime(DateTime);

	return true;
}
