#include "GfMenuReferenceNumber.h"

GfMenuReferenceNumber* GfMenuReferenceNumber::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuReferenceNumber>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuReferenceNumber::GfMenuReferenceNumber()
	: mm::RefObj(GfMem_Program)
{
}

void GfMenuReferenceNumber::SetValue(int32 InValue)
{
	Value = InValue;
}

void GfMenuReferenceNumber::SetMin(int32 InMin)
{
	Min = InMin;
}

void GfMenuReferenceNumber::SetMax(int32 InMax)
{
	Max = InMax;
}

int32 GfMenuReferenceNumber::GetValue() const
{
	return Value;
}

int32 GfMenuReferenceNumber::GetMin() const
{
	return Min;
}

int32 GfMenuReferenceNumber::GetMax() const
{
	return Max;
}
