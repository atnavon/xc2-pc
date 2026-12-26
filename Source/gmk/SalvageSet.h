#pragma once

#include "gmk.h"

#include "Set.h"

MM_NAMESPACE(gmk)

class SalvageSet : public gmk::Set
{
public:
	SalvageSet();
	virtual ~SalvageSet() override;
	virtual void CreateLists(uint32 InId) override;
};

MM_NAMESPACE_END()
