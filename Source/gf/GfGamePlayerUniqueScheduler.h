#pragma once

#include "gf.h"

#include "GfBdat_FLD_UniquePreset.h"
#include "GfBdat_FLD_UniqueTable.h"
#include "GfSingleton.h"
#include "IGfEvent.h"

#include "fw/MessageObj.h"

#include "mm/InlineQueue.h"
#include "mm/Map.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

enum GfUniqueSchedulerItemState : uint16
{
	GfUniqueSchedulerItemState_None,
	GfUniqueSchedulerItemState_Disable,
	GfUniqueSchedulerItemState_Enable,
	GfUniqueSchedulerItemState_Play,
};

struct GfUniqueSchedulerItemInfos
{
	GfObjHandle ObjHandle;
	uint32 ObjId = 0;
	GfUniqueSchedulerItemState State = GfUniqueSchedulerItemState_None;
	uint16 MotionIndex = 0;
	float DelayRemaining = 0.0f;
};

struct GfUniqueSchedulerPresetCharInfo
{
	uint16 Id;
	uint16 MotionIndex;
	float Delay;
};

struct GfUniqueSchedulerPresetInfo
{
	uint16 Frequency;
	GfUniqueSchedulerPresetCharInfo Characters[FLD_UniquePreset_Chara_COUNT];
};

struct GfUniqueSchedulerCharInfo
{
	uint16 Id = 0;
	uint16 Probability = 0;
	float DelayMin = 0.0f;
	float DelayMax = 0.0f;
	uint16 Frequency[FLD_UniqueTable_Frequency_COUNT] = {};
};

class GfGamePlayerUniqueScheduler : public GfSingleton<GfGamePlayerUniqueScheduler>, public IGfEvent, public fw::MessageObj
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Judge(const fw::UpdateInfo& InUpdateInfo);
	static void ReloadPreset();
	static void UpdateParty();
	static bool IsValidPreset(const GfUniqueSchedulerPresetInfo& InPresetInfo, const mm::InlineVector<uint16, GF_FORMATION_MAX>& InActiveObjIds);

	GfGamePlayerUniqueScheduler();
	virtual ~GfGamePlayerUniqueScheduler() override;
	virtual void IGfEvent_PartyMembersOk(bool bInOk) override;
	virtual void IGfEvent_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex) override;
	virtual void IGfEvent_BattleStart() override;

private:
	mm::Ref<const fw::ParamList> ParamList;
	float Elapsed = 0.0f;
	GfUniqueSchedulerItemInfos Items[GF_FORMATION_MAX];
	mm::Vector<GfUniqueSchedulerPresetInfo> Presets;
	mm::Map<uint16, GfUniqueSchedulerCharInfo> Characters;
	mm::InlineQueue<const GfUniqueSchedulerPresetInfo*, 32> ActivePresets;
};

MM_NAMESPACE_END()
