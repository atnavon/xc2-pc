#include "GfMenuAchievementAdapter.h"

#include "GfBdat_MNU_MsgKeyAchieve.h"
#include "GfBdat_MNU_MsgPouch.h"
#include "GfBdat_MSG_fld_quest_achievement.h"
#include "GfBdat_MSG_menu_ideacollar_ms.h"
#include "GfBdat_MSG_menu_ms.h"
#include "GfDataAchievement.h"
#include "GfDataBlade.h"
#include "GfDataBladeArts.h"
#include "GfDataBladeSkill.h"
#include "GfDataFieldSkill.h"
#include "GfDataHana.h"
#include "GfGameBladeKizunaRing.h"
#include "GfMenuManager.h"
#include "GfMenuReference.h"
#include "GfQuestUtil.h"
#include "GfSaveData.h"

#include "ui/Str.h"

class GfMenuAchievementReferenceBladeConverter : public IGfMenuAchievementConverter
{
public:
	MM_RTTI_CHILD(GfMenuAchievementReferenceBladeConverter, IGfMenuAchievementConverter);

	virtual uint32 GetBladeId() override
	{
		return GfMenuReference::GetBlade(BladeRefIndex);
	}

	virtual uint32 GetLine() override
	{
		return Line;
	}

	virtual uint32 GetLevel() override
	{
		return Level;
	}

	uint32 BladeRefIndex = NO_INDEX;
	uint32 Line = NO_INDEX;
	uint32 Level = NO_INDEX;
};

class GfMenuAchievementReferenceBladeLineLevelConverter : public IGfMenuAchievementConverter
{
public:
	MM_RTTI_CHILD(GfMenuAchievementReferenceBladeLineLevelConverter, IGfMenuAchievementConverter);

	virtual uint32 GetBladeId() override
	{
		return GfMenuReference::GetBlade(BladeRefIndex);
	}

	virtual uint32 GetLine() override
	{
		return GfMenuReference::GetNumber(LineRefIndex);
	}

	virtual uint32 GetLevel() override
	{
		return GfMenuReference::GetNumber(LevelRefIndex);
	}

	uint32 BladeRefIndex = NO_INDEX;
	uint32 LineRefIndex = NO_INDEX;
	uint32 LevelRefIndex = NO_INDEX;
};

