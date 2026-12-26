#pragma once

#include "gf.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfMenuRewriteNumber : public mm::RefObj
{
public:
	static GfMenuRewriteNumber* Create(const mm::CallInfo& InCallInfo);

	GfMenuRewriteNumber();
	void SetValue(int32 InValue);
	void SetEnable(bool bInEnable);
	int32 GetValue() const;
	bool IsEnable() const;

private:
	int32 Value = 0;
	bool bEnable = true;
};

MM_NAMESPACE_END()
