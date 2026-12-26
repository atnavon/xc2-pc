#include "SeManager.h"

#include "FrameManager.h"
#include "SkipManager.h"

#include "gf/GfGameEvent.h"

event::SeManager::SeManager()
{
}

event::SeManager::~SeManager()
{
}

void event::SeManager::IManager_OnMessage(event::MessageType InType)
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

void event::SeManager::Clear()
{
	for (uint32 i = 0; i < mm::CountOf(Objects); ++i)
	{
		Objects[i].Clear();
	}

	ActiveObjects.Clear();

	GfGameEvent::DestroySe();

	LoadCount = 0;
}

void event::SeManager::Update()
{
	event::FrameInfo FrameInfo = event::FrameManager::Get().GetFrameInfo();

	for (event::SeObj* SeObj : ActiveObjects)
	{
		SeObj->Update(FrameInfo);
	}

	for (auto Iter = ActiveObjects.Iter(); Iter; ++Iter)
	{
		event::SeObj* SeObj = *Iter;

		if (SeObj->IsEnd())
		{
			SeObj->Clear();

			Iter.RemoveCurrent();
		}
	}
}

void event::SeManager::Load(const char* InFileName)
{
	GfGameEvent::CreateSe(InFileName);

	LoadCount++;
}

void event::SeManager::Play(uint32 InIndex, const char* InSoundName, float InDuration, float InFadeIn, float InFadeOut, float InVolume)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return;
	}

	if (mm::String::IsEmpty(InSoundName))
	{
		return;
	}

	Objects[InIndex].Play(InSoundName, InDuration, InFadeIn, InFadeOut, InVolume);

	if (not ActiveObjects.Contains(&Objects[InIndex]))
	{
		ActiveObjects.Add(&Objects[InIndex]);
	}
}

void event::SeManager::ChangeVolume(uint32 InIndex, float InVolume, float InDuration)
{
	if (Objects[InIndex].IsPlay())
	{
		Objects[InIndex].ChangeVolume(InVolume, InDuration);
	}
}

void event::SeManager::ChangePan(uint32 InIndex, float InPan, float InDuration, event::Curve InCurve)
{
	if (Objects[InIndex].IsPlay())
	{
		Objects[InIndex].ChangePan(InPan, InDuration, InCurve);
	}
}

bool event::SeManager::IsLoading() const
{
	if (LoadCount and not GfGameEvent::IsLoadedSe())
	{
		return true;
	}

	return false;
}