GfMenuAchievementAdapter* GfMenuAchievementAdapter::Create(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, uint32 InBladeId, uint32 InLine, uint32 InLevel, bool bInAutoUpdate)
{
	bool (GfMenuAchievementAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuAchievementAdapterMode_Img_AchievementReleaseFlagIcon:
			Callback = &GfMenuAchievementAdapter::Update_Img_AchievementReleaseFlagIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementCategory:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementCategory;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuAchievementAdapterMode_Text_AchievementTitle:
			Callback = &GfMenuAchievementAdapter::Update_Text_AchievementTitle;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuAchievementAdapterMode_Text_AchievementResult:
			Callback = &GfMenuAchievementAdapter::Update_Text_AchievementResult;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuAchievementAdapterMode_Img_AchievementIcon:
			Callback = &GfMenuAchievementAdapter::Update_Img_AchievementIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementVoiceCategory:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementVoiceCategory;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementVoiceAfter:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementVoiceAfter;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementDifficulty:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementDifficulty;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = 5;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementQuest:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementQuest;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementSetCategory:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementSetCategory;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 12;
			break;
		case GfMenuAchievementAdapterMode_Num_AchievementSetAbilityLevel:
			Callback = &GfMenuAchievementAdapter::Update_Num_AchievementSetAbilityLevel;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 1;
			PluginParams.Number.Max = 5;
			break;
		case GfMenuAchievementAdapterMode_Img_AchievementTypeIcon:
			Callback = &GfMenuAchievementAdapter::Update_Img_AchievementTypeIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuAchievementAdapterMode_Img_AchievementCategoryIcon:
			Callback = &GfMenuAchievementAdapter::Update_Img_AchievementCategoryIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuAchievementAdapterMode_Col_AchievementReleaseFlagColor:
			Callback = &GfMenuAchievementAdapter::Update_Col_AchievementReleaseFlagColor;
			PluginParams.Type = GfMenuAdapterPluginType_Color;
			break;
		case GfMenuAchievementAdapterMode_Num_LearnNum:
			Callback = &GfMenuAchievementAdapter::Update_Num_LearnNum;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuAchievementAdapterMode_Num_LearnMax:
			Callback = &GfMenuAchievementAdapter::Update_Num_LearnMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 99;
			break;
		case GfMenuAchievementAdapterMode_Num_QuestNum:
			Callback = &GfMenuAchievementAdapter::Update_Num_QuestNum;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999999;
			break;
		case GfMenuAchievementAdapterMode_Num_QuestMax:
			Callback = &GfMenuAchievementAdapter::Update_Num_QuestMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 9999999;
			break;
		case GfMenuAchievementAdapterMode_Text_IdeaText:
			Callback = &GfMenuAchievementAdapter::Update_Text_IdeaText;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuAchievementAdapterMode_Img_IdeaIcon:
			Callback = &GfMenuAchievementAdapter::Update_Img_IdeaIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuAchievementAdapterMode_Text_QuestCaption:
			Callback = &GfMenuAchievementAdapter::Update_Text_QuestCaption;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuAchievementAdapterMode_Text_QuestResult:
			Callback = &GfMenuAchievementAdapter::Update_Text_QuestResult;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuAchievementAdapterMode_Img_KeyIcon:
			Callback = &GfMenuAchievementAdapter::Update_Img_KeyIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuAchievementAdapterMode_Disp_NetabareOk:
			Callback = &GfMenuAchievementAdapter::Update_Disp_NetabareOk;
			PluginParams.Type = GfMenuAdapterPluginType_Disp;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuAchievementAdapter* Adapter = mm::New<GfMenuAchievementAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->BladeId = InBladeId;
	Adapter->Line = InLine;
	Adapter->Level = InLevel;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuAchievementAdapter* GfMenuAchievementAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, IGfMenuAchievementConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 BladeId = InConverter->GetBladeId();
	uint32 Line = InConverter->GetLine();
	uint32 Level = InConverter->GetLevel();

	GfMenuAchievementAdapter* Adapter = GfMenuAchievementAdapter::Create(InObjHandle, InMode, BladeId, Line, Level, bInAutoUpdate);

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

GfMenuAchievementAdapter* GfMenuAchievementAdapter::CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, uint32 InBladeRefIndex, uint32 InLine, uint32 InLevel, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuAchievementReferenceBladeConverter* Converter = mm::New<GfMenuAchievementReferenceBladeConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;
	Converter->Line = InLine;
	Converter->Level = InLevel;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuAchievementAdapter* GfMenuAchievementAdapter::CreateFromReferenceBladeLineLevel(ui::ObjHandle InObjHandle, GfMenuAchievementAdapterMode InMode, uint32 InBladeRefIndex, uint32 InLineRefIndex, uint32 InLevelRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuAchievementReferenceBladeLineLevelConverter* Converter = mm::New<GfMenuAchievementReferenceBladeLineLevelConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->BladeRefIndex = InBladeRefIndex;
	Converter->LineRefIndex = InLineRefIndex;
	Converter->LevelRefIndex = InLevelRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuAchievementAdapter::GfMenuAchievementAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuAchievementAdapter::~GfMenuAchievementAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuAchievementAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewBladeId = Converter->GetBladeId();
		uint32 NewLine = Converter->GetLine();
		uint32 NewLevel = Converter->GetLevel();

		if (BladeId != NewBladeId or Line != NewLine or Level != NewLevel)
		{
			BladeId = NewBladeId;
			Line = NewLine;
			Level = NewLevel;

			SetUpdate();
		}
	}

	if (IsUpdate() and Callback)
	{
		bool bDisp = Callback();

		SetDisp(bDisp);

		GfMenuAdapter::Update(InUpdateInfo);
	}
}

bool GfMenuAchievementAdapter::Update_Img_AchievementReleaseFlagIcon()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementCategory()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementCategory(BladeId, Line, Level));

	return true;
}

bool GfMenuAchievementAdapter::Update_Text_AchievementTitle()
{
	if (Line == GfBladeAchievementLine_Key and Level == 1)
	{
		return false;
	}

	GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);

	if (ReleaseType == GfBladeAchievementReleaseType_Invalid)
	{
		return false;
	}

	ui::Str SkillMessage = GfDataBlade::GetTaskSkillMessage(BladeId, Line, Level);

	if (not SkillMessage)
	{
		return false;
	}

	SetText(SkillMessage);

	return true;
}

