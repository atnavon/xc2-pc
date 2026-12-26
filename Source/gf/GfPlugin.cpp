#include "GfPlugin.h"

GfPlugin::GfPlugin()
{
}

GfPlugin::~GfPlugin()
{
}

void GfPlugin::OnActivate()
{
}

void GfPlugin::OnDeactivate()
{
}

void GfPlugin::SetActive(bool bInActive)
{
	if (bActive != bInActive)
	{
		bActive = bInActive;

		if (bActive)
		{
			OnActivate();
		}
		else
		{
			OnDeactivate();
		}
	}
}

bool GfPlugin::IsActive() const
{
	return bActive;
}
