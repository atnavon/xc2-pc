#include "Movie.h"

#include "MoviePlayer.h"

mov::Movie::Movie()
{
}

mov::Movie::~Movie()
{
	Finalize();
}

void mov::Movie::Initialize(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;
	Player = mm::New<mov::MoviePlayer>(MM_TAG_ALLOC(InMemHandle), InMemHandle);
}

void mov::Movie::Finalize()
{
	mm::SafeDelete(MemHandle, Player);

	MemHandle = nullptr;
	bBackground = false;
	bBackgroundPause = false;
}

void mov::Movie::Update(void* InBuffer, uint32 InBufferWidth, uint32 InBufferHeight)
{
	Player->Update(InBuffer, InBufferWidth, InBufferHeight);
}

bool mov::Movie::Load(const char* InPath)
{
	return Player->Load(InPath);
}

void mov::Movie::Play()
{
	Player->Play();
}

void mov::Movie::Pause()
{
	Player->Pause();
}

void mov::Movie::Stop()
{
	Player->Stop();
}

void mov::Movie::SetBackground(bool bInEnable)
{
	if (bBackground == bInEnable)
	{
		return;
	}

	bBackground = bInEnable;

	if (bInEnable)
	{
		bBackgroundPause = IsPlay() and not IsPause();

		if (bBackgroundPause)
		{
			Pause();
		}
	}
	else
	{
		if (bBackgroundPause)
		{
			Play();

			bBackgroundPause = false;
		}
	}
}

bool mov::Movie::IsPlay() const
{
	return Player->IsPlay();
}

bool mov::Movie::IsPause() const
{
	return Player->IsPause();
}

bool mov::Movie::IsStandby() const
{
	return Player->IsStandby();
}

mm::Vec2i16 mov::Movie::GetSize() const
{
	return Player->GetSize();
}
