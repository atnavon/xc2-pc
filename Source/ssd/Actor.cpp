#include "Actor.h"

#include "Sound.h"
#include "System.h"

ssd::Actor::Actor()
	: ssd::Object(ssd::ObjectType_Actor)
{
}

ssd::Actor::Actor(ssd::ObjectType InType)
	: ssd::Object(InType)
{
}

ssd::Actor::~Actor()
{
	ssd::Actor::Finalize();
}

bool ssd::Actor::Initialize()
{
	if (bInitialized)
	{
		return false;
	}

	ssd::System::Get().AddActor(this);

	bInitialized = true;

	return true;
}

bool ssd::Actor::Finalize()
{
	if (not bInitialized)
	{
		return false;
	}

	bInitialized = false;

	ssd::System::Get().RemoveActor(this);

	return true;
}

void ssd::Actor::UpdateGameFrame(float InDeltaTime)
{
}

bool ssd::Actor::Play(ssd::Sound* InSound, ssd::Entry* InEntry, float InVolume, float InFadeTime)
{
	if (not bInitialized)
	{
		Initialize();
	}

	return InSound->Play(InEntry, this, InVolume, InFadeTime);
}

void ssd::Actor::Stop(float InFadeTime)
{
	ssd::System::Get().StopActor(this, InFadeTime);
}

void ssd::Actor::SetCategory(int32 InId)
{
	ssd::System::Get().SetActorCategory(this, InId);
}

void ssd::Actor::SetConnected(bool bInConnected)
{
	bConnected = bInConnected;
}

bool ssd::Actor::IsConnected() const
{
	return bConnected;
}

float ssd::Actor::GetVolume() const
{
	return Volume;
}

float ssd::Actor::GetPitch() const
{
	return Pitch;
}

float ssd::Actor::GetPan() const
{
	return Pan;
}
