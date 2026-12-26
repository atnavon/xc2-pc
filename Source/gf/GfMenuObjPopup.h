#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"
#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

enum GfMenuObjPopupType : uint8
{
	GfMenuObjPopupType_None,
	GfMenuObjPopupType_Arts,
	GfMenuObjPopupType_Pouch,
	GfMenuObjPopupType_Idea,
	GfMenuObjPopupType_Achievement,
	GfMenuObjPopupType_Affinity,
	GfMenuObjPopupType_Develop,
	GfMenuObjPopupType_MercAdd,
	GfMenuObjPopupType_MercReturn,
	GfMenuObjPopupType_Quest,
	GfMenuObjPopupType_System,
};

struct GfMenuObjPopupParams
{
	GfMenuObjPopupType Type = GfMenuObjPopupType_None;
	union
	{
		struct
		{
			uint16 DriverId;
			uint16 ArtsId;
		} Arts;
		struct
		{
			uint16 DriverId;
			uint16 ItemId;
			bool bRefill;
		} Pouch;
		struct
		{
			uint16 MapId;
			uint8 Level;
		} Develop;
		struct
		{
			uint16 MapId;
		} MercAdd;
		struct
		{
			uint16 MapId;
			uint16 TeamId;
			uint16 BladeId;
		} MercReturn;
		struct
		{
			uint16 DriverId;
			GfIdea Idea;
			uint8 Level;
		} Idea;
		struct
		{
			uint16 BladeId;
			uint8 Line;
			uint8 Level;
		} Achievement;
		struct
		{
			uint16 BladeId;
			uint16 DriverId;
			uint8 TrustRank;
		} Affinity;
		struct
		{
			GfQuestHandle QuestHandle;
		} Quest;
		struct
		{
			uint16 Id;
		} System;
	};

	GfMenuObjPopupParams()
	{
	}
};

static_assert(sizeof(GfMenuObjPopupParams) == sizeof(uint32) * 3);

UI_EVENT1(GfMenuObjEvent_PopupOpen, 33, GfMenuObjPopupParams, Params);
UI_EVENT1(GfMenuObjEvent_PopupClose, 34, uint32, DuplicateIndex);
UI_EVENT(GfMenuObjEvent_PopupPausePickup, 257);
UI_EVENT1(GfMenuObjEvent_PopupContinuePickup, 258, uint32, DelayFrameCount);

class GfMenuObjPopup : public GfMenuObj
{
public:
	static void Open(const GfMenuObjPopupParams& InParams);
	static void RemoveBlade(uint32 InBladeId);
	static void RemoveAchievement(uint32 InBladeId, uint32 InLine, uint32 InLevel);
	static void RemoveMercReturn(uint32 InMapId, uint32 InTeamId, uint32 InBladeId);
	static void Close(ui::ObjHandle InObjHandle);
	static void CloseAll();
	static void PausePickup();
	static void ContinuePickup(uint32 InDelayFrameCount);

	explicit GfMenuObjPopup(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjPopup() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqContinue();

private:
	static inline bool bDisp = false;
	static inline bool bPause = false;

	GfMenuObjPopupType OpenType = GfMenuObjPopupType_None;
	bool bClosed = false;
	mm::Ref<ui::ObjPluginNumber> IdeaLevelNumberPlugins[GfIdea_COUNT];
	mm::Ref<ui::ObjPluginNumber> DevelopLevelNumberPlugin;
	mm::Ref<ui::ObjPluginNumber> AchievementSkillLevelNumberPlugin;
	GfMenuSequence<GfMenuObjPopup, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjPopup>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
