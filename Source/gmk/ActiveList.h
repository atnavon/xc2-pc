#pragma once

#include "gmk.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gmk)

template <typename TObjType>
class GmkActiveList : public mm::PtrSingleton<GmkActiveList<TObjType>>
{
public:
	GmkActiveList()
	{
	}

	virtual ~GmkActiveList() override
	{
	}

	void Update(float InDeltaTime)
	{
		for (TObjType* Obj : Objects)
		{
			Obj->UpdateInActiveList(InDeltaTime);
		}
	}

	void AddObj(TObjType* InObj)
	{
		if (InObj and not Objects.Contains(InObj))
		{
			Objects.Add(InObj);
		}
	}

	void RemoveObj(TObjType* InObj)
	{
		if (InObj)
		{
			Objects.Remove(InObj);
		}
	}

private:
	mm::IntrusiveList<TObjType> Objects;
};

MM_NAMESPACE_END()
