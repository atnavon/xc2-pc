#include "SeqInfo.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gf/GfBdat_EVT_listList.h"
#include "gf/GfManager.h"

event::SeqInfo::SeqInfo()
{
	Clear();
}

event::SeqInfo::SeqInfo(uint32 InEventId)
{
	Setup(InEventId);
}

event::SeqInfo::SeqInfo(const char* InEventName)
{
	Setup(InEventName);
}

event::SeqInfo::~SeqInfo()
{
}

void event::SeqInfo::Setup(uint32 InEventId)
{
	for (uint32 IterListId : EVT_listList)
	{
		const bdat::Sheet* EventSheet = fw::BdatManager::GetSheet(EVT_listList_listSeat(IterListId));

		if (EventSheet->IsValidRowId(InEventId))
		{
			Setup(EventSheet, EventSheet->GetString("evtName", InEventId), InEventId);

			return;
		}
	}

	Clear();
}

void event::SeqInfo::Setup(const char* InEventName)
{
	for (uint32 IterListId : EVT_listList)
	{
		const bdat::Sheet* EventSheet = fw::BdatManager::GetSheet(EVT_listList_listSeat(IterListId));

		for (uint32 IterEventId : EventSheet)
		{
			if (mm::String::Equals(EventSheet->GetString("evtName", IterEventId), InEventName))
			{
				Setup(EventSheet, InEventName, IterEventId);

				return;
			}
		}
	}

	Clear();
}

