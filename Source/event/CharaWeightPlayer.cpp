#include "CharaWeightPlayer.h"

#include "CharaWeightItem.h"

#include "gf/GfObjUtil.h"

event::CharaWeightPlayer::CharaWeightPlayer()
{
}

event::CharaWeightPlayer::~CharaWeightPlayer()
{
}

void event::CharaWeightPlayer::Setup(GfObjHandle InGameObjHandle, event::Chara* InChara)
{
	GameObjHandle = InGameObjHandle;
	Chara = InChara;
}

void event::CharaWeightPlayer::Cleanup()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		for (event::CharaWeightItem* Item : Items)
		{
			Item->Stop(GameObj);
		}
	}

	for (event::CharaWeightItem* Item : Items)
	{
		mm::Delete(event::Mem_System, Item);
	}

	Items.Clear();
	GameObjHandle = GfObjHandle();
	Chara = nullptr;
}

void event::CharaWeightPlayer::Update(float InDeltaTime)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return;
	}

	for (auto Iter = Items.Iter(); Iter; ++Iter)
	{
		event::CharaWeightItem* Item = *Iter;

		Item->Update(GameObj, InDeltaTime);

		if (not Item->IsActive())
		{
			Item->Stop(GameObj);

			mm::Delete(event::Mem_System, Item);

			Iter.RemoveCurrent();
		}
	}
}

void event::CharaWeightPlayer::EaseIn(GfAnimLayer InAnimLayer, const char* InState, float InDuration, float InWeight, float InSpeed, event::Curve InCurve, uint32 InLayer)
{
	event::CharaWeightItem* Item = SearchItem(InState);

	if (not Item)
	{
		if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
		{
			Item = mm::New<event::CharaWeightItem>(MM_TAG_ALLOC(event::Mem_System));
			Item->Play(GameObj, InAnimLayer, InState);

			Items.Add(Item);
		}
	}

	if (Item)
	{
		Item->EaseIn(InDuration, InWeight, InSpeed, InCurve, InLayer);
	}
}

void event::CharaWeightPlayer::EaseOut(GfAnimLayer InAnimLayer, const char* InState, float InDuration, event::Curve InCurve, uint32 InLayer)
{
	if (event::CharaWeightItem* Item = SearchItem(InState))
	{
		Item->EaseOut(InDuration, InCurve, InLayer);
	}
}

void event::CharaWeightPlayer::SetEaseWeight(const char* InState, float InWeight, uint32 InLayer)
{
	if (event::CharaWeightItem* Item = SearchItem(InState))
	{
		Item->SetEaseWeight(InWeight, InLayer);
	}
}

void event::CharaWeightPlayer::SetEaseSpeed(const char* InState, float InSpeed, uint32 InLayer)
{
	if (event::CharaWeightItem* Item = SearchItem(InState))
	{
		Item->SetEaseSpeed(InSpeed, InLayer);
	}
}

event::CharaWeightItem* event::CharaWeightPlayer::SearchItem(const char* InState)
{
	for (event::CharaWeightItem* Item : Items)
	{
		if (mm::String::Equals(Item->GetState(), InState))
		{
			return Item;
		}
	}

	return nullptr;
}
