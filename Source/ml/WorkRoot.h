#pragma once

#include "ml.h"

#include "WorkObj.h"

MM_NAMESPACE(ml)

class WorkRoot : public ml::WorkObj
{
public:
	explicit WorkRoot(const char* InName, ml::WorkObj* InParent);
	virtual bool StandbyLogout() override;
};

MM_NAMESPACE_END()
