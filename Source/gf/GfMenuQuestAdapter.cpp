#include "GfMenuQuestAdapter.h"

#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_QuestHints.h"
#include "GfBdat_MSG_fld_fieldskilltxt.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataMenu.h"
#include "GfDataObjAcc.h"
#include "GfMenuQuestList.h"
#include "GfMenuReferenceNumber.h"
#include "GfMenuReferenceQuest.h"
#include "GfObjCommon.h"
#include "GfQuestListAcc.h"
#include "GfQuestManager.h"
#include "GfQuestTaskUtil.h"
#include "GfQuestUtil.h"

#include "ui/Str.h"

class GfMenuQuestListConverter : public IGfMenuQuestConverter
{
public:
	MM_RTTI_CHILD(GfMenuQuestListConverter, IGfMenuQuestConverter);

	virtual void GetQuestHandle(GfQuestHandle& OutQuestHandle) override
	{
		OutQuestHandle = List->GetContents(Index, true);
	}

	mm::Ref<GfMenuQuestList> List;
	uint32 Index = NO_INDEX;
};

class GfMenuQuestReferenceConverter : public IGfMenuQuestConverter
{
public:
	MM_RTTI_CHILD(GfMenuQuestReferenceConverter, IGfMenuQuestConverter);

	virtual void GetQuestHandle(GfQuestHandle& OutQuestHandle) override
	{
		OutQuestHandle = QuestRef->GetQuestHandle();
	}

	mm::Ref<GfMenuReferenceQuest> QuestRef;
};

