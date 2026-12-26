#include "SoundUpdater.h"

#include "SoundManager.h"

fw::SoundUpdater::SoundUpdater()
{
}

fw::SoundUpdater::~SoundUpdater()
{
}

void fw::SoundUpdater::Bind(uint32 InLayerIndex)
{
	if (bBound)
	{
		return;
	}

	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->AddUpdater(InLayerIndex, this);
	}
}

void fw::SoundUpdater::Unbind(uint32 InLayerIndex)
{
	if (not bBound)
	{
		return;
	}

	if (fw::SoundManager* SoundManager = fw::SoundManager::GetPtr())
	{
		SoundManager->RemoveUpdater(InLayerIndex, this);
	}
}

void fw::SoundUpdater::SetCallback(const fw::SoundUpdateCallback& InCallback)
{
	Callback = InCallback;
}

void fw::SoundUpdater::Update()
{
	bActive = Callback();
}

void fw::SoundUpdater::SetBound(bool bInValue)
{
	bBound = bInValue;
}

bool fw::SoundUpdater::IsActive() const
{
	return bActive;
}

bool fw::SoundUpdater::IsBound() const
{
	return bBound;
}
