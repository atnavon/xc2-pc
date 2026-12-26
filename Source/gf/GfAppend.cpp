#include "GfAppend.h"

GfAppend::GfAppend()
{
}

GfAppend::GfAppend(const char* InModelResourceName, const char* InMotionResourceName, uint16 InMountIndex, uint16 InResourceId, bool bInAlternate)
{
	ModelResourceName = InModelResourceName;
	MotionResourceName = InMotionResourceName;
	MountIndex = InMountIndex;
	ResourceId = InResourceId;
	bAlternate = bInAlternate;
}

GfAppend::~GfAppend()
{
}

void GfAppend::AddMount(GfObjMountType InType, const char* InBoneName)
{
	if (not InBoneName)
	{
		InBoneName = "";
	}

	GfAppendMount& Mount = Mounts.Add();

	Mount.Type = InType;
	Mount.BoneName = InBoneName;
}

void GfAppend::SetScale(float InScale)
{
	Scale = InScale;
}

const char* GfAppend::GetBoneName(GfObjMountType InMountType) const
{
	for (const GfAppendMount& Mount : Mounts)
	{
		if (Mount.Type == InMountType)
		{
			return Mount.BoneName;
		}
	}

	return "";
}

const char* GfAppend::GetModelResourceName() const
{
	return ModelResourceName;
}

const char* GfAppend::GetMotionResourceName() const
{
	return MotionResourceName;
}

uint32 GfAppend::GetMountIndex() const
{
	return mm::IndexCast<uint32>(MountIndex);
}

uint32 GfAppend::GetResourceId() const
{
	return ResourceId;
}

float GfAppend::GetScale() const
{
	return Scale;
}

bool GfAppend::IsAlternate() const
{
	return bAlternate;
}