void event::SeqInfo::Setup(const bdat::Sheet* InSheet, const char* InEventName, uint32 InEventId)
{
	bValid = true;
	EventName = InEventName;
	EventId = InEventId;

	StartChangeId = InSheet->GetUInt16("chgStID", InEventId);
	EndChangeId = InSheet->GetUInt16("chgEdID", InEventId);
	Category = event::SeqCategory(InSheet->GetUInt8("category", InEventId));
	MstxtName = InSheet->GetString("mstxt", InEventId);
	bText = InSheet->GetUInt8("text", InEventId) != 0;
	Weather = InSheet->GetUInt8("weather", InEventId);
	Clock = InSheet->GetString("clock", InEventId);
	bClockStop = InSheet->GetUInt8("clockStop", InEventId);
	CloudSea = InSheet->GetUInt8("cloud", InEventId);
	bStartFadeOut = InSheet->GetUInt8("opFadeOutEnable", InEventId) != 0;
	StartFadeOutDuration = InSheet->GetUInt16("opFadeOut", InEventId);
	StartFadeDelay = InSheet->GetUInt16("opFadeWait", InEventId);
	bStartFadeIn = InSheet->GetUInt8("opFadeInEnable", InEventId) != 0;
	StartFadeInDuration = InSheet->GetUInt16("opFadeIn", InEventId);
	StartFadeColorR = InSheet->GetUInt8("opFadeColR", InEventId);
	StartFadeColorG = InSheet->GetUInt8("opFadeColG", InEventId);
	StartFadeColorB = InSheet->GetUInt8("opFadeColB", InEventId);
	bEndFadeOut = InSheet->GetUInt8("edFadeOutEnable", InEventId) != 0;
	EndFadeOutDuration = InSheet->GetUInt16("edFadeOut", InEventId);
	EndFadeDelay = InSheet->GetUInt16("edFadeWait", InEventId);
	bEndFadeIn = InSheet->GetUInt8("edFadeInEnable", InEventId) != 0;
	EndFadeInDuration = InSheet->GetUInt16("edFadeIn", InEventId);
	EndFadeColorR = InSheet->GetUInt8("edFadeColR", InEventId);
	EndFadeColorG = InSheet->GetUInt8("edFadeColG", InEventId);
	EndFadeColorB = InSheet->GetUInt8("edFadeColB", InEventId);

	if (GfManager::IsExecModeTheater() and not bEndFadeOut)
	{
		bEndFadeOut = true;
		EndFadeOutDuration = 10;
		EndFadeDelay = 0;
		EndFadeColorR = 0;
		EndFadeColorG = 0;
		EndFadeColorB = 0;
	}

	StartMapJumpId = InSheet->GetUInt16("stFormID", InEventId);
	EndMapJumpId = InSheet->GetUInt16("edFormID", InEventId);
	bStartBgm = InSheet->GetUInt8("opBgm", InEventId) != 0;
	bEndBgm = InSheet->GetUInt8("edBgm", InEventId) != 0;
	bHideNpc = InSheet->GetUInt8("hideNpc", InEventId) != 0;
	bHideEnemy = InSheet->GetUInt8("hideEne", InEventId) != 0;
	bHideMob = InSheet->GetUInt8("hideMob", InEventId) != 0;
	bHideMap = InSheet->GetUInt8("hideMap", InEventId) != 0;
	OutsiderTarget = InSheet->GetUInt16("outsiderOpt", InEventId);
	bOutsiderEnable = InSheet->GetUInt8("outsiderEnable", InEventId) != 0;
	OutsiderType = InSheet->GetUInt8("outsiderType", InEventId);
	OutsiderPosX = InSheet->GetFloat("outsiderX", InEventId);
	OutsiderPosY = InSheet->GetFloat("outsiderY", InEventId);
	OutsiderPosZ = InSheet->GetFloat("outsiderZ", InEventId);
	OutsiderRadius = InSheet->GetFloat("outsiderR", InEventId);
	NextEventId = InSheet->GetUInt16("nextID", InEventId);
	LinkEventId = InSheet->GetUInt16("linkID", InEventId);

	if (InSheet->GetProperty("nextIDtheater"))
	{
		NextEventIdTheater = InSheet->GetUInt16("nextIDtheater", InEventId);
	}
	else
	{
		NextEventIdTheater = false;
	}

	bDispJiji = InSheet->GetUInt8("jijiDisp", InEventId) != 0;
	bHideWeapon = InSheet->GetUInt16("wpnDisp", InEventId) != 0;
	ColorFilterNearId = InSheet->GetUInt16("colFilterNear", InEventId);
	ColorFilterFarId = InSheet->GetUInt16("colFilterFar", InEventId);

	if (const bdat::Property* Property = InSheet->GetProperty("envSeam"))
	{
		EnvSeamEventId = InSheet->GetUInt16(Property, InEventId);
	}
	else
	{
		EnvSeamEventId = 0;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("evtLight"))
	{
		LightName = InSheet->GetString(Property, InEventId);
	}
	else
	{
		LightName = "";
	}

	if (const bdat::Property* Property = InSheet->GetProperty("hood"))
	{
		bUseHood = InSheet->GetUInt8(Property, InEventId) != 0;
	}
	else
	{
		bUseHood = true;
	}

	bVoice = InSheet->GetUInt8("voice", InEventId) != 0;

	if (const bdat::Property* Property = InSheet->GetProperty("cssnd"))
	{
		bCutsceneSound = InSheet->GetUInt8(Property, InEventId) != 0;
	}
	else
	{
		bCutsceneSound = false;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("centerForm"))
	{
		CenterFormationId = InSheet->GetUInt16(Property, InEventId);
	}
	else
	{
		CenterFormationId = 0;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("centerID"))
	{
		CenterNpcId = InSheet->GetUInt16(Property, InEventId);
	}
	else
	{
		CenterNpcId = 0;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("centerX"))
	{
		CenterX = InSheet->GetFloat(Property, InEventId);
	}
	else
	{
		CenterX = 0.0f;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("centerY"))
	{
		CenterY = InSheet->GetFloat(Property, InEventId);
	}
	else
	{
		CenterY = 0.0f;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("centerZ"))
	{
		CenterZ = InSheet->GetFloat(Property, InEventId);
	}
	else
	{
		CenterZ = 0.0f;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("centerR"))
	{
		CenterRot = mm::Math::DegToRad(InSheet->GetFloat(Property, InEventId));
	}
	else
	{
		CenterRot = 0.0f;
	}

	if (const bdat::Property* Property = InSheet->GetProperty("toneMap"))
	{
		TonemapStrength = InSheet->GetFloat(Property, InEventId);
	}
	else
	{
		TonemapStrength = 0.0f;
	}
}

