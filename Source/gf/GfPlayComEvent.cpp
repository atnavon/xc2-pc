#include "GfPlayComEvent.h"

#include "GfEventManager.h"
#include "GfFieldBgm.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameScene.h"
#include "GfObjAcc.h"
#include "GfPlayComPlayerDead.h"

GfPlayComEvent* GfPlayComEvent::Create(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeCreateId, const char* InFieldBgmPath)
{
	return mm::New<GfPlayComEvent>(MM_TAG_ALLOC(GfMem_Program), InEventId, InOffscreenViewIndex, InBladeCreateId, InFieldBgmPath);
}

bool GfPlayComEvent::IsActive()
{
	return ActiveCount > 0;
}

GfPlayComEvent::GfPlayComEvent(uint32 InEventId, uint32 InOffscreenViewIndex, uint32 InBladeCreateId, const char* InFieldBgmPath)
	: GfPlayCom(GfPlayComType_Event, false)
{
	EventId = InEventId;
	OffscreenViewIndex = InOffscreenViewIndex;
	BladeCreateId = InBladeCreateId;

	if (GfObjAcc(GfGameManager::GetPartyLeader()).IsBattle() or GfGameManager::IsExistBossEnemy())
	{
		GfGameScene::SetBattleEventForBgm(true);
	}

	if (InFieldBgmPath)
	{
		FieldBgmPath = InFieldBgmPath;
	}

	ActiveCount++;
}

GfPlayComEvent::~GfPlayComEvent()
{
	--ActiveCount;
}

void GfPlayComEvent::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventStartFrame:
		{
			if (not FieldBgmPath.IsEmpty())
			{
				GfFieldBgm::PlayForEventTheater(FieldBgmPath);

				FieldBgmPath.Clear();
			}

			break;
		}
	}
}

void GfPlayComEvent::Start()
{
	GfEventManager::AddListener(this);
	GfGameEvent::SetAfterEventStartId(0);
	GfGameEvent::Play(EventId, OffscreenViewIndex, BladeCreateId);
}

void GfPlayComEvent::End()
{
	GfEventManager::RemoveListener(this);
}

bool GfPlayComEvent::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (not GfGameEvent::IsPlaying())
	{
		return true;
	}

	GfPlayComPlayerDead::SetEventCancel();

	return false;
}

uint32 GfPlayComEvent::GetEventId() const
{
	return EventId;
}
