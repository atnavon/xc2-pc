#include "GfMenuSkillAdapter.h"

#include "GfDataDriver.h"
#include "GfDataDriverSkill.h"
#include "GfMenuReference.h"

#include "ui/ObjPluginColor.h"

class GfMenuSkillReferenceDriverConverter : public IGfMenuSkillConverter
{
public:
	MM_RTTI_CHILD(GfMenuSkillReferenceDriverConverter, IGfMenuSkillConverter);

	virtual uint32 GetDriverId() override
	{
		return GfMenuReference::GetDriver(DriverRefIndex);
	}

	virtual uint32 GetLine() override
	{
		return Line;
	}

	virtual uint32 GetLevel() override
	{
		return Level;
	}

	virtual uint32 GetRound() override
	{
		return GfMenuReference::GetNumber(RoundRefIndex);
	}

	uint32 DriverRefIndex = NO_INDEX;
	uint32 Line = NO_INDEX;
	uint32 Level = NO_INDEX;
	uint32 RoundRefIndex = NO_INDEX;
};

class GfMenuSkillReferenceDriverLineLevelConverter : public IGfMenuSkillConverter
{
public:
	MM_RTTI_CHILD(GfMenuSkillReferenceDriverLineLevelConverter, IGfMenuSkillConverter);

	virtual uint32 GetDriverId() override
	{
		return GfMenuReference::GetDriver(DriverRefIndex);
	}

	virtual uint32 GetLine() override
	{
		return GfMenuReference::GetNumber(LineRefIndex);
	}

	virtual uint32 GetLevel() override
	{
		return GfMenuReference::GetNumber(LevelRefIndex);
	}

	virtual uint32 GetRound() override
	{
		return GfMenuReference::GetNumber(RoundRefIndex);
	}

	uint32 DriverRefIndex = NO_INDEX;
	uint32 LineRefIndex = NO_INDEX;
	uint32 LevelRefIndex = NO_INDEX;
	uint32 RoundRefIndex = NO_INDEX;
};

GfMenuSkillAdapter* GfMenuSkillAdapter::Create(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound, bool bInAutoUpdate)
{
	bool (GfMenuSkillAdapter::* Callback)();
	GfMenuAdapterPluginParams PluginParams;

	switch (InMode)
	{
		case GfMenuSkillAdapterMode_Text_Name:
			Callback = &GfMenuSkillAdapter::Update_Text_Name;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuSkillAdapterMode_Text_Caption:
			Callback = &GfMenuSkillAdapter::Update_Text_Caption;
			PluginParams.Type = GfMenuAdapterPluginType_Text;
			break;
		case GfMenuSkillAdapterMode_Num_SkillPoint:
			Callback = &GfMenuSkillAdapter::Update_Num_SkillPoint;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = GF_SP_MAX;
			break;
		case GfMenuSkillAdapterMode_Img_ReleaseFlagIcon:
			Callback = &GfMenuSkillAdapter::Update_Img_ReleaseFlagIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuSkillAdapterMode_Img_ReleaseFlagColorIcon:
			Callback = &GfMenuSkillAdapter::Update_Img_ReleaseFlagColorIcon;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuSkillAdapterMode_Img_LevelLockIcon:
			Callback = &GfMenuSkillAdapter::Update_Img_LevelLock;
			PluginParams.Type = GfMenuAdapterPluginType_Image;
			break;
		case GfMenuSkillAdapterMode_Num_Learn:
			Callback = &GfMenuSkillAdapter::Update_Num_Learn;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 15;
			break;
		case GfMenuSkillAdapterMode_Num_LearnMax:
			Callback = &GfMenuSkillAdapter::Update_Num_LearnMax;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 15;
			break;
		case GfMenuSkillAdapterMode_Num_LevelUnlock:
			Callback = &GfMenuSkillAdapter::Update_Num_LevelUnlock;
			PluginParams.Type = GfMenuAdapterPluginType_Number;
			PluginParams.Number.Min = 0;
			PluginParams.Number.Max = 15;
			break;
		default:
			MM_UNREACHABLE();
	}

	ui::ObjPlugin* Plugin = GfMenuAdapter::CreatePlugin(InObjHandle, PluginParams);

	if (not Plugin)
	{
		return nullptr;
	}

	GfMenuSkillAdapter* Adapter = mm::New<GfMenuSkillAdapter>(MM_TAG_ALLOC(GfMem_Program), Plugin, bInAutoUpdate);

	Adapter->DriverId = InDriverId;
	Adapter->Line = InLine;
	Adapter->Level = InLevel;
	Adapter->Level = InRound;
	Adapter->Callback.Bind(Adapter, Callback);

	return Adapter;
}

GfMenuSkillAdapter* GfMenuSkillAdapter::CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, IGfMenuSkillConverter* InConverter, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	uint32 DriverId = InConverter->GetDriverId();
	uint32 Line = InConverter->GetLine();
	uint32 Level = InConverter->GetLevel();
	uint32 Round = InConverter->GetRound();

	GfMenuSkillAdapter* Adapter = GfMenuSkillAdapter::Create(InObjHandle, InMode, DriverId, Line, Level, Round, bInAutoUpdate);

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

