#include "SchedulerItem.h"

#include "AlphaManager.h"
#include "AlphaObj.h"

#include "gf/GfGameUtil.h"
#include "gf/GfInfo.h"
#include "gf/GfObjUtil.h"

event::SchedulerItem::SchedulerItem(GfObjHandle InGameObjHandle)
{
	GameObjHandle = InGameObjHandle;
}

event::SchedulerItem::~SchedulerItem()
{
}

void event::SchedulerItem::Update()
{
	if (GfObjUtil::GetObj(GameObjHandle))
	{
		while (UpdateFunc)
		{
			mm::MemberFunction<void (event::SchedulerItem::*)()> PrevUpdateFunction = UpdateFunc;

			UpdateFunc(this);

			if (UpdateFunc == PrevUpdateFunction)
			{
				break;
			}
		}
	}
	else
	{
		UpdateFunc = nullptr;
	}
}

void event::SchedulerItem::Clear()
{
	if (not UpdateFunc)
	{
		return;
	}

	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return;
	}

	event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Schedule, 1.0f, 1.0f);
}

void event::SchedulerItem::FadeIn()
{
	if (HasItem())
	{
		FadeAlpha = 0.0f;
		UpdateFunc = &event::SchedulerItem::SeqFadeIn;
	}
	else
	{
		FadeAlpha = 1.0f;
		UpdateFunc = nullptr;
	}
}

void event::SchedulerItem::FadeOut()
{
	if (HasItem())
	{
		FadeAlpha = 1.0f;
		UpdateFunc = &event::SchedulerItem::SeqFadeOut;
	}
	else
	{
		FadeAlpha = 0.0f;
		UpdateFunc = nullptr;
	}
}

void event::SchedulerItem::SeqFadeIn()
{
	FadeAlpha += 0.1f * ml::TimeToFrame(GfInfo::GetFrameTime());

	if (FadeAlpha >= 1.0f)
	{
		event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Schedule, 1.0f, 1.0f);

		FadeAlpha = 0.0f;
		UpdateFunc = nullptr;
	}
	else
	{
		event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Schedule, 1.0f, FadeAlpha);
	}
}

void event::SchedulerItem::SeqFadeOut()
{
	FadeAlpha -= 0.1f * ml::TimeToFrame(GfInfo::GetFrameTime());

	if (FadeAlpha <= 0.0f)
	{
		event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Schedule, 1.0f, 0.0f);

		FadeAlpha = 0.0f;
		UpdateFunc = &event::SchedulerItem::SeqFadeWait;
	}
	else
	{
		event::AlphaManager::Get().SetAlpha(GameObjHandle, event::AlphaType_Schedule, 1.0f, FadeAlpha);
	}
}

void event::SchedulerItem::SeqFadeWait()
{
}

bool event::SchedulerItem::HasItem() const
{
	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return false;
	}

	for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
	{
		if (GfGameUtil::HasBelonging(GameObjHandle, i))
		{
			return true;
		}
	}

	return false;
}

bool event::SchedulerItem::IsFade() const
{
	return UpdateFunc == &event::SchedulerItem::SeqFadeIn or UpdateFunc == &event::SchedulerItem::SeqFadeOut;
}
