#include "DrMdoCtl.h"

ml::DrMdoCtl::DrMdoCtl(uint8 InViewIndex)
{
	ViewIndex = InViewIndex;
	Flags.Set(ml::DrMdoCtlFlag_Disp);
	Flags.Set(ml::DrMdoCtlFlag_Clip);
}

void ml::DrMdoCtl::Release()
{
	Flags.Set(ml::DrMdoCtlFlag_PendingReleaseEven + ml::DrDblNext);
}

void ml::DrMdoCtl::SetDisp(bool bInEnable)
{
	Flags.Set(ml::DrMdoCtlFlag_Disp, bInEnable);
}

void ml::DrMdoCtl::InitResource()
{
}

void ml::DrMdoCtl::Update()
{
}

void ml::DrMdoCtl::UpdateDispOff()
{
}

void ml::DrMdoCtl::UpdateOffScreen()
{
}

void ml::DrMdoCtl::UpdateShadowCache(uint64 InDirtyTileBitmap)
{
}

void ml::DrMdoCtl::RenderShadow(ml::DrPixelShadowObj* InShadowObj)
{
}

void ml::DrMdoCtl::RenderShadowCache(ml::DrPixelShadowCacheObj* InShadowCacheObj)
{
}

void ml::DrMdoCtl::RenderShadowCacheAdd(uint32 InTableIndex)
{
}

void ml::DrMdoCtl::RenderShadowCacheOnly()
{
}

void ml::DrMdoCtl::RenderOcclusion()
{
}

void ml::DrMdoCtl::SetGroup(uint8 InGroupIndex)
{
	Flags.Set(ml::DrMdoCtlFlag_Group);
	GroupIndex = InGroupIndex;
}

void ml::DrMdoCtl::SetName(const char* InName)
{
	Name = InName;
}

void ml::DrMdoCtl::SetClip(bool bInEnable)
{
	Flags.Set(ml::DrMdoCtlFlag_Clip, bInEnable);
}

ml::DrMdoCtlType ml::DrMdoCtl::GetType() const
{
	return Type;
}

const char* ml::DrMdoCtl::GetName() const
{
	return Name;
}

uint8 ml::DrMdoCtl::GetViewIndex() const
{
	return ViewIndex;
}

uint8 ml::DrMdoCtl::GetGroupIndex() const
{
	return GroupIndex;
}

uint8 ml::DrMdoCtl::GetDisplayGroup() const
{
	return DisplayGroup;
}

bool ml::DrMdoCtl::IsDisp() const
{
	return Flags.Test(ml::DrMdoCtlFlag_Disp);
}

bool ml::DrMdoCtl::IsPendingRelease() const
{
	return Flags.Test(ml::DrMdoCtlFlag_PendingReleaseEven + ml::DrDblNow);
}
