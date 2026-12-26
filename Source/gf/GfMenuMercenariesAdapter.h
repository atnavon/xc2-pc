#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuMercenariesAdapterMode : uint32
{
	GfMenuMercenariesAdapterMode_Text_TeamName,
	GfMenuMercenariesAdapterMode_Img_TeamBladeFace,
	GfMenuMercenariesAdapterMode_Img_TeamIcon,
	GfMenuMercenariesAdapterMode_Text_TeamStatus,
	GfMenuMercenariesAdapterMode_Disp_TeamWait,
	GfMenuMercenariesAdapterMode_Disp_TeamMissionInfo,
	GfMenuMercenariesAdapterMode_Text_TeamMissionZone,
	GfMenuMercenariesAdapterMode_Img_TeamMissionZoneIcon,
	GfMenuMercenariesAdapterMode_Text_TeamMissionName,
	GfMenuMercenariesAdapterMode_Time_TeamMissionTime,
	GfMenuMercenariesAdapterMode_Disp_TeamMissionComplete,
	GfMenuMercenariesAdapterMode_Num_TeamPower,
	GfMenuMercenariesAdapterMode_Num_TeamMale,
	GfMenuMercenariesAdapterMode_Num_TeamFemale,
	GfMenuMercenariesAdapterMode_Num_TeamAnimal,
	GfMenuMercenariesAdapterMode_Text_TeamReserveName,
	GfMenuMercenariesAdapterMode_Img_TeamReserveIcon,
	GfMenuMercenariesAdapterMode_Img_TeamReserveFace,
};

class IGfMenuMercenariesConverter
{
public:
	MM_RTTI(IGfMenuMercenariesConverter);

	virtual ~IGfMenuMercenariesConverter() = default;
	virtual uint32 GetTeamId() = 0;
};

class GfMenuMercenariesAdapter : public GfMenuAdapter
{
public:
	static GfMenuMercenariesAdapter* Create(ui::ObjHandle InObjHandle, GfMenuMercenariesAdapterMode InMode, uint32 InTeamId, bool bInAutoUpdate);
	static GfMenuMercenariesAdapter* CreateFromReferenceTeam(ui::ObjHandle InObjHandle, GfMenuMercenariesAdapterMode InMode, bool bInAutoUpdate);
	static GfMenuMercenariesAdapter* CreateFromReferenceBlade(ui::ObjHandle InObjHandle, GfMenuMercenariesAdapterMode InMode, uint32 InReferenceIndex, bool bInAutoUpdate);

	explicit GfMenuMercenariesAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuMercenariesAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_TeamName();
	bool Update_Img_TeamBladeFace();
	bool Update_Img_TeamIcon();
	bool Update_Text_TeamStatus();
	bool Update_Disp_TeamWait();
	bool Update_Disp_TeamMissionInfo();
	bool Update_Text_TeamMissionZone();
	bool Update_Img_TeamMissionZoneIcon();
	bool Update_Text_TeamMissionName();
	bool Update_Time_TeamMissionTime();
	bool Update_Disp_TeamMissionComplete();
	bool Update_Num_TeamPower();
	bool Update_Num_TeamMale();
	bool Update_Num_TeamFemale();
	bool Update_Num_TeamAnimal();
	bool Update_Text_TeamReserveName();
	bool Update_Img_TeamReserveIcon();
	bool Update_Img_TeamReserveFace();

private:
	uint32 TeamId = 0;
	uint32 MissionId = 0;
	mm::Ref<GfMenuBladeList> BladeList;
	mm::Ref<GfMenuFieldSkillList> FieldSkillList;
	uint32 ListIndex = 0;
	IGfMenuMercenariesConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
