#include "GfSmallComAddScore.h"

#include "GfGameArena.h"
#include "GfGameUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComAddScore::Create(uint32 InScore)
{
	if (InScore == 0)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComAddScore>(MM_TAG_ALLOC(GfMem_Program), InScore));
}

GfSmallComAddScore::GfSmallComAddScore(uint32 InScore)
	: GfSmallCom(GfSmallComType_AddScore)
{
	Score = InScore;
}

bool GfSmallComAddScore::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameArena::AddScore(Score);

	return true;
}
