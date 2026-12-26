#include "ShakeCameraElement.h"

btl::ShakeCameraElement::ShakeCameraElement(const btl::ShakeCameraParams& InParams)
{
	Type = InParams.ShakeType;
	ShakeStrength = InParams.ShakeStrength;
	ShakeDuration = InParams.ShakeDuration;
	bRealTime = InParams.bRealTime;
}

btl::ShakeCameraElement::~ShakeCameraElement()
{
}

void btl::ShakeCameraElement::StopEternalShake()
{
}

bool btl::ShakeCameraElement::ProgressShakeCounter(float InDeltaTime)
{
	ShakeElapsed += InDeltaTime;

	if (ShakeElapsed >= ShakeDuration)
	{
		ShakeElapsed -= ShakeDuration;

		return true;
	}

	return false;
}

bool btl::ShakeCameraElement::IsRealTime() const
{
	return bRealTime;
}
