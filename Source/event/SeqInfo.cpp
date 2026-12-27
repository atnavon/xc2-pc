#include "SeqInfo.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"

#include "gf/GfBdat_EVT_list.h"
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
			Setup(EventSheet, EVT_list_evtName(InEventId, EventSheet), InEventId);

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
			if (mm::String::Equals(EVT_list_evtName(IterEventId, EventSheet), InEventName))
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
	
	StartChangeId = EVT_list_chgStID(InEventId, InSheet);
	EndChangeId = EVT_list_chgEdID(InEventId, InSheet);
	Category = event::SeqCategory(EVT_list_category(InEventId, InSheet));
	MstxtName = EVT_list_mstxt(InEventId, InSheet);
	bText = EVT_list_text(InEventId, InSheet) != 0;
	Weather = EVT_list_weather(InEventId, InSheet);
	Clock = EVT_list_clock(InEventId, InSheet);
	bClockStop = EVT_list_clockStop(InEventId, InSheet);
	CloudSea = EVT_list_cloud(InEventId, InSheet);
	bStartFadeOut = EVT_list_opFadeOutEnable(InEventId, InSheet) != 0;
	StartFadeOutDuration = EVT_list_opFadeOut(InEventId, InSheet);
	StartFadeDelay = EVT_list_opFadeWait(InEventId, InSheet);
	bStartFadeIn = EVT_list_opFadeInEnable(InEventId, InSheet) != 0;
	StartFadeInDuration = EVT_list_opFadeIn(InEventId, InSheet);
	StartFadeColorR = EVT_list_opFadeColR(InEventId, InSheet);
	StartFadeColorG = EVT_list_opFadeColG(InEventId, InSheet);
	StartFadeColorB = EVT_list_opFadeColB(InEventId, InSheet);
	bEndFadeOut = EVT_list_edFadeOutEnable(InEventId, InSheet) != 0;
	EndFadeOutDuration = EVT_list_edFadeOut(InEventId, InSheet);
	EndFadeDelay = EVT_list_edFadeWait(InEventId, InSheet);
	bEndFadeIn = EVT_list_edFadeInEnable(InEventId, InSheet) != 0;
	EndFadeInDuration = EVT_list_edFadeIn(InEventId, InSheet);
	EndFadeColorR = EVT_list_edFadeColR(InEventId, InSheet);
	EndFadeColorG = EVT_list_edFadeColG(InEventId, InSheet);
	EndFadeColorB = EVT_list_edFadeColB(InEventId, InSheet);

	if (GfManager::IsExecModeTheater() and not bEndFadeOut)
	{
		bEndFadeOut = true;
		EndFadeOutDuration = 10;
		EndFadeDelay = 0;
		EndFadeColorR = 0;
		EndFadeColorG = 0;
		EndFadeColorB = 0;
	}

	StartMapJumpId = EVT_list_stFormID(InEventId, InSheet);
	EndMapJumpId = EVT_list_edFormID(InEventId, InSheet);
	bStartBgm = EVT_list_opBgm(InEventId, InSheet) != 0;
	bEndBgm = EVT_list_edBgm(InEventId, InSheet) != 0;
	bHideNpc = EVT_list_hideNpc(InEventId, InSheet) != 0;
	bHideEnemy = EVT_list_hideEne(InEventId, InSheet) != 0;
	bHideMob = EVT_list_hideMob(InEventId, InSheet) != 0;
	bHideMap = EVT_list_hideMap(InEventId, InSheet) != 0;
	OutsiderTarget = EVT_list_outsiderOpt(InEventId, InSheet);
	bOutsiderEnable = EVT_list_outsiderEnable(InEventId, InSheet) != 0;
	OutsiderType = EVT_list_outsiderType(InEventId, InSheet);
	OutsiderPosX = EVT_list_outsiderX(InEventId, InSheet);
	OutsiderPosY = EVT_list_outsiderY(InEventId, InSheet);
	OutsiderPosZ = EVT_list_outsiderZ(InEventId, InSheet);
	OutsiderRadius = EVT_list_outsiderR(InEventId, InSheet);
	NextEventId = EVT_list_nextID(InEventId, InSheet);
	LinkEventId = EVT_list_linkID(InEventId, InSheet);
	NextEventIdTheater = EVT_list_nextIDtheater(InEventId, InSheet);
	bDispJiji = EVT_list_jijiDisp(InEventId, InSheet) != 0;
	bHideWeapon = EVT_list_wpnDisp(InEventId, InSheet) != 0;
	ColorFilterNearId = EVT_list_colFilterNear(InEventId, InSheet);
	ColorFilterFarId = EVT_list_colFilterFar(InEventId, InSheet);
	EnvSeamEventId = EVT_list_envSeam(InEventId, InSheet);
	LightName = EVT_list_evtLight(InEventId, InSheet);
	bUseHood = EVT_list_hood(InEventId, InSheet) != 0;
	bVoice = EVT_list_voice(InEventId, InSheet) != 0;
	bCutsceneSound = EVT_list_cssnd(InEventId, InSheet) != 0;
	CenterFormationId = EVT_list_centerForm(InEventId, InSheet);
	CenterNpcId = EVT_list_centerID(InEventId, InSheet);
	CenterX = EVT_list_centerX(InEventId, InSheet);
	CenterY = EVT_list_centerY(InEventId, InSheet);
	CenterZ = EVT_list_centerZ(InEventId, InSheet);
	CenterRot = mm::Math::DegToRad(EVT_list_centerR(InEventId, InSheet));
	TonemapStrength = EVT_list_toneMap(InEventId, InSheet);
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