GfMenuSkillAdapter* GfMenuSkillAdapter::CreateFromReferenceDriver(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, uint32 InDriverRefIndex, uint32 InLne, uint32 InLevel, uint32 InRoundRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuSkillReferenceDriverConverter* Converter = mm::New<GfMenuSkillReferenceDriverConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;
	Converter->Line = InLne;
	Converter->Level = InLevel;
	Converter->RoundRefIndex = InRoundRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuSkillAdapter* GfMenuSkillAdapter::CreateFromReferenceDriverLineLevel(ui::ObjHandle InObjHandle, GfMenuSkillAdapterMode InMode, uint32 InDriverRefIndex, uint32 InLineRefIndex, uint32 InLevelRefIndex, uint32 InRoundRefIndex, bool bInAutoUpdate)
{
	if (not InObjHandle)
	{
		return nullptr;
	}

	GfMenuSkillReferenceDriverLineLevelConverter* Converter = mm::New<GfMenuSkillReferenceDriverLineLevelConverter>(MM_TAG_ALLOC(GfMem_Program));

	Converter->DriverRefIndex = InDriverRefIndex;
	Converter->LineRefIndex = InLineRefIndex;
	Converter->LevelRefIndex = InLevelRefIndex;
	Converter->RoundRefIndex = InRoundRefIndex;

	return CreateFromConverter(InObjHandle, InMode, Converter, bInAutoUpdate);
}

GfMenuSkillAdapter::GfMenuSkillAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate)
	: GfMenuAdapter(InPlugin, false, bInAutoUpdate)
{
}

GfMenuSkillAdapter::~GfMenuSkillAdapter()
{
	mm::Delete(GfMem_Program, Converter);
}

void GfMenuSkillAdapter::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (Converter)
	{
		uint32 NewDriverId = Converter->GetDriverId();
		uint32 NewLine = Converter->GetLine();
		uint32 NewLevel = Converter->GetLevel();
		uint32 NewRound = Converter->GetRound();

		if (DriverId != NewDriverId or Line != NewLine or Level != NewLevel or Round != NewRound)
		{
			DriverId = NewDriverId;
			Line = NewLine;
			Level = NewLevel;
			Round = NewRound;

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

bool GfMenuSkillAdapter::Update_Text_Name()
{
	if (Line >= GF_DRIVER_SKILL_LINE_MAX)
	{
		return false;
	}

	uint32 SkillId = GfDataDriverSkill::GetSkillId(DriverId, Line, Level, Round);

	if (not SkillId)
	{
		return false;
	}

	ui::Str Name = GfDataDriverSkill::GetName(SkillId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuSkillAdapter::Update_Text_Caption()
{
	if (Line >= GF_DRIVER_SKILL_LINE_MAX)
	{
		return false;
	}

	uint32 SkillId = GfDataDriverSkill::GetSkillId(DriverId, Line, Level, Round);

	if (not SkillId)
	{
		return false;
	}

	ui::Str Name = GfDataDriverSkill::GetEnhanceCaption(SkillId);

	if (not Name)
	{
		return false;
	}

	SetText(Name);

	return true;
}

bool GfMenuSkillAdapter::Update_Num_SkillPoint()
{
	if (Line >= GF_DRIVER_SKILL_LINE_MAX)
	{
		return false;
	}

	uint32 SkillId = GfDataDriver::GetKizunaRingSkillId(DriverId, Line, Level, Round);

	if (SkillId)
	{
		return false;
	}

	SetNumber(GfDataDriverSkill::GetSkillPointCost(DriverId, Line, Level, Round));

	return true;
}

bool GfMenuSkillAdapter::Update_Img_ReleaseFlagIcon()
{
	if (Line >= GF_DRIVER_SKILL_LINE_MAX)
	{
		return false;
	}

	if (GfDataDriver::IsKizunaRingLevelUnlock(DriverId, Level, Round))
	{
		uint32 SkillId = GfDataDriverSkill::GetSkillId(DriverId, Line, Level, Round);
		uint32 Category = GfDataDriverSkill::GetCategory(SkillId);

		SetNumber(6 + Category);
	}
	else
	{
		SetNumber(23);
	}

	return true;
}

bool GfMenuSkillAdapter::Update_Img_ReleaseFlagColorIcon()
{
	if (Line >= GF_DRIVER_SKILL_LINE_MAX)
	{
		return false;
	}

	uint32 SkillId = GfDataDriverSkill::GetSkillId(DriverId, Line, Level, Round);
	uint32 Category = GfDataDriverSkill::GetCategory(SkillId);

	SetNumber(18 + Category);

	return true;
}

bool GfMenuSkillAdapter::Update_Img_LevelLock()
{
	if (Level == 1 or GfDataDriver::IsKizunaRingLevelUnlock(DriverId, Level, Round))
	{
		SetNumber(5);
	}
	else
	{
		SetNumber(11);
	}

	return true;
}

bool GfMenuSkillAdapter::Update_Num_Learn()
{
	SetNumber(GfDataDriver::GetKizunaRingCompleteCount(DriverId, Round));

	return true;
}

bool GfMenuSkillAdapter::Update_Num_LearnMax()
{
	SetNumber(GfDataDriver::GetKizunaRingCount(DriverId));

	return true;
}

bool GfMenuSkillAdapter::Update_Num_LevelUnlock()
{
	if (Line != GF_DRIVER_SKILL_LINE_MAX)
	{
		return false;
	}

	SetNumber(GfDataDriver::GetKizunaRingLevelUnlockNeed(DriverId, Level, Round));

	return true;
}
