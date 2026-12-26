#include "DrMdoCtlObj.h"

ml::DrMdoCtlObj::DrMdoCtlObj(uint8 InViewIndex)
	: ml::DrMdoCtlRender(InViewIndex)
{
}

ml::DrMdoCtlObj::~DrMdoCtlObj()
{
}

void ml::DrMdoCtlObj::SetWorldMatrix(const mm::Mat44& InMatrix)
{
	WorldMatrix = InMatrix;
}

void ml::DrMdoCtlObj::SetAlpha(float InAlpha)
{
	if (MatFlags.Test(ml::DrMdoCtlMatFlag_NoDoubleBufferAlpha))
	{
		Alpha = InAlpha;
	}
	else
	{
		MatFlags.Set(ml::DrMdoCtlMatFlag_PendingAlphaEven + ml::DrDblNext);
		PendingAlpha_Dbl[ml::DrDblNext] = InAlpha;
	}
}

void ml::DrMdoCtlObj::SetSpeed(float InSpeed)
{
	Speed = InSpeed;
}

void ml::DrMdoCtlObj::SetVolumeClip(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_NoVolumeClip, not bInEnable);
}

void ml::DrMdoCtlObj::SetCameraOverlapClipEnable(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_CameraOverlapClipEnable, bInEnable);
}

void ml::DrMdoCtlObj::SetCameraOverlapFadeEnable(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_CameraOverlapFadeEnable, bInEnable);
}

void ml::DrMdoCtlObj::SetGpuClip(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_NoGpuClip, not bInEnable);
}

void ml::DrMdoCtlObj::SetOcclusionQuery(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_NoOcclusionQuery, not bInEnable);
}

void ml::DrMdoCtlObj::SetDoubleBufferAlpha(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_NoDoubleBufferAlpha, not bInEnable);
}

void ml::DrMdoCtlObj::SetForceMidResTextures(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_ForceMidResTextures, bInEnable);
}

void ml::DrMdoCtlObj::SetForceHighResTextures(bool bInEnable)
{
	MatFlags.Set(ml::DrMdoCtlMatFlag_ForceHighResTextures, bInEnable);
}

void ml::DrMdoCtlObj::SetUserParamColor(uint32 InIndex, const mm::Col3& InColor)
{
	if (Work and Work->UserParamData)
	{
		Work->UserParamData->Colors[InIndex] = InColor;
	}
}

void ml::DrMdoCtlObj::SetUserParamValue(uint32 InIndex, float InValue)
{
	if (Work and Work->UserParamData)
	{
		Work->UserParamData->Values[InIndex] = InValue;
	}
}

float ml::DrMdoCtlObj::GetAlpha() const
{
	if (MatFlags.Test(ml::DrMdoCtlMatFlag_NoDoubleBufferAlpha))
	{
		return Alpha;
	}
	else
	{
		if (MatFlags.Test(ml::DrMdoCtlMatFlag_PendingAlphaEven + ml::DrDblNext))
		{
			return PendingAlpha_Dbl[ml::DrDblNext];
		}

		if (MatFlags.Test(ml::DrMdoCtlMatFlag_PendingAlphaEven + ml::DrDblNow))
		{
			return PendingAlpha_Dbl[ml::DrDblNow];
		}

		return Alpha;
	}
}

const mm::Mat44& ml::DrMdoCtlObj::GetWorldMatrix() const
{
	return WorldMatrix;
}

const mm::Vec3& ml::DrMdoCtlObj::GetBoundsMin() const
{
	return BoundsMin;
}

const mm::Vec3& ml::DrMdoCtlObj::GetBoundsMax() const
{
	return BoundsMax;
}

float ml::DrMdoCtlObj::GetBoundsRadius() const
{
	return BoundsRadius;
}

bool ml::DrMdoCtlObj::IsCameraOverlapClip() const
{
	return MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapClip);
}

bool ml::DrMdoCtlObj::IsCameraOverlapClipEnable() const
{
	return MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapClipEnable);
}

bool ml::DrMdoCtlObj::IsCameraOverlapFadeEnable() const
{
	return MatFlags.Test(ml::DrMdoCtlMatFlag_CameraOverlapFadeEnable);
}

bool ml::DrMdoCtlObj::IsRenderList() const
{
	return RenderFlags.Test(ml::DrMdoRenderFlag_RenderList);
}

bool ml::DrMdoCtlObj::IsReady() const
{
	return MatFlags.Test(ml::DrMdoCtlMatFlag_Ready);
}

bool ml::DrMdoCtlObj::IsGpuRender() const
{
	return bGpuRender;
}
