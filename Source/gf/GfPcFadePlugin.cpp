#include "GfPcFadePlugin.h"

#include "GfComBehavior.h"
#include "GfComPropertyPc.h"
#include "GfObj.h"
#include "GfPcCommon.h"
#include "GfSmallComFade.h"

GfPcFadePlugin::GfPcFadePlugin()
{
}

GfPcFadePlugin::~GfPcFadePlugin()
{
}

void GfPcFadePlugin::OnActivate()
{
	ChangeMode(GfPcFadeMode_FadeIn);
}

void GfPcFadePlugin::OnDeactivate()
{
	ChangeMode(GfPcFadeMode_None);
}

bool GfPcFadePlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();

	Params = PropertyComponent->GetWaterFadeParams();

	return true;
}

void GfPcFadePlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfPcFadePlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	ElapsedTime += InUpdateInfo.ElapsedGameTime;

	switch (Mode)
	{
		case GfPcFadeMode_FadeOut:
		{
			if (ElapsedTime >= Params->FadeOutTime)
			{
				SetActive(false);
			}

			break;
		}
		case GfPcFadeMode_BlackOut:
		{
			if (ElapsedTime >= Params->BlackOutTime)
			{
				ChangeMode(GfPcFadeMode_FadeOut);
			}

			break;
		}
		case GfPcFadeMode_FadeIn:
		{
			if (ElapsedTime >= Params->FadeInTime)
			{
				ChangeMode(GfPcFadeMode_BlackOut);
			}

			break;
		}
	}
}

void GfPcFadePlugin::ChangeMode(GfPcFadeMode InMode)
{
	if (Mode != InMode)
	{
		Mode = InMode;
		ElapsedTime = 0.0f;

		switch (InMode)
		{
			case GfPcFadeMode_FadeOut:
				GfSmallComFade::Create(1, mm::Math::Trunc(Params->FadeOutTime * ml::FRAME_RATE), mm::Col4::Transparent);
				break;
			case GfPcFadeMode_FadeIn:
				GfSmallComFade::Create(1, mm::Math::Trunc(Params->FadeInTime * ml::FRAME_RATE), mm::Col4::Black);
				break;
		}
	}
}
