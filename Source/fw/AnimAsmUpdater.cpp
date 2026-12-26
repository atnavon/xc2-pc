#include "AnimAsmUpdater.h"

#include "anm/AsmControl.h"
#include "anm/Blender.h"

fw::AnimAsmUpdater::AnimAsmUpdater()
{
}

fw::AnimAsmUpdater::~AnimAsmUpdater()
{
	Unbind();
}

void fw::AnimAsmUpdater::IAnimControlUpdater_Update(const fw::UpdateInfo& InUpdateInfo)
{
	AsmControl->Update(InUpdateInfo.ElapsedGameTime);
}

void fw::AnimAsmUpdater::Bind(anm::AsmControl* InAsmControl)
{
	Unbind();

	AsmControl = InAsmControl;
	AsmControl->AddRef();
}

void fw::AnimAsmUpdater::Unbind()
{
	mm::SafeRelease(AsmControl);
}

bool fw::AnimAsmUpdater::IsBound() const
{
	return AsmControl != nullptr;
}