void event::SeqInfo::Clear()
{
	bValid = false;
	Category = event::SeqCategory_None;
	MstxtName = "";
	EventId = 0;
	StartChangeId = 0;
	EndChangeId = 0;
	bText = false;
	Weather = 0;
	Clock = "";
	bClockStop = false;
	CloudSea = 0;
	bStartFadeOut = false;
	StartFadeOutDuration = 0;
	StartFadeDelay = 0;
	bStartFadeIn = false;
	StartFadeInDuration = 0;
	StartFadeColorR = 0;
	StartFadeColorG = 0;
	StartFadeColorB = 0;
	bEndFadeOut = false;
	EndFadeOutDuration = 0;
	EndFadeDelay = 0;
	bEndFadeIn = false;
	EndFadeInDuration = 0;
	EndFadeColorR = 0;
	EndFadeColorG = 0;
	EndFadeColorB = 0;
	StartMapJumpId = 0;
	EndMapJumpId = 0;
	bStartBgm = true;
	bEndBgm = false;
	bHideNpc = false;
	bHideEnemy = false;
	bHideMob = false;
	bHideMap = false;
	bOutsiderEnable = false;
	OutsiderType = 0;
	OutsiderPosX = 0.0f;
	OutsiderPosY = 0.0f;
	OutsiderPosZ = 0.0f;
	OutsiderRadius = 0.0f;
	NextEventId = 0;
	LinkEventId = 0;
	NextEventIdTheater = 0;
	bDispJiji = false;
	bHideWeapon = false;
	ColorFilterNearId = 0;
	ColorFilterFarId = 0;
	EnvSeamEventId = 0;
	LightName = "";
	CenterNpcId = 0;
	CenterX = 0.0f;
	CenterY = 0.0f;
	CenterZ = 0.0f;
	CenterRot = 0.0f;
	CenterFormationId = 0;
	TonemapStrength = 0.0f;
	EventName.Clear();
}

bool event::SeqInfo::IsValid() const
{
	return bValid;
}

const char* event::SeqInfo::GetName() const
{
	return EventName;
}

uint32 event::SeqInfo::GetEventId() const
{
	return EventId;
}

uint32 event::SeqInfo::GetStartChangeId() const
{
	return StartChangeId;
}

uint32 event::SeqInfo::GetEndChangeId() const
{
	return EndChangeId;
}

event::SeqCategory event::SeqInfo::GetCategory() const
{
	return Category;
}

const char* event::SeqInfo::GetMstxtName() const
{
	return MstxtName;
}

bool event::SeqInfo::IsText() const
{
	return bText;
}

uint8 event::SeqInfo::GetWeather() const
{
	return Weather;
}

const char* event::SeqInfo::GetClock() const
{
	return Clock;
}

bool event::SeqInfo::IsClockStop() const
{
	return bClockStop;
}

uint8 event::SeqInfo::GetCloudSea() const
{
	return CloudSea;
}

bool event::SeqInfo::GetStartFadeOutEnable() const
{
	return bStartFadeOut;
}

uint32 event::SeqInfo::GetStartFadeOutDuration() const
{
	return StartFadeOutDuration;
}

uint32 event::SeqInfo::GetStartFadeWait() const
{
	return StartFadeDelay;
}

bool event::SeqInfo::GetStartFadeInEnable() const
{
	return bStartFadeIn;
}

uint32 event::SeqInfo::GetStartFadeInDuration() const
{
	return StartFadeInDuration;
}

mm::Col4 event::SeqInfo::GetStartFadeColor() const
{
	return mm::Col4(StartFadeColorR / 100.0f, StartFadeColorG / 100.0f, StartFadeColorB / 100.0f, 1.0f);
}

bool event::SeqInfo::GetEndFadeOutEnable() const
{
	return bEndFadeOut;
}

uint32 event::SeqInfo::GetEndFadeOutDuration() const
{
	return EndFadeOutDuration;
}

uint32 event::SeqInfo::GetEndFadeWait() const
{
	return EndFadeDelay;
}

