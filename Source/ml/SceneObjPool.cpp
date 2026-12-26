#include "SceneObjPool.h"

#include "SceneObjModel.h"

ml::SceneObjPool::SceneObjPool(mm::MemHandle InMemHandle)
{
	MemHandle = InMemHandle;

	ObjLists[ml::SceneObjType_Model].Initialize(InMemHandle, 512);
	ObjLists[ml::SceneObjType_Camera].Initialize(InMemHandle, 10);
	ObjLists[ml::SceneObjType_Light].Initialize(InMemHandle, 16);
	ObjLists[ml::SceneObjType_GlobalIBL].Initialize(InMemHandle, 64);

	ReleaseObjectList.Initialize(InMemHandle, 512);
}

ml::SceneObjPool::~SceneObjPool()
{
	Lock.Enter();
	Lock.Leave();

	for (uint32 i = 0; i < ml::SceneObjType_COUNT; ++i)
	{
		for (ml::SceneObj* Obj : ObjLists[i])
		{
			Release(Obj);
		}
	}

	for (ml::SceneObj* Obj : ReleaseObjectList)
	{
		mm::Delete(MemHandle, Obj);
	}
}

void ml::SceneObjPool::Update()
{
	MM_SCOPED_LOCK(Lock);

	for (ml::SceneObj* Obj : ObjLists[ml::SceneObjType_Camera])
	{
		Obj->Update();
	}

	for (ml::SceneObj* Obj : ObjLists[ml::SceneObjType_Light])
	{
		Obj->Update();
	}

	for (ml::SceneObj* Obj : ObjLists[ml::SceneObjType_GlobalIBL])
	{
		Obj->Update();
	}

	for (ml::SceneObj* Obj : ObjLists[ml::SceneObjType_Model])
	{
		if (not Obj->IsRelease())
		{
			Obj->Update();
		}
	}
}

void ml::SceneObjPool::Tail()
{
	MM_SCOPED_LOCK(Lock);
	MM_SCOPED_LOCK(ListLock);

	for (ml::SceneObj* Obj : ObjLists[ml::SceneObjType_Model])
	{
		if (not Obj->IsRelease())
		{
			Obj->Tail();
		}
	}

	for (auto Iter = ReleaseObjectList.Iter(); Iter; ++Iter)
	{
		ml::SceneObj* Obj = *Iter;

		Iter.RemoveCurrent();

		if (Obj->IsRelease())
		{
			ObjLists[Obj->GetType()].Remove(Obj);

			mm::Delete(MemHandle, Obj);
		}
	}
}

bool ml::SceneObjPool::CanInsert(ml::SceneObjType InType)
{
	MM_SCOPED_LOCK(ListLock);

	return not ObjLists[InType].IsFull();
}

void ml::SceneObjPool::Insert(ml::SceneObj* InObj)
{
	MM_SCOPED_LOCK(Lock);
	MM_SCOPED_LOCK(ListLock);

	ObjLists[InObj->GetType()].Add(InObj);
}

void ml::SceneObjPool::Release(ml::SceneObj* InObj)
{
	MM_SCOPED_LOCK(Lock);
	MM_SCOPED_LOCK(ListLock);

	InObj->Release();

	if (InObj->GetType() == ml::SceneObjType_Model)
	{
		ml::SceneObjModel* ModelObj = mm::BaseCast<ml::SceneObjModel>(InObj);

		ModelObj->SetDisp(false);
	}

	if (not ReleaseObjectList.Contains(InObj))
	{
		ReleaseObjectList.Add(InObj);
	}
}