bool GfMenuAchievementAdapter::Update_Text_AchievementResult()
{
	GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);

	if (ReleaseType == GfBladeAchievementReleaseType_Invalid)
	{
		return false;
	}

	ui::Str ResultMessage = GfGameBladeKizunaRing::GetAchievementResultMessage(BladeId, Line, Level);

	if (ResultMessage)
	{
		SetText(ResultMessage);

		return true;
	}

	if (Line == GfBladeAchievementLine_Key)
	{
		if (Level > 1)
		{
			uint32 KizunaLinkKeyLevel = GfDataBlade::GetKizunaLinkKeyLevel(BladeId);
			uint32 KeyId = Level;

			if (Level == 3 and KizunaLinkKeyLevel == 3)
			{
				KeyId = 6;
			}
			else if (Level == 5 and KizunaLinkKeyLevel == 5)
			{
				KeyId = 7;
			}

			SetText(ui::Str(fld_quest_achievement, MNU_MsgKeyAchieve_name(KeyId)));

			return true;
		}
	}
	else if (GfDataHana::IsValid(BladeId))
	{
		SetText(ui::Str(menu_ms, MNU_MsgPouch_name(3)));

		return true;
	}

	return false;
}

bool GfMenuAchievementAdapter::Update_Img_AchievementIcon()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementIcon(BladeId, Line, Level));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementVoiceCategory()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementVoiceCategory(BladeId, Line, Level));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementVoiceAfter()
{
	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementDifficulty()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementDifficulty(BladeId, Line, Level));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementQuest()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementQuest(BladeId, Line, Level));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementSetCategory()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementSetCategory(BladeId, Line));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_AchievementSetAbilityLevel()
{
	SetNumber(GfGameBladeKizunaRing::GetAchievementSetAbilityLevel(BladeId, Line));

	return true;
}

bool GfMenuAchievementAdapter::Update_Img_AchievementTypeIcon()
{
	GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);
	uint32 ImageIndex;

	if (Line == GfBladeAchievementLine_Key)
	{
		if (Level == 1)
		{
			return false;
		}

		if (mm::OneOf(ReleaseType, GfBladeAchievementReleaseType_Clear, GfBladeAchievementReleaseType_Default))
		{
			ImageIndex = 5;
		}
		else
		{
			ImageIndex = 11;
		}
	}
	else
	{
		if (ReleaseType == GfBladeAchievementReleaseType_Invalid)
		{
			ImageIndex = 10;
		}
		else if (ReleaseType == GfBladeAchievementReleaseType_Locked)
		{
			ImageIndex = 23;
		}
		else
		{
			GfBladeAchievementType AchievementType;
			uint32 AchievementIndex;

			if (GfDataAchievement::GetType(Line, AchievementType, AchievementIndex))
			{
				ImageIndex = 12 + AchievementType;
			}
			else
			{
				ImageIndex = 10;
			}
		}
	}

	SetNumber(ImageIndex);

	return true;
}

bool GfMenuAchievementAdapter::Update_Img_AchievementCategoryIcon()
{
	if (Line == GfBladeAchievementLine_Key and Level == 1)
	{
		return false;
	}

	GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);

	if (ReleaseType == GfBladeAchievementReleaseType_Invalid)
	{
		return false;
	}

	GfBladeAchievementType AchievementType;
	uint32 AchievementIndex;

	if (not GfDataAchievement::GetType(Line, AchievementType, AchievementIndex))
	{
		return false;
	}

	switch (AchievementType)
	{
		case GfBladeAchievementType_Art:
			SetNumber(0);
			break;
		case GfBladeAchievementType_Skill:
			SetNumber(3);
			break;
		case GfBladeAchievementType_FieldSkill:
			SetNumber(1);
			break;
		case GfBladeAchievementType_Key:
			SetNumber(9);
			break;
	}

	return true;
}

