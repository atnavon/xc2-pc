#include "SeqCmdStartOther.h"

#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "ObjectPartyList.h"
#include "SeqManager.h"

#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::CmdResult event::SeqCmdStartOther::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	event::SeqManager* SeqManager = InUpdateParams.Params.Args[0].GetPtr<event::SeqManager>();

	if (InUpdateParams.IterIndex == 0)
	{
		uint32 CharacterMax = InUpdateParams.Params.Args[1].GetInt();

		LoadingCharacterObjects.Clear();

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (event::ObjectManager::Get().GetCharacterCount() >= CharacterMax)
			{
				break;
			}

			uint32 WalkId = i + 1;
			GfObjHandle GameObjHandle = event::ObjectPartyList::Get().GetDriverByWalkId(WalkId);

			if (GfObjUtil::GetObj(GameObjHandle))
			{
				GfObjAcc GameObjAcc(GameObjHandle);

				if (not event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, GameObjAcc.GetId()))
				{
					LoadingCharacterObjects.Add(event::ObjectManager::Get().CreateGameObjDriverByWalkId(mm::Str64::Format("other%d", WalkId), WalkId, 0));
				}
			}
		}

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			if (event::ObjectManager::Get().GetCharacterCount() >= CharacterMax)
			{
				break;
			}

			uint32 WalkId = i + 1;
			GfObjHandle GameObjHandle = event::ObjectPartyList::Get().GetBladeByWalkId(WalkId);

			if (GfObjUtil::GetObj(GameObjHandle))
			{
				GfObjAcc GameObjAcc(GameObjHandle);

				if (not event::ObjectManager::Get().SearchCharacterById(GfObjType_Blade, GameObjAcc.GetId()))
				{
					LoadingCharacterObjects.Add(event::ObjectManager::Get().CreateGameObjBladeByWalkId(mm::Str64::Format("other_bl%d", WalkId), WalkId, 0));
				}
			}
		}

		SeqManager->SetPhaseName("start other");
	}

	for (auto Iter = LoadingCharacterObjects.Iter(); Iter; ++Iter)
	{
		event::ObjectCharacter* CharacterObj = *Iter;

		if (not CharacterObj->IsLoading())
		{
			Iter.RemoveCurrent();
		}
	}

	if (not LoadingCharacterObjects.IsEmpty())
	{
		return event::CmdResult_Stop;
	}

	return event::CmdResult_Done;
}
