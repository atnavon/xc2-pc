#pragma once

#include "layer.h"

#include "Obj.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(layer)

class ObjList : public layer::Obj
{
public:
	ObjList();
	virtual ~ObjList() override;
	void AddObj(layer::Obj* InObj);
	void UpdateAddObjs();

protected:
	mm::IntrusiveList<layer::Obj> Objs;
	mm::IntrusiveList<layer::Obj> PendingAddObjs_Dbl[2];
};

MM_NAMESPACE_END()
