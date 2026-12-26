#include "AnimBlenderUpdater.h"

#include "anm/Blender.h"

fw::AnimBlenderUpdater::AnimBlenderUpdater()
{
}

fw::AnimBlenderUpdater::~AnimBlenderUpdater()
{
	Unbind();
}

void fw::AnimBlenderUpdater::IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo)
{
	Blender->Update(InUpdateInfo.ElapsedGameTime);
}

void fw::AnimBlenderUpdater::Bind(anm::Blender* InBlender)
{
	Unbind();

	Blender = InBlender;
	Blender->AddRef();
}

void fw::AnimBlenderUpdater::Unbind()
{
	mm::SafeRelease(Blender);
}

bool fw::AnimBlenderUpdater::IsBound() const
{
	return Blender != nullptr;
}
