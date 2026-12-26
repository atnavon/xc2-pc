#include "GfMenuRewriteNumber.h"

GfMenuRewriteNumber* GfMenuRewriteNumber::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuRewriteNumber>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuRewriteNumber::GfMenuRewriteNumber()
	: mm::RefObj(GfMem_Program)
{
}

void GfMenuRewriteNumber::SetValue(int32 InValue)
{
	Value = InValue;
}

void GfMenuRewriteNumber::SetEnable(bool bInEnable)
{
	bEnable = bInEnable;
}

int32 GfMenuRewriteNumber::GetValue() const
{
	return Value;
}

bool GfMenuRewriteNumber::IsEnable() const
{
	return bEnable;
}
