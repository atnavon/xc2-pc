#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuBattleAdapterMode : uint32
{
	GfMenuBattleAdapterMode_Num_ArtsSlotRecast,
	GfMenuBattleAdapterMode_Img_ArtsSlotIconType,
	GfMenuBattleAdapterMode_Img_ArtsSlotIconEnhance,
	GfMenuBattleAdapterMode_Img_ArtsSlotIconReaction,
	GfMenuBattleAdapterMode_Img_ArtsSlotIconRange,
	GfMenuBattleAdapterMode_Text_ArtsSlotName,
	GfMenuBattleAdapterMode_Text_ArtsSlotInfo,
	GfMenuBattleAdapterMode_Img_ArtsFightComboIcon,
	GfMenuBattleAdapterMode_Disp_ArtsSlotEnable,
	GfMenuBattleAdapterMode_Num_PartyGauge,
	GfMenuBattleAdapterMode_Num_PartyGaugeAll,
	GfMenuBattleAdapterMode_Num_ChainAttackRecast,
	GfMenuBattleAdapterMode_Num_ChainAttackCount,
	GfMenuBattleAdapterMode_Num_ChainAttackDamageRate,
	GfMenuBattleAdapterMode_Num_ChainAttackOverkillBonus,
	GfMenuBattleAdapterMode_Num_ChainAttackExpBonus,
	GfMenuBattleAdapterMode_Num_ChainAttackTotalDamage,
	GfMenuBattleAdapterMode_Num_ChainAttackBurstCount,
	GfMenuBattleAdapterMode_Num_ElemComboEffTime,
	GfMenuBattleAdapterMode_Disp_ArtsRange,
	GfMenuBattleAdapterMode_Col_ReverseIconCol,
	GfMenuBattleAdapterMode_Time_BattleTime,
	GfMenuBattleAdapterMode_Num_BattleChallengeEtherCube,
	GfMenuBattleAdapterMode_Num_BattleChallengeScore,
	GfMenuBattleAdapterMode_Num_BattleChallengeScoreNeed,
	GfMenuBattleAdapterMode_Num_BattleChallengeBoxRate,
	GfMenuBattleAdapterMode_Num_VisionTimeRatio,
	GfMenuBattleAdapterMode_Num_OCGGearCount,
	GfMenuBattleAdapterMode_Num_OCGTimeRatio,
	GfMenuBattleAdapterMode_Num_OCGBonus,
};

class IGfMenuBattleConverter
{
public:
	MM_RTTI(IGfMenuBattleConverter);

	virtual ~IGfMenuBattleConverter() = default;
	virtual void GetIndex(int32& OutIndex) = 0;
};

class GfMenuBattleAdapter : public GfMenuAdapter
{
public:
	static GfMenuBattleAdapter* Create(ui::ObjHandle InObjHandle, GfMenuBattleAdapterMode InMode);
	static GfMenuBattleAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuBattleAdapterMode InMode, IGfMenuBattleConverter* InConverter);
	static GfMenuBattleAdapter* CreateFromReferenceIndex(ui::ObjHandle InObjHandle, GfMenuBattleAdapterMode InMode, GfMenuReferenceNumber* InIndexRef);

	explicit GfMenuBattleAdapter(ui::ObjPlugin* InPlugin);
	virtual ~GfMenuBattleAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void SetIndex(int32 InIndex);
	bool Update_Num_ArtsSlotRecast();
	bool Update_Img_ArtsSlotIconType();
	bool Update_Img_ArtsSlotIconEnhance();
	bool Update_Img_ArtsSlotIconReaction();
	bool Update_Img_ArtsSlotIconRange();
	bool Update_Text_ArtsSlotName();
	bool Update_Text_ArtsSlotInfo();
	bool Update_Img_ArtsFightComboIcon();
	bool Update_Disp_ArtsSlotEnable();
	bool Update_Num_PartyGauge();
	bool Update_Num_PartyGaugeAll();
	bool Update_Num_ChainAttackDamageRate();
	bool Update_Num_ChainAttackOverkillBonus();
	bool Update_Num_ChainAttackTotalDamage();
	bool Update_Num_ChainAttackBurstCount();
	bool Update_Num_ElemComboEffTime();
	bool Update_Disp_ArtsRange();
	bool Update_Col_ReverseIconCol();
	bool Update_Time_BattleTime();
	bool Update_Num_BattleChallengeEtherCube();
	bool Update_Num_BattleChallengeScore();
	bool Update_Num_BattleChallengeScoreNeed();
	bool Update_Num_BattleChallengeBoxRate();
	bool Update_Num_VisionTimeRatio();
	bool Update_Num_OCGGearCount();
	bool Update_Num_OCGTimeRatio();
	bool Update_Num_OCGBonus();

private:
	int32 Index = 0;
	IGfMenuBattleConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