bool event::SeqInfo::GetEndFadeInEnable() const
{
	return bEndFadeIn;
}

uint32 event::SeqInfo::GetEndFadeInDuration() const
{
	return EndFadeInDuration;
}

mm::Col4 event::SeqInfo::GetEndFadeColor() const
{
	return mm::Col4(EndFadeColorR / 100.0f, EndFadeColorG / 100.0f, EndFadeColorB / 100.0f, 1.0f);
}

uint16 event::SeqInfo::GetStartMapJumpId() const
{
	return StartMapJumpId;
}

uint16 event::SeqInfo::GetEndMapJumpId() const
{
	return EndMapJumpId;
}

bool event::SeqInfo::GetStartBgmEnable() const
{
	return bStartBgm;
}

bool event::SeqInfo::GetEndBgmEnable() const
{
	return bEndBgm;
}

bool event::SeqInfo::IsHideNpc() const
{
	return bHideNpc;
}

bool event::SeqInfo::IsHideEnemy() const
{
	return bHideEnemy;
}

bool event::SeqInfo::IsHideMob() const
{
	return bHideMob;
}

bool event::SeqInfo::IsHideMap() const
{
	return bHideMap;
}

uint32 event::SeqInfo::GetOutsiderTarget() const
{
	return OutsiderTarget;
}

bool event::SeqInfo::IsOutsiderEnable() const
{
	return bOutsiderEnable;
}

uint32 event::SeqInfo::GetOutsiderType() const
{
	return OutsiderType;
}

mm::Vec3 event::SeqInfo::GetOutsiderPos() const
{
	return mm::Vec3(OutsiderPosX, OutsiderPosY, OutsiderPosZ);
}

float event::SeqInfo::GetOutsiderRadius() const
{
	return OutsiderRadius;
}

uint32 event::SeqInfo::GetNextEventId() const
{
	return NextEventId;
}

uint32 event::SeqInfo::GetLinkEventId() const
{
	return LinkEventId;
}

uint32 event::SeqInfo::GetNextEventIdTheater() const
{
	return NextEventIdTheater;
}

bool event::SeqInfo::IsDispJiji() const
{
	return bDispJiji;
}

bool event::SeqInfo::IsHideWeapon() const
{
	return bHideWeapon;
}

uint32 event::SeqInfo::GetColorFilterNearId() const
{
	return ColorFilterNearId;
}

uint32 event::SeqInfo::GetColorFilterFarId() const
{
	return ColorFilterFarId;
}

uint32 event::SeqInfo::GetEnvSeamEventId() const
{
	return EnvSeamEventId;
}

const char* event::SeqInfo::GetLightName() const
{
	return LightName;
}

bool event::SeqInfo::IsTalk() const
{
	return Category == event::SeqCategory_Talk;
}

bool event::SeqInfo::IsField() const
{
	return Category == event::SeqCategory_Field;
}

bool event::SeqInfo::IsStory() const
{
	return Category == event::SeqCategory_Story;
}

bool event::SeqInfo::IsCutscene() const
{
	return Category == event::SeqCategory_Cutscene;
}

bool event::SeqInfo::IsMovie() const
{
	return Category == event::SeqCategory_Movie;
}

bool event::SeqInfo::IsUseHood() const
{
	return bUseHood;
}

bool event::SeqInfo::IsVoice() const
{
	return bVoice;
}

bool event::SeqInfo::IsCutsceneSound() const
{
	return bCutsceneSound;
}

uint32 event::SeqInfo::GetCenterNpcId() const
{
	return CenterNpcId;
}

float event::SeqInfo::GetCenterX() const
{
	return CenterX;
}

float event::SeqInfo::GetCenterY() const
{
	return CenterY;
}

float event::SeqInfo::GetCenterZ() const
{
	return CenterZ;
}

float event::SeqInfo::GetCenterRot() const
{
	return CenterRot;
}

uint32 event::SeqInfo::GetCenterFormationId() const
{
	return CenterFormationId;
}

float event::SeqInfo::GetTonemapStrength() const
{
	return TonemapStrength;
}
