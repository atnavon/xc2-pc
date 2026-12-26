#pragma once

#include "gmk.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gmk)

class AccManager : public mm::PtrSingleton<gmk::AccManager>
{
public:
	AccManager();
	virtual ~AccManager() override;
	void Update();
	void Add(gmk::Acc* InAcc);
	void Remove(gmk::Acc* InAcc);
	void Invalidate(gmk::IObjList* InList);

private:
	mm::IntrusiveList<gmk::Acc> PendingAccList;
	mm::IntrusiveList<gmk::Acc> AccList;
};

MM_NAMESPACE_END()
