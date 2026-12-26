#include "ObjList.h"

layer::ObjList::ObjList()
{
}

layer::ObjList::~ObjList()
{
	Objs.DeleteAll(Mem_Work);
	PendingAddObjs_Dbl[0].DeleteAll(Mem_Work);
	PendingAddObjs_Dbl[1].DeleteAll(Mem_Work);
}

void layer::ObjList::AddObj(layer::Obj* InObj)
{
	PendingAddObjs_Dbl[layer::DblNext].Add(InObj);
}

void layer::ObjList::UpdateAddObjs()
{
	for (auto Iter = PendingAddObjs_Dbl[layer::DblNow].Iter(); Iter; ++Iter)
	{
		layer::Obj* Obj = *Iter;

		Iter.RemoveCurrent();
		Obj->InitResources();

		Objs.Add(Obj);
	}
}
