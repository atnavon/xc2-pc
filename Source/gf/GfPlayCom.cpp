#include "GfPlayCom.h"

GfPlayCom::GfPlayCom(GfPlayComType InType, bool bInContinueAfterEnd)
	: Type(InType)
	, bContinueAfterEnd(bInContinueAfterEnd)
{
}

void GfPlayCom::Start()
{
}

void GfPlayCom::End()
{
}

bool GfPlayCom::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	return true;
}

void GfPlayCom::ClearPendingStart()
{
	bPendingStart = false;
}

GfPlayComType GfPlayCom::GetType() const
{
	return Type;
}

bool GfPlayCom::IsPendingStart()
{
	return bPendingStart;
}

bool GfPlayCom::IsContinueAfterEnd() const
{
	return bContinueAfterEnd;
}
