#pragma once

#include "ml.h"

#include "WorkObj.h"
#include "WorkRootState.h"

MM_NAMESPACE(ml)

class WorkUtil
{
public:
	template <typename TWorkType>
	static TWorkType* CreateWork(const char* InName, ml::WorkObj* InParent, bool bInTopPriority = false)
	{
		TWorkType* Work = mm::New<TWorkType>(MM_TAG_ALLOC(GetWorkMem()), InName, InParent);

		ml::WorkRootState::AddWork(Work, InParent, bInTopPriority);

		return Work;
	}

	MM_FORCEINLINE static mm::MemHandle GetWorkMem()
	{
		return ml::WorkRootState::GetWorkMem();
	}
};

MM_NAMESPACE_END()