bool GfMenuAchievementAdapter::Update_Col_AchievementReleaseFlagColor()
{
	GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);

	if (mm::OneOf(ReleaseType, GfBladeAchievementReleaseType_Clear, GfBladeAchievementReleaseType_Default))
	{
		SetColorMul("white");
	}
	else if (not mm::OneOf(ReleaseType, GfBladeAchievementReleaseType_Invalid, GfBladeAchievementReleaseType_Locked))
	{
		SetColorMul("black");
	}

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_LearnNum()
{
	SetNumber(GfDataBlade::GetKizunaRingCompleteCount(BladeId));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_LearnMax()
{
	SetNumber(GfDataBlade::GetKizunaRingCount(BladeId));

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_QuestNum()
{
	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(BladeId, Line);
	uint32 QuestCount;
	uint32 QuestMax;

	if (not GfQuestUtil::GetDispCount(QuestCount, QuestMax, AchievementData.Quests[Level -1]))
	{
		return false;
	}

	SetNumber(QuestCount);

	return true;
}

bool GfMenuAchievementAdapter::Update_Num_QuestMax()
{
	const GfBladeAchievementData& AchievementData = GfDataBlade::GetAchievementData(BladeId, Line);
	uint32 QuestCount;
	uint32 QuestMax;

	if (not GfQuestUtil::GetDispCount(QuestCount, QuestMax, AchievementData.Quests[Level - 1]))
	{
		return false;
	}

	SetNumber(QuestMax);

	return true;
}

bool GfMenuAchievementAdapter::Update_Text_IdeaText()
{
	GfIdea Idea;
	uint32 Value;

	if (not GfQuestUtil::GetResultIdea(Idea, Value, BladeId, Line, Level))
	{
		return false;
	}

	if (Value == 0)
	{
		return false;
	}

	SetText(ui::Str(menu_ideacollar_ms, Idea + 1));

	return true;
}

bool GfMenuAchievementAdapter::Update_Img_IdeaIcon()
{
	GfIdea Idea;
	uint32 Value;

	if (not GfQuestUtil::GetResultIdea(Idea, Value, BladeId, Line, Level))
	{
		return false;
	}

	if (not Value)
	{
		return false;
	}

	SetNumber(Idea);

	return true;
}

bool GfMenuAchievementAdapter::Update_Text_QuestCaption()
{
	if (not GfGameBladeKizunaRing::IsDispConditionOk(BladeId, Line, Level))
	{
		SetText(ui::Str(menu_ms, MNU_MsgPouch_name(1)));

		return true;
	}

	ui::Str TitleMessage = GfDataBlade::GetTaskTitleMessage(BladeId, Line, Level);

	if (not TitleMessage)
	{
		return false;
	}

	TitleMessage.SetTag(0);

	if (not TitleMessage.GetLength())
	{
		return false;
	}

	ui::Str SkillMessage = GfDataBlade::GetTaskSkillMessage(BladeId, Line, Level);

	if (not SkillMessage)
	{
		return false;
	}

	SkillMessage.SetTag(0);

	GfMenuReference::SetString(0, SkillMessage);

	SetText(TitleMessage);

	return true;
}

bool GfMenuAchievementAdapter::Update_Text_QuestResult()
{
	ui::Str ResultMessage = GfDataBlade::GetTaskResultMessage(BladeId, Line, Level);

	if (not ResultMessage)
	{
		return false;
	}

	ResultMessage.SetTag(1);

	ui::Str SkillMessage = GfDataBlade::GetTaskSkillMessage(BladeId, Line, Level);

	if (not SkillMessage)
	{
		return false;
	}

	SkillMessage.SetTag(1);

	GfMenuReference::SetString(1, SkillMessage);

	SetText(ResultMessage);

	return true;
}

bool GfMenuAchievementAdapter::Update_Img_KeyIcon()
{
	GfBladeAchievementReleaseType ReleaseType = GfGameBladeKizunaRing::GetAchievementRelease(BladeId, Line, Level);

	if (ReleaseType == GfBladeAchievementReleaseType_Invalid)
	{
		return false;
	}

	uint32 ImageIndex;

	if (Level == 1|| ReleaseType == GfBladeAchievementReleaseType_Clear or ReleaseType == GfBladeAchievementReleaseType_Default)
	{
		ImageIndex = 5;
	}
	else
	{
		ImageIndex = 11;
	}

	SetNumber(ImageIndex);

	return true;
}

bool GfMenuAchievementAdapter::Update_Disp_NetabareOk()
{
	return GfGameBladeKizunaRing::IsDispConditionOk(BladeId, Line, Level);
}
