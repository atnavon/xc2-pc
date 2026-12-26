#pragma once

#include "event.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum SeqCategory : uint8
{
	SeqCategory_None,
	SeqCategory_Talk,
	SeqCategory_Field,
	SeqCategory_Story,
	SeqCategory_Cutscene,
	SeqCategory_Movie,
};

class SeqInfo : public mm::NoCopy
{
public:
	SeqInfo();
	explicit SeqInfo(uint32 InEventId);
	explicit SeqInfo(const char* InEventName);
	~SeqInfo();
	void Setup(uint32 InEventId);
	void Setup(const char* InEventName);
	void Setup(const bdat::Sheet* InSheet, const char* InEventName, uint32 InEventId);
	void Clear();
	bool IsValid() const;
	const char* GetName() const;
	uint32 GetEventId() const;
	uint32 GetStartChangeId() const;
	uint32 GetEndChangeId() const;
	event::SeqCategory GetCategory() const;
	const char* GetMstxtName() const;
	bool IsText() const;
	uint8 GetWeather() const;
	const char* GetClock() const;
	bool IsClockStop() const;
	uint8 GetCloudSea() const;
	bool GetStartFadeOutEnable() const;
	uint32 GetStartFadeOutDuration() const;
	uint32 GetStartFadeWait() const;
	bool GetStartFadeInEnable() const;
	uint32 GetStartFadeInDuration() const;
	mm::Col4 GetStartFadeColor() const;
	bool GetEndFadeOutEnable() const;
	uint32 GetEndFadeOutDuration() const;
	uint32 GetEndFadeWait() const;
	bool GetEndFadeInEnable() const;
	uint32 GetEndFadeInDuration() const;
	mm::Col4 GetEndFadeColor() const;
	uint16 GetStartMapJumpId() const;
	uint16 GetEndMapJumpId() const;
	bool GetStartBgmEnable() const;
	bool GetEndBgmEnable() const;
	bool IsHideNpc() const;
	bool IsHideEnemy() const;
	bool IsHideMob() const;
	bool IsHideMap() const;
	uint32 GetOutsiderTarget() const;
	bool IsOutsiderEnable() const;
	uint32 GetOutsiderType() const;
	mm::Vec3 GetOutsiderPos() const;
	float GetOutsiderRadius() const;
	uint32 GetNextEventId() const;
	uint32 GetLinkEventId() const;
	uint32 GetNextEventIdTheater() const;
	bool IsDispJiji() const;
	bool IsHideWeapon() const;
	uint32 GetColorFilterNearId() const;
	uint32 GetColorFilterFarId() const;
	uint32 GetEnvSeamEventId() const;
	const char* GetLightName() const;
	bool IsTalk() const;
	bool IsField() const;
	bool IsStory() const;
	bool IsCutscene() const;
	bool IsMovie() const;
	bool IsUseHood() const;
	bool IsVoice() const;
	bool IsCutsceneSound() const;
	uint32 GetCenterNpcId() const;
	float GetCenterX() const;
	float GetCenterY() const;
	float GetCenterZ() const;
	float GetCenterRot() const;
	uint32 GetCenterFormationId() const;
	float GetTonemapStrength() const;

private:
	bool bValid = false;
	event::SeqCategory Category = event::SeqCategory_None;
	const char* MstxtName = nullptr;
	uint32 EventId = 0;
	uint32 StartChangeId = 0;
	uint32 EndChangeId = 0;
	bool bText = false;
	uint8 Weather = 0;
	const char* Clock = nullptr;
	bool bClockStop = false;
	uint8 CloudSea = 0;
	bool bStartFadeOut = false;
	uint16 StartFadeOutDuration = 0;
	uint16 StartFadeDelay = 0;
	bool bStartFadeIn = false;
	uint16 StartFadeInDuration = 0;
	uint8 StartFadeColorR = 0;
	uint8 StartFadeColorG = 0;
	uint8 StartFadeColorB = 0;
	bool bEndFadeOut = false;
	uint16 EndFadeOutDuration = 0;
	uint16 EndFadeDelay = 0;
	bool bEndFadeIn = false;
	uint16 EndFadeInDuration = 0;
	uint8 EndFadeColorR = 0;
	uint8 EndFadeColorG = 0;
	uint8 EndFadeColorB = 0;
	uint16 StartMapJumpId = 0;
	uint16 EndMapJumpId = 0;
	bool bStartBgm = true;
	bool bEndBgm = false;
	bool bHideNpc = false;
	bool bHideEnemy = false;
	bool bHideMob = false;
	bool bHideMap = false;
	uint32 OutsiderTarget = 0;
	bool bOutsiderEnable = false;
	uint32 OutsiderType = 0;
	float OutsiderPosX = 0.0f;
	float OutsiderPosY = 0.0f;
	float OutsiderPosZ = 0.0f;
	float OutsiderRadius = 0.0f;
	uint32 NextEventId = 0;
	uint32 LinkEventId = 0;
	uint32 NextEventIdTheater = 0;
	bool bDispJiji = false;
	bool bHideWeapon = false;
	uint32 ColorFilterNearId = 0;
	uint32 ColorFilterFarId = 0;
	uint32 EnvSeamEventId = 0;
	const char* LightName = "";
	bool bUseHood = false;
	bool bVoice = false;
	bool bCutsceneSound = false;
	uint32 CenterNpcId = 0;
	float CenterX = 0.0f;
	float CenterY = 0.0f;
	float CenterZ = 0.0f;
	float CenterRot = 0.0f;
	uint32 CenterFormationId = 0;
	float TonemapStrength = 0.0f;
	mm::Str64 EventName;
};

MM_NAMESPACE_END()