GfMenuQuestAdapter* GfMenuQuestAdapter::Create(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, GfQuestHandle InQuestHandle, bool bInAutoUpdate)
{
	bool (GfMenuQuestAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuQuestAdapterMode_Text_Title:
			Callback = &GfMenuQuestAdapter::Update_Text_Title;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuQuestAdapterMode_Text_Summary:
			Callback = &GfMenuQuestAdapter::Update_Text_Summary;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuQuestAdapterMode_Text_Result:
			Callback = &GfMenuQuestAdapter::Update_Text_Result;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuQuestAdapterMode_Img_NeedCharacter:
			Callback = &GfMenuQuestAdapter::Update_Img_NeedCharacter;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuQuestAdapterMode_Text_FieldSkill:
			Callback = &GfMenuQuestAdapter::Update_Text_FieldSkill;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuQuestAdapterMode_Text_TaskInfo:
			Callback = &GfMenuQuestAdapter::Update_Text_TaskInfo;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuQuestAdapterMode_Num_TaskCount:
			Callback = &GfMenuQuestAdapter::Update_Num_TaskCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuQuestAdapterMode_Num_TaskMax:
			Callback = &GfMenuQuestAdapter::Update_Num_TaskMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 999;
			break;
		case GfMenuQuestAdapterMode_Num_RewardMoney:
			Callback = &GfMenuQuestAdapter::Update_Num_RewardMoney;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_GOLD_MAX;
			break;
		case GfMenuQuestAdapterMode_Num_RewardExp:
			Callback = &GfMenuQuestAdapter::Update_Num_RewardExp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_EXP_MAX;
			break;
		case GfMenuQuestAdapterMode_Num_RewardSp:
			Callback = &GfMenuQuestAdapter::Update_Num_RewardSp;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_SP_MAX;
			break;
		case GfMenuQuestAdapterMode_Num_RewardCoin:
			Callback = &GfMenuQuestAdapter::Update_Num_RewardCoin;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_COIN_MAX;
			break;
		case GfMenuQuestAdapterMode_Num_RewardMercPoint:
			Callback = &GfMenuQuestAdapter::Update_Num_RewardMercPoint;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_MERC_POINT_MAX;
			break;
		case GfMenuQuestAdapterMode_Img_TaskWeather:
			Callback = &GfMenuQuestAdapter::Update_Img_TaskWeather;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuQuestAdapterMode_Img_TaskTime1:
			Callback = &GfMenuQuestAdapter::Update_Img_TaskTime1;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuQuestAdapterMode_Img_TaskTime2:
			Callback = &GfMenuQuestAdapter::Update_Img_TaskTime2;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuQuestAdapterMode_Img_TaskTime3:
			Callback = &GfMenuQuestAdapter::Update_Img_TaskTime3;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuQuestAdapterMode_Disp_TaskHasConditions:
			Callback = &GfMenuQuestAdapter::Update_Disp_TaskHasConditions;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuQuestAdapterMode_Disp_TaskComplete:
			Callback = &GfMenuQuestAdapter::Update_Disp_TaskComplete;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuQuestAdapterMode_Disp_Clear:
			Callback = &GfMenuQuestAdapter::Update_Disp_Clear;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuQuestAdapterMode_Disp_Active:
			Callback = &GfMenuQuestAdapter::Update_Disp_Active;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		case GfMenuQuestAdapterMode_Img_Icon:
			Callback = &GfMenuQuestAdapter::Update_Img_Icon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuQuestAdapterMode_Num_ClearChildQuestCount:
			Callback = &GfMenuQuestAdapter::Update_Num_ClearChildQuestCount;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuQuestAdapter* Adapter = mm::New<GfMenuQuestAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->QuestHandle = InQuestHandle;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuQuestAdapter* GfMenuQuestAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, IGfMenuQuestConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfQuestHandle QuestHandle;

	InConverter->GetQuestHandle(QuestHandle);

	GfMenuQuestAdapter* Adapter = GfMenuQuestAdapter::Create(InObjHandle, InMode, QuestHandle, bInAutoUpdate);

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

GfMenuQuestAdapter* GfMenuQuestAdapter::CreateFromList(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, GfMenuQuestList* InList, uint32 InIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuQuestListConverter* Converter = mm::New<GfMenuQuestListConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->List = InList;
	Converter->Index = InIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuQuestAdapter* GfMenuQuestAdapter::CreateFromReference(ui::ObjHandle InObjHandle, GfMenuQuestAdapterMode InMode, GfMenuReferenceQuest* InQuestRef, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuQuestReferenceConverter* Converter = mm::New<GfMenuQuestReferenceConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->QuestRef = InQuestRef;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuQuestAdapter::GfMenuQuestAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuQuestAdapter::~GfMenuQuestAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuQuestAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		GfQuestHandle NewQuestHandle;

		Converter->GetQuestHandle(NewQuestHandle);

		if (QuestHandle != NewQuestHandle)
		{
			QuestHandle = NewQuestHandle;

			SetUpdate();
		}
	}

	if (IndexRef)
	{
		uint32 NewIndex = IndexRef->GetValue();

		if (Index != NewIndex)
		{
			Index = NewIndex;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = false;

		if (QuestHandle)
		{
			bDisp = Callback();
		}

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

void GfMenuQuestAdapter::SetIndex(uint32 InIndex)
{
	Index = InIndex;
}

void GfMenuQuestAdapter::SetIndexReference(GfMenuReferenceNumber* InIndexRef)
{
	IndexRef = InIndexRef;
}

bool GfMenuQuestAdapter::Update_Text_Title()
{
	ui::Str Text = GfQuestUtil::GetTitleText(QuestHandle);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuQuestAdapter::Update_Text_Summary()
{
	ui::Str Text = GfQuestUtil::GetSummaryText(QuestHandle);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuQuestAdapter::Update_Text_Result()
{
	ui::Str Text = GfQuestUtil::GetResultText(QuestHandle);

	if (not Text)
	{
		return false;
	}

	SetText(Text);

	return true;
}

bool GfMenuQuestAdapter::Update_Img_NeedCharacter()
{
	mm::InlineVector<uint16, 3> RequiredCharIds;

	if (not GfQuestUtil::GetRequiredCharacters(RequiredCharIds, QuestHandle))
	{
		return false;
	}

	if (Index >= RequiredCharIds.GetSize())
	{
		return false;
	}

	uint32 ObjId = RequiredCharIds[Index];
	uint32 FaceIconId = 0;

	if (GfDataDriver::IsValidId(ObjId))
	{
		GfDataObjAcc DataAcc(GfObjType_Driver, ObjId);

		FaceIconId = DataAcc.GetFaceIconId();
	}
	else if (GfDataBlade::IsValidId(ObjId))
	{
		GfDataObjAcc DataAcc(GfObjType_Blade, ObjId);

		FaceIconId = DataAcc.GetFaceIconId();
	}

	if (not FaceIconId)
	{
		return false;
	}

	SetNumber(GfDataMenu::GetIconImageIndex(FaceIconId));

	return true;
}

bool GfMenuQuestAdapter::Update_Text_FieldSkill()
{
	uint32 HintsId = GfQuestListAcc::GetHintsId(GfQuestUtil::GetParent(QuestHandle));

	if (not HintsId)
	{
		return false;
	}

	uint32 FieldSkillId = FLD_QuestHints_FSkillID(HintsId, Index);

	if (not FieldSkillId)
	{
		return false;
	}

	SetText(ui::Str(fld_fieldskilltxt, FLD_FieldSkillList_Name(FieldSkillId)));

	return true;
}

bool GfMenuQuestAdapter::Update_Text_TaskInfo()
{
	GfQuestTaskLogInfo TaskLogInfo;

	if (not GfQuestTaskUtil::GetLogInfo(TaskLogInfo, QuestHandle, Index))
	{
		return false;
	}

	if (not TaskLogInfo.Text)
	{
		return false;
	}

	SetText(TaskLogInfo.Text);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_TaskCount()
{
	GfQuestTaskLogInfo TaskLogInfo;

	if (not GfQuestTaskUtil::GetLogInfo(TaskLogInfo, QuestHandle, Index))
	{
		return false;
	}

	SetNumber(TaskLogInfo.Count);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_TaskMax()
{
	GfQuestTaskLogInfo TaskLogInfo;

	if (not GfQuestTaskUtil::GetLogInfo(TaskLogInfo, QuestHandle, Index))
	{
		return false;
	}

	SetNumber(TaskLogInfo.Max);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_RewardMoney()
{
	GfQuestReward Reward;

	if (not GfQuestManager::GetReward(Reward, QuestHandle, true))
	{
		return false;
	}

	SetNumber(Reward.Money);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_RewardExp()
{
	GfQuestReward Reward;

	if (not GfQuestManager::GetReward(Reward, QuestHandle, true))
	{
		return false;
	}

	SetNumber(Reward.Exp);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_RewardSp()
{
	GfQuestReward Reward;

	if (not GfQuestManager::GetReward(Reward, QuestHandle, true))
	{
		return false;
	}

	SetNumber(Reward.Sp);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_RewardCoin()
{
	GfQuestReward Reward;

	if (not GfQuestManager::GetReward(Reward, QuestHandle, true))
	{
		return false;
	}

	SetNumber(Reward.Coin);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_RewardMercPoint()
{
	GfQuestReward Reward;

	if (not GfQuestManager::GetReward(Reward, QuestHandle, true))
	{
		return false;
	}

	SetNumber(Reward.MercenaryPoints);

	return true;
}

bool GfMenuQuestAdapter::Update_Img_TaskWeather()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestUtil::GetProgressQuest(QuestHandle), Index);
	GfWeatherType WeatherType;

	if (not GfQuestTaskUtil::GetWeatherType(WeatherType, TaskInfo))
	{
		return false;
	}

	SetNumber(WeatherType);

	return true;
}

bool GfMenuQuestAdapter::Update_Img_TaskTime1()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestUtil::GetProgressQuest(QuestHandle), Index);
	GfTimeRange TimeRange;

	if (not GfQuestTaskUtil::GetTimeRange(TimeRange, TaskInfo))
	{
		return false;
	}

	if (TimeRange == GfTimeRange_Daytime)
	{
		SetNumber(GfTimeRange_Morning);
	}
	else if (TimeRange == GfTimeRange_Nighttime)
	{
		SetNumber(GfTimeRange_Evening);
	}
	else
	{
		SetNumber(TimeRange);
	}

	return true;
}

bool GfMenuQuestAdapter::Update_Img_TaskTime2()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestUtil::GetProgressQuest(QuestHandle), Index);
	GfTimeRange TimeRange;

	if (not GfQuestTaskUtil::GetTimeRange(TimeRange, TaskInfo))
	{
		return false;
	}

	if (TimeRange == GfTimeRange_Daytime)
	{
		SetNumber(GfTimeRange_Noontime);
	}
	else if (TimeRange == GfTimeRange_Nighttime)
	{
		SetNumber(GfTimeRange_LateNight);
	}
	else
	{
		return false;
	}

	return true;
}

bool GfMenuQuestAdapter::Update_Img_TaskTime3()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestUtil::GetProgressQuest(QuestHandle), Index);
	GfTimeRange TimeRange;

	if (not GfQuestTaskUtil::GetTimeRange(TimeRange, TaskInfo))
	{
		return false;
	}

	if (TimeRange == GfTimeRange_Daytime)
	{
		SetNumber(GfTimeRange_Afternoon);
	}
	else if (TimeRange == GfTimeRange_Nighttime)
	{
		SetNumber(GfTimeRange_Dawn);
	}
	else
	{
		return false;
	}

	return true;
}

bool GfMenuQuestAdapter::Update_Disp_TaskHasConditions()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestUtil::GetProgressQuest(QuestHandle), Index);
	GfWeatherType WeatherType;
	GfTimeRange TimeRange;
	mm::InlineVector<uint16, 3> RequiredCharIds;

	if (GfQuestTaskUtil::GetWeatherType(WeatherType, TaskInfo))
	{
		return true;
	}

	if (GfQuestTaskUtil::GetTimeRange(TimeRange, TaskInfo))
	{
		return true;
	}

	if (GfQuestTaskUtil::GetRequiredCharacters(RequiredCharIds, TaskInfo))
	{
		return true;
	}

	return false;
}

bool GfMenuQuestAdapter::Update_Disp_TaskComplete()
{
	GfQuestTaskInfo TaskInfo = GfQuestTaskUtil::GetInfo(GfQuestUtil::GetProgressQuest(QuestHandle), Index);

	return GfQuestTaskUtil::IsCompleteFlag(TaskInfo);
}

bool GfMenuQuestAdapter::Update_Disp_Clear()
{
	return GfQuestUtil::IsComplete(QuestHandle);
}

bool GfMenuQuestAdapter::Update_Disp_Active()
{
	return QuestHandle == GfQuestManager::GetCurrentQuest();
}

bool GfMenuQuestAdapter::Update_Img_Icon()
{
	uint32 IconId = GfQuestListAcc::GetIcon(QuestHandle);

	if (not IconId)
	{
		return false;
	}

	SetNumber(IconId);

	return true;
}

bool GfMenuQuestAdapter::Update_Num_ClearChildQuestCount()
{
	if (GfQuestUtil::IsComplete(QuestHandle))
	{
		return false;
	}

	SetNumber(GfQuestUtil::GetCompleteChildQuestCount(GfQuestUtil::GetParent(QuestHandle)) + 1);

	return true;
}
