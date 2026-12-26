#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfArenaUtil : public mm::NoInstance
{
public:
	static GfArenaData& GetArenaData();
	static GfArenaChallengeData& GetArenaChallengeData(uint32 InChallengeId);
	static GfArenaChallengeRecordData& GetArenaChallengeRecordData(uint32 InChallengeId, GfGameDifficulty InDifficulty);
	static uint32 GetPlayEventId(uint32 InChallengeId);
	static void SetPlayEvent(uint32 InChallengeId);
	static bool IsPlayEvent(uint32 InChallengeId);
	static void SetupBattleChallengeList(mm::InlineVector<uint16, 128>& OutChallengeIds);
	static void ApplyChallengeStatus(mm::InlineVector<uint16, 128>& InChallengeIds);
	static void SetupBattleMapWeather(uint32 InChallengeId);
	static void SetupMenuInfoForClearTime(GfArenaChallengeRecordData& InRecordData, GfArenaMenuInfo& InMenuInfo, uint32 InClearTime);
	static void SetupMenuInfoForScore(GfArenaChallengeRecordData& InRecordData, GfArenaMenuInfo& InMenuInfo, uint32 InScore);
	static void SetupMenuInfoForEtherCube(GfArenaChallengeRecordData& InRecordData, GfArenaMenuInfo& InMenuInfo, uint32 InEtherCube);
	static void SetupDriverLimit(GfArenaLimitInfo& OutOverrideInfo, const GfArenaStartInfo& InStartInfo);
	static void SetupBladeLimit(GfArenaLimitInfo& OutChanged, const GfArenaStartInfo& InStartInfo);
	static uint32 GetWeaponDamage(const GfArenaStartInfo& InStartInfo, uint32 InBladeId);
	static void CreatePopupForKillEnemy(uint32 InArrangeId);
};

MM_NAMESPACE_END()
