#pragma once

#include "ml.h"

#include "SceneObj.h"

#include "mm/FixedList.h"
#include "mm/Lock.h"

MM_NAMESPACE(ml)

class SceneObjPool : public mm::NoCopy
{
public:
	explicit SceneObjPool(mm::MemHandle InMemHandle);
	~SceneObjPool();
	void Update();
	void Tail();
	bool CanInsert(ml::SceneObjType InType);
	void Insert(ml::SceneObj* InObj);
	void Release(ml::SceneObj* InObj);

	template <C_Invocable<bool, ml::SceneObj*> TFunction>
	bool IterList(ml::SceneObjType InType, const TFunction& InFunctor)
	{
		MM_SCOPED_LOCK(ListLock);

		for (ml::SceneObj* SceneObj : ObjLists[InType])
		{
			if (InFunctor(SceneObj))
			{
				return true;
			}
		}

		return false;
	}

private:
	mm::Lock Lock;
	mm::Lock ListLock;
	mm::FixedList<ml::SceneObj*> ObjLists[ml::SceneObjType_COUNT];
	mm::FixedList<ml::SceneObj*> ReleaseObjectList;
	mm::MemHandle MemHandle;
};

MM_NAMESPACE_END()
