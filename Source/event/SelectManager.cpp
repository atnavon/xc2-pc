#include "SelectManager.h"

#include "Chara.h"
#include "FrameManager.h"
#include "MstxtManager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"
#include "ObjectPartyList.h"
#include "SkipManager.h"

#include "gf/GfObjAcc.h"
#include "gf/GfObjCommon.h"

event::SelectManager::SelectManager()
{
}

event::SelectManager::~SelectManager()
{
}

void event::SelectManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::SelectManager::Clear()
{
	SelectWindow.Clear();
	PendingResult = 0;
	Flags.Clear();
}

void event::SelectManager::Update()
{
	if (Flags.Test(event::SelectManagerFlag_Active))
	{
		SelectWindow.Update();
	}
}

void event::SelectManager::SetTalkMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::SelectManagerFlag_Talk);
	}
	else
	{
		Flags.Clear(event::SelectManagerFlag_Talk);
	}
}

bool event::SelectManager::Play(event::SelectType InType, const char* InTextLabel, const char** InItemLabels, uint32 InItemCount, event::Chara* InTalkerChara)
{
	if (not event::MstxtManager::Get().IsLoaded())
	{
		return true;
	}

	if (not Flags.Test(event::SelectManagerFlag_Active))
	{
		const bdat::Sheet* TextSheet = event::MstxtManager::Get().GetSheet();
		uint32 TextId = event::MstxtManager::Get().GetTextId(InTextLabel);
		uint32 ItemTextIds[16];

		for (uint32 i = 0; i < InItemCount; ++i)
		{
			ItemTextIds[i] = event::MstxtManager::Get().GetTextId(InItemLabels[i]);
		}

		GfObjHandle TalkerGameObjHandle;

		if (InType == event::SelectType_Normal)
		{
			if (InTalkerChara)
			{
				TalkerGameObjHandle = InTalkerChara->GetGameObjHandle();
			}
			else
			{
				if (Flags.Test(event::SelectManagerFlag_Talk))
				{
					TalkerGameObjHandle = event::ObjectPartyList::Get().GetDriverByWalkId(1);
				}
				else
				{
					GfObjAcc DriverObjAcc(event::ObjectPartyList::Get().GetDriverByWalkId(1));
					uint32 PcGameObjId = DriverObjAcc.GetId();

					if (event::ObjectCharacter* RexCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, GfDriverId_Rex))
					{
						TalkerGameObjHandle = RexCharacterObject->GetCharacter()->GetGameObjHandle();
					}
					else if (event::ObjectCharacter* DriverCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Driver, PcGameObjId))
					{
						TalkerGameObjHandle = DriverCharacterObject->GetCharacter()->GetGameObjHandle();
					}
					else if (event::ObjectCharacter* BladeCharacterObject = event::ObjectManager::Get().SearchCharacterById(GfObjType_Blade, PcGameObjId))
					{
						TalkerGameObjHandle = BladeCharacterObject->GetCharacter()->GetGameObjHandle();
					}
				}
			}
		}

		SelectWindow.Open(InType, TextId, ItemTextIds, InItemCount, TextSheet, TalkerGameObjHandle);

		Flags.Set(event::SelectManagerFlag_Active);
		Flags.Set(event::SelectManagerFlag_Play);
	}

	if (Flags.Test(event::SelectManagerFlag_Play))
	{
		PendingResult = SelectWindow.GetResult();

		if (PendingResult)
		{
			ResultFrameCounter = 0;
			Flags.Clear(event::SelectManagerFlag_Play);
			Flags.Set(event::SelectManagerFlag_Wait);
		}
	}

	if (Flags.Test(event::SelectManagerFlag_Wait))
	{
		if (ResultFrameCounter-- <= 0)
		{
			Flags.Clear(event::SelectManagerFlag_Wait);
		}
	}

	if (Flags.TestAny(event::SelectManagerFlag_Play, event::SelectManagerFlag_Wait))
	{
		event::SkipManager::Get().SetSkip(false);
		event::SkipManager::Get().SetSkipVolume(false);
		event::FrameManager::Get().Pause(event::FramePauseType_Select, true);

		return false;
	}

	event::FrameManager::Get().Pause(event::FramePauseType_Select, false);

	Result = mm::Math::Max(PendingResult, 0);
	Flags.Clear();

	return true;
}

bool event::SelectManager::IsActive() const
{
	return Flags.Test(event::SelectManagerFlag_Active);
}

int32 event::SelectManager::GetResult() const
{
	return Result;
}
