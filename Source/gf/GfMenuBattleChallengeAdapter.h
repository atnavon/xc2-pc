#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"
#include "GfObjCommon.h"

#include "mm/Function.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

enum GfMenuBattleChallengeAdapterMode : uint32
{
	GfMenuBattleChallengeAdapterMode_Text_Title,
	GfMenuBattleChallengeAdapterMode_Disp_Complete,
	GfMenuBattleChallengeAdapterMode_Num_Difficulty,
	GfMenuBattleChallengeAdapterMode_Text_Summary,
	GfMenuBattleChallengeAdapterMode_Text_NotAvailable,
	GfMenuBattleChallengeAdapterMode_Time_Limit,
	GfMenuBattleChallengeAdapterMode_Num_LimitLevel,
	GfMenuBattleChallengeAdapterMode_Disp_LimitLevel,
	GfMenuBattleChallengeAdapterMode_Disp_WeaponLimit,
	GfMenuBattleChallengeAdapterMode_Disp_PartyLimit,
	GfMenuBattleChallengeAdapterMode_Num_WaveCount,
	GfMenuBattleChallengeAdapterMode_Time_Record,
	GfMenuBattleChallengeAdapterMode_Num_RecordEther,
	GfMenuBattleChallengeAdapterMode_Num_RecordScore,
	GfMenuBattleChallengeAdapterMode_Time_Clear,
};

class IGfMenuBattleChallengeConverter
{
public:
	MM_RTTI(IGfMenuBattleChallengeConverter);

	virtual ~IGfMenuBattleChallengeConverter() = default;
	virtual uint32 GetChallengeId() = 0;
};

class GfMenuBattleChallengeAdapter : public GfMenuAdapter
{
public:
	static GfMenuBattleChallengeAdapter* Create(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, uint32 InChallengeId, bool bInAutoUpdate);
	static GfMenuBattleChallengeAdapter* CreateFromConverter(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, IGfMenuBattleChallengeConverter* InConverter, bool bInAutoUpdate);
	static GfMenuBattleChallengeAdapter* CreateFromReference(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, GfMenuReferenceNumber* InChallengeIdRef, bool bInAutoUpdate);
	static GfMenuBattleChallengeAdapter* CreateFromList(ui::ObjHandle InObjHandle, GfMenuBattleChallengeAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate);

	explicit GfMenuBattleChallengeAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuBattleChallengeAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Title();
	bool Update_Disp_Complete();
	bool Update_Num_Difficulty();
	bool Update_Text_Summary();
	bool Update_Text_NotAvailable();
	bool Update_Time_Limit();
	bool Update_Num_LimitLevel();
	bool Update_Disp_LimitLevel();
	bool Update_Disp_WeaponLimit();
	bool Update_Disp_PartyLimit();
	bool Update_Num_WaveCount();
	bool Update_Time_Record();
	bool Update_Num_RecordEther();
	bool Update_Num_RecordScore();
	bool Update_Time_Clear();

private:
	uint32 ChallengeId = 0;
	GfGameDifficulty Difficulty = GfGameDifficulty_INVALID;
	IGfMenuBattleChallengeConverter* Converter = nullptr;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
