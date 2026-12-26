#pragma once

#include "gf.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfMenuReferenceNumber : public mm::RefObj
{
public:
	static GfMenuReferenceNumber* Create(const mm::CallInfo& InCallInfo);

	GfMenuReferenceNumber();
	void SetValue(int32 InValue);
	void SetMin(int32 InMin);
	void SetMax(int32 InMax);
	int32 GetValue() const;
	int32 GetMin() const;
	int32 GetMax() const;

private:
	int32 Value = 0;
	int32 Min = 0;
	int32 Max = 9999;
};

MM_NAMESPACE_END()
