#include "AnimControlUpdater.h"

#include "anm/Control.h"

fw::AnimControlUpdater::AnimControlUpdater()
{
}

fw::AnimControlUpdater::~AnimControlUpdater()
{
	Unbind();
}

void fw::AnimControlUpdater::IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo)
{
	Control->Update(InUpdateInfo.ElapsedGameTime);
}

void fw::AnimControlUpdater::Bind(anm::Control* InControl)
{
	Unbind();

	Control = InControl;
	Control->AddRef();
}

void fw::AnimControlUpdater::Unbind()
{
	mm::SafeRelease(Control);
}

bool fw::AnimControlUpdater::IsBound() const
{
	return Control != nullptr;
}
