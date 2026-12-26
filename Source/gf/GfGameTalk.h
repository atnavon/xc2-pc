#pragma once

#include "gf.h"

#include "GfSingleton.h"

MM_NAMESPACE(gf)

struct GfTalkParams
{
	GfObjHandle NpcObjHandle;
	uint32 NpcId = 0;
	uint32 EventId = 0;
	uint32 NpcTurnType = 0;
};

class GfGameTalk : public GfSingleton<GfGameTalk>
{
public:
	static void Play(const GfTalkParams& InParams);
	static void End();
	static bool IsPlaying();

	GfGameTalk();
	virtual ~GfGameTalk() override;

private:
};

MM_NAMESPACE_END()
