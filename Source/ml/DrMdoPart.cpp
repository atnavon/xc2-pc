#include "DrMdoPart.h"

void ml::DrMdoPart::Update(bool bInCameraOverlap)
{
	if (Flags.Test(ml::DrMdoPartFlag_CameraOverlapClip))
	{
		if (bInCameraOverlap)
		{
			Flags.Set(ml::DrMdoPartFlag_Clip);
		}
		else
		{
			Flags.Clear(ml::DrMdoPartFlag_Clip);
		}
	}

	if (Flags.Test(ml::DrMdoPartFlag_PendingAlphaEven + ml::DrDblNow))
	{
		Flags.Clear(ml::DrMdoPartFlag_PendingAlphaEven + ml::DrDblNow);
		Alpha = PendingAlpha_Dbl[ml::DrDblNow];
	}

	if (Alpha > 0.02f and not Flags.Test(ml::DrMdoPartFlag_Clip))
	{
		Flags.Set(ml::DrMdoPartFlag_DispAlpha);
	}
	else
	{
		Flags.Clear(ml::DrMdoPartFlag_DispAlpha);
	}

	if (Alpha >= 0.98f and not Flags.Test(ml::DrMdoPartFlag_Clip))
	{
		Flags.Set(ml::DrMdoPartFlag_DispOpaque);
	}
	else
	{
		Flags.Clear(ml::DrMdoPartFlag_DispOpaque);
	}
}

const char* ml::DrMdoPart::GetName() const
{
	return Name;
}

uint32 ml::DrMdoPart::GetVolumeFadeMeshIndex() const
{
	return VolumeFadeMeshIndex;
}

float ml::DrMdoPart::GetAlpha(bool bInPending) const
{
	if (bInPending)
	{
		if (Flags.Test(ml::DrMdoPartFlag_PendingAlphaEven + ml::DrDblNext))
		{
			return PendingAlpha_Dbl[ml::DrDblNext];
		}

		if (Flags.Test(ml::DrMdoPartFlag_PendingAlphaEven + ml::DrDblNow))
		{
			return PendingAlpha_Dbl[ml::DrDblNow];
		}
	}

	return Alpha;
}

bool ml::DrMdoPart::IsDisp() const
{
	return not Flags.Test(ml::DrMdoPartFlag_Clip);
}

void ml::DrMdoPart::SetName(const char* InName)
{
	Name = InName;
}

void ml::DrMdoPart::SetBoneName(const char* InName)
{
	BoneName = InName;
}

void ml::DrMdoPart::SetHideOnCameraOverlap(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrMdoPartFlag_CameraOverlapClip);
	}
	else
	{
		Flags.Clear(ml::DrMdoPartFlag_CameraOverlapClip);
	}
}

void ml::DrMdoPart::SetVolumeFadeMeshIndex(uint8 InIndex)
{
	VolumeFadeMeshIndex = InIndex;
}

void ml::DrMdoPart::ResetAlpha(float InAlpha)
{
	Alpha = InAlpha;
	PendingAlpha_Dbl[0] = InAlpha;
	PendingAlpha_Dbl[1] = InAlpha;
	Flags.Clear(ml::DrMdoPartFlag_PendingAlphaEven);
	Flags.Clear(ml::DrMdoPartFlag_PendingAlphaOdd);
}

void ml::DrMdoPart::SetAlpha(float InAlpha)
{
	PendingAlpha_Dbl[ml::DrDblNext] = InAlpha;
	Flags.Set(ml::DrMdoPartFlag_PendingAlphaEven + ml::DrDblNext);
}
