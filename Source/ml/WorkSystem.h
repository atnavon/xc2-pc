#pragma once

#include "ml.h"

#include "WorkObj.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(ml)

class WorkSystem : public ml::WorkObj, public mm::PtrSingleton<ml::WorkSystem>
{
public:
	static void Create();

	explicit WorkSystem(const char* InName, ml::WorkObj* InParent);
	virtual void Tail() override;
	virtual bool StandbyLogin() override;
	virtual bool StandbyLogout() override;
};

MM_NAMESPACE_END()
