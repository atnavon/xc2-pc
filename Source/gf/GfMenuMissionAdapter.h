#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfMercenariesCommon.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuMissionAdapterMode : uint32
{
	GfMenuMissionAdapterMode_Text_Name,
	GfMenuMissionAdapterMode_Text_Summary,
	GfMenuMissionAdapterMode_Text_Summary2,
	GfMenuMissionAdapterMode_Img_CategoryIcon,
	GfMenuMissionAdapterMode_Time_Duration,
	GfMenuMissionAdapterMode_Time_Remaining,
	GfMenuMissionAdapterMode_Num_RewardMoney,
	GfMenuMissionAdapterMode_Num_RewardMoneyBonus,
	GfMenuMissionAdapterMode_Num_RewardExp,
	GfMenuMissionAdapterMode_Text_RewardZone,
	GfMenuMissionAdapterMode_Num_RewardDevelopPoints,
	GfMenuMissionAdapterMode_Num_RewardDevelopPointsBonus,
	GfMenuMissionAdapterMode_Num_RewardTrustPoints,
	GfMenuMissionAdapterMode_Num_RewardMercPoints,
	GfMenuMissionAdapterMode_Text_FieldSkill,
	GfMenuMissionAdapterMode_Text_Condition,
	GfMenuMissionAdapterMode_Img_ConditionIcon,
	GfMenuMissionAdapterMode_Num_ConditionParam,
	GfMenuMissionAdapterMode_Num_ConditionLevel,
	GfMenuMissionAdapterMode_Num_ConditionBladeMax,
	GfMenuMissionAdapterMode_Num_ConditionBladeCount,
	GfMenuMissionAdapterMode_Img_ConditionCheckIcon,
	GfMenuMissionAdapterMode_Disp_ConditionCheck,
	GfMenuMissionAdapterMode_Img_TeamIcon,
	GfMenuMissionAdapterMode_Img_PartyIcon,
	GfMenuMissionAdapterMode_Img_StateIcon,
	GfMenuMissionAdapterMode_Disp_New,
	GfMenuMissionAdapterMode_Disp_Progress,
	GfMenuMissionAdapterMode_Disp_FieldSkill,
	GfMenuMissionAdapterMode_Num_MemberFieldSkillLevel,
	GfMenuMissionAdapterMode_Time_Original,
	GfMenuMissionAdapterMode_Time_Adjusted,
	GfMenuMissionAdapterMode_Num_FieldSkillLevelCount,
	GfMenuMissionAdapterMode_Num_FieldSkillBladeCount,
	GfMenuMissionAdapterMode_Num_FieldSkillBladeMax,
};

class IGfMenuMissionConverter
{
public:
	MM_RTTI(IGfMenuMissionConverter);

	virtual ~IGfMenuMissionConverter() = default;
	virtual uint32 GetMissionId() = 0;
};

class GfMenuMissionAdapter : public GfMenuAdapter
{
public:
	static GfMenuMissionAdapter* Create(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, uint32 InMissionId, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, IGfMenuMissionConverter* InConverter, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, GfMenuBladeList* InBladeList, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromMissionList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuMissionList* InList, uint32 InIndex, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuReferenceNumber* InNumberRef, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromReferenceMission(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromBladeList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, uint32 InMissionId, GfMenuBladeList* InList, bool bInAutoUpdate);
	static GfMenuMissionAdapter* CreateFromReferenceMissionBladeList(ui::ObjHandle InObjHandle, GfMenuMissionAdapterMode InMode, GfMenuBladeList* InList, bool bInAutoUpdate);

	explicit GfMenuMissionAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuMissionAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetIndex(uint32 InIndex);
	bool Update_Text_Name();
	bool Update_Text_Summary();
	bool Update_Text_Summary2();
	bool Update_Img_CategoryIcon();
	bool Update_Time_Duration();
	bool Update_Time_Remaining();
	bool Update_Num_RewardMoney();
	bool Update_Num_RewardMoneyBonus();
	bool Update_Num_RewardExp();
	bool Update_Text_RewardZone();
	bool Update_Num_RewardDevelopPoints();
	bool Update_Num_RewardDevelopPointsBonus();
	bool Update_Num_RewardTrustPoints();
	bool Update_Num_RewardMercPoints();
	bool Update_Text_FieldSkill();
	bool Update_Text_Condition();
	bool Update_Img_ConditionIcon();
	bool Update_Num_ConditionParam();
	bool Update_Num_ConditionLevel();
	bool Update_Num_ConditionBladeMax();
	bool Update_Num_ConditionBladeCount();
	bool Update_Img_ConditionCheckIcon();
	bool Update_Disp_ConditionCheck();
	bool Update_Img_TeamIcon();
	bool Update_Img_PartyIcon();
	bool Update_Img_StateIcon();
	bool Update_Disp_New();
	bool Update_Disp_Progress();
	bool Update_Disp_FieldSkill();
	bool Update_Num_MemberFieldSkillLevel();
	bool Update_Time_Original();
	bool Update_Time_Adjusted();
	bool Update_Num_FieldSkillLevelCount();
	bool Update_Num_FieldSkillBladeCount();
	bool Update_Num_FieldSkillBladeMax();

private:
	uint32 MissionId = 0;
	uint32 MissionState = 0;
	uint32 BladeIndex = 0;
	int32 Index = NO_INDEX;
	GfMercenariesRequestConditionType ConditionType = GfMercenariesRequestConditionType_None;
	mm::Ref<GfMenuBladeList> BladeList;
	IGfMenuMissionConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
