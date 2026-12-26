#include "Applet.h"

void fw::Applet::InitializeResource()
{
}

void fw::Applet::Initialize()
{
}

void fw::Applet::Finalize()
{
}

bool fw::Applet::IsInitialized() const
{
	return true;
}

void fw::Applet::PreUpdate(const fw::UpdateInfo& InUpdateInfo)
{
}

void fw::Applet::Update(const fw::UpdateInfo& InUpdateInfo)
{
}

void fw::Applet::UpdateAfterLayer(const fw::UpdateInfo& InUpdateInfo)
{
}

void fw::Applet::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
}

void fw::Applet::Tail(const fw::UpdateInfo& InUpdateInfo)
{
}

bool fw::Applet::IsClosed() const
{
	return bClosed;
}
