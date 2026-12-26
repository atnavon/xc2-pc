#include "GfDataAoc.h"

#include "GfDataFlags.h"
#include "GfFlags.h"

#include "ml/DeviceFile.h"

void GfDataAoc::SetupGame()
{
	GfDataFlags::Set(GfFlag1_AocQuestPack1, IsInstalled(GfDataAocType_QuestsPack));
	GfDataFlags::Set(GfFlag1_AocQuestPack2, IsInstalled(GfDataAocType_QuestsPack));
	GfDataFlags::Set(GfFlag1_AocQuestPack3, IsInstalled(GfDataAocType_QuestsPack));
	GfDataFlags::Set(GfFlag1_AocQuestPack4, IsInstalled(GfDataAocType_QuestsPack));
	GfDataFlags::Set(GfFlag1_AocChallengeModePack, IsInstalled(GfDataAocType_ChallengeModePack));
	GfDataFlags::Set(GfFlag1_MinstrelEnable, true);
	GfDataFlags::Set(GfFlag1_AocRareBladePack, IsInstalled(GfDataAocType_RareBladePack));
}

bool GfDataAoc::IsInstalled(GfDataAocType InType)
{
	return This->bInstalled[InType];
}

GfDataAoc::GfDataAoc()
{
	bInstalled[GfDataAocType_QuestsPack] = ml::DeviceFile::CheckSync("script/jp/qst610101.sb");
	bInstalled[GfDataAocType_RareBladePack] = ml::DeviceFile::CheckSync("stream/bgm/m303.nop");
	bInstalled[GfDataAocType_ChallengeModePack] = ml::DeviceFile::CheckSync("stream/bgm/m301.nop");
}

GfDataAoc::~GfDataAoc()
{
}
