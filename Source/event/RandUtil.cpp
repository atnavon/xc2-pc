#include "RandUtil.h"

#include "ObjectManager.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_randomTalk.h"
#include "gf/GfObjCommon.h"

#include "mm/InlineVector.h"

uint32 event::RandUtil::FindRandId(uint32 InTypeId)
{
	mm::InlineVector<uint16, 1024> TalkIds;

	for (uint32 IterTalkId : FLD_randomTalk)
	{
		if (FLD_randomTalk_type(IterTalkId) == InTypeId)
		{
			if (uint32 Chara0Id = FLD_randomTalk_talk0(IterTalkId))
			{
				if (not FindCharacter(Chara0Id))
				{
					continue;
				}
			}

			if (uint32 Chara1Id = FLD_randomTalk_talk1(IterTalkId))
			{
				if (not FindCharacter(Chara1Id))
				{
					continue;
				}
			}

			TalkIds.Add(IterTalkId);
		}
	}

	return TalkIds.Rand();
}

event::ObjectCharacter* event::RandUtil::FindCharacter(uint32 InGameObjId)
{
	if (event::ObjectCharacter* DriverChara = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, InGameObjId))
	{
		return DriverChara;
	}

	if (event::ObjectCharacter* BladeChara = event::ObjectManager::Get().SearchCharacterById(GfObjType_Blade, InGameObjId))
	{
		return BladeChara;
	}

	return nullptr;
}
