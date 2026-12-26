#pragma once

#include "gf.h"

#include "GfObjCommon.h"
#include "GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"
#include "mm/InlineQueue.h"

MM_NAMESPACE(gf)

enum GfGameVoiceResult : uint32
{
	GfGameVoiceResult_None,
	GfGameVoiceResult_Clear,
	GfGameVoiceResult_Play,
	GfGameVoiceResult_Stop,
	GfGameVoiceResult_StopHigherPrio,
	GfGameVoiceResult_StopSamePrio,
	GfGameVoiceResult_Fail,
};

struct GfGameVoiceResultInfo
{
	GfObjIdent ObjIdent;
	GfVoiceHandle VoiceHandle;
	GfGameVoiceResult Result;
};

class GfGameVoice : public GfSingleton<GfGameVoice>
{
public:
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams);
	static void AddResult(const GfObjIdent& InObjIdent, GfVoiceHandle InVoiceHandle, GfGameVoiceResult InResult);
	static GfVoiceHandle PlayVoice(const char* InName);
	static GfVoiceHandle PlayVoice(const GfObjIdent& InObjIdent, const char* InName, uint32 InPriority, bool bInParty);
	static GfVoiceHandle PlayNarrationVoice(const char* InName);
	static void StopVoice(GfVoiceHandle InVoiceHandle);
	static void StopVoice(GfSmallComHandle InCommandHandle);
	static void StopAllVoice();
	static GfGameVoiceResult GetResult(GfVoiceHandle InVoiceHandle);
	static GfGameVoiceResult GetResult(GfObjHandle InObjHandle);
	static GfVoiceInfo* GetPlayInfo(GfVoiceHandle InVoiceHandle);
	static GfVoiceInfo* GetPlayInfo(const GfObjIdent& InObjIdent);
	static GfVoiceInfo* GetInfoLowestPrio();
	static bool IsPlayVoice(GfObjHandle InObjHandle);
	static bool IsPlayVoiceParty();
	static bool IsPlayVoiceEnemy();

	GfGameVoice();
	virtual ~GfGameVoice() override;

private:
	mm::InlineList<GfVoiceInfo*, 6> FreeVoiceInfos;
	mm::InlineList<GfVoiceInfo*, 6> PlayVoiceInfos;
	mm::FixedCounter<uint64, 1, UINT64_MAX> HandleCounter;
	mm::InlineQueue<GfGameVoiceResultInfo, 256> Results;
};

MM_NAMESPACE_END()
