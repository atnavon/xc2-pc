#pragma once

#include "gf.h"

#include "GfSaveData.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

enum GfDataAocType : uint32
{
	GfDataAocType_QuestsPack = 1,
	GfDataAocType_RareBladePack,
	GfDataAocType_ChallengeModePack,
	GfDataAocType_COUNT,
};

class GfDataAoc : public GfSingleton<GfDataAoc>
{
public:
	static void SetupGame();
	static bool IsInstalled(GfDataAocType InType);

	GfDataAoc();
	virtual ~GfDataAoc() override;

private:
	bool bInstalled[GfDataAocType_COUNT] = {};
};

MM_NAMESPACE_END()
