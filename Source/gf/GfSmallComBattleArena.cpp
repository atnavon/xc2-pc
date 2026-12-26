#include "GfSmallComBattleArena.h"

#include "GfGameArena.h"
#include "GfGameParty.h"
#include "GfGameVoice.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

#include "mm/Rand.h"

GfSmallComHandle GfSmallComBattleArena::CreateWin()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleArena>(MM_TAG_ALLOC(GfMem_Program), GfSmallComBattleArenaType_Win));
}

GfSmallComHandle GfSmallComBattleArena::CreateLoseStart()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleArena>(MM_TAG_ALLOC(GfMem_Program), GfSmallComBattleArenaType_LoseStart));
}

GfSmallComHandle GfSmallComBattleArena::CreateLose()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleArena>(MM_TAG_ALLOC(GfMem_Program), GfSmallComBattleArenaType_Lose));
}

GfSmallComHandle GfSmallComBattleArena::CreateGiveUp()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleArena>(MM_TAG_ALLOC(GfMem_Program), GfSmallComBattleArenaType_GiveUp));
}

GfSmallComHandle GfSmallComBattleArena::CreateRetry()
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleArena>(MM_TAG_ALLOC(GfMem_Program), GfSmallComBattleArenaType_Retry));
}

void GfSmallComBattleArena::PlayAfterVoice(uint32 InTreasureBoxCount)
{
	static constexpr const char* AfterVoiceNames[][4] =
	{
		{ "650490101", "650490101", "650490102", "650490102" },
		{ "650490109", "650490110", "650490103", "650490104" },
		{ "650490109", "650490110", "650490105", "650490106" },
		{ "650490109", "650490110", "650490107", "650490108" },
	};

	const char* VoiceName = AfterVoiceNames[InTreasureBoxCount][mm::ThreadRand::IntExc(4)];

	GfGameVoice::PlayVoice(GfObjIdent(GfObjType_Npc, GfNpcId_NoponArchsage), VoiceName, 3, false);
}

GfVoiceHandle GfSmallComBattleArena::PlayReturnVoice(bool bInWin)
{
	struct ReturnVoiceInfo
	{
		uint32 DriverId;
		const char* WinVoiceNames[2];
		const char* LoseVoiceNames[2];
	};

	static constexpr ReturnVoiceInfo ReturnVoiceInfos[] =
	{
		{ GfDriverId_Rex, { "01220102", "01410502" }, { "01800101", "01820101" } },
		{ GfDriverId_Nia, { "02220101", "02490101" }, { "02800101", "02760101" } },
		{ GfDriverId_Sieg, { "06420402", "06410502" }, { "06800101", "06820101" } },
		{ GfDriverId_Tora, { "03410601", "03410602" }, { "03760101", "03800101" } },
		{ GfDriverId_Vandamme, { "04490101", "04490102" }, { "04320401", "04760102" } },
		{ GfDriverId_Melef, { "05220102", "05980201" }, { "05800101", "05820101" } },
		{ GfDriverId_Shin_Pc, { "07220102", "07410501" }, { "07410502", "07800101" } },
	};

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjHandle DriverHandle = GfGameParty::GetHandleDriver(i))
		{
			uint32 DriverId = GfObjUtil::GetId(DriverHandle);

			for (const ReturnVoiceInfo& VoiceInfo : ReturnVoiceInfos)
			{
				if (VoiceInfo.DriverId == DriverId)
				{
					const char* const* VoiceNames = bInWin ? VoiceInfo.WinVoiceNames : VoiceInfo.LoseVoiceNames;

					return GfGameVoice::PlayVoice(GfObjIdent(DriverHandle), VoiceNames[mm::ThreadRand::IntExc(2)], 3, false);
				}
			}
		}
	}

	return GfVoiceHandle();
}

GfSmallComBattleArena::GfSmallComBattleArena(GfSmallComBattleArenaType InEventType)
	: GfSmallCom(GfSmallComType_BattleArena)
{
	EventType = InEventType;
}

bool GfSmallComBattleArena::Update(const fw::UpdateInfo& InUpdateInfo)
{
	switch (EventType)
	{
		case GfSmallComBattleArenaType_Win:
			GfGameArena::Win();
			break;
		case GfSmallComBattleArenaType_Lose:
			GfGameArena::Lose();
			break;
		case GfSmallComBattleArenaType_LoseStart:
			GfGameArena::LoseStart();
			break;
		case GfSmallComBattleArenaType_GiveUp:
			GfGameArena::GiveUp();
			break;
		case GfSmallComBattleArenaType_Retry:
			GfGameArena::Retry();
			break;
	}

	return true;
}
