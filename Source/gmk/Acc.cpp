#include "Acc.h"

#include "AccManager.h"
#include "IObjList.h"
#include "Manager.h"
#include "Obj.h"
#include "Set.h"

gmk::Acc::Acc()
{
}

gmk::Acc::Acc(const gmk::Acc& InOther)
{
	if (InOther.Params.Type != gmk::Type_COUNT)
	{
		Create(InOther.Params);
	}
}

gmk::Acc::~Acc()
{
	Dispose();
}

void gmk::Acc::Create(const gmk::AccParams& InParams)
{
	Dispose();

	Params = InParams;

	if (Params.bUpdateOnCreate)
	{
		Update();

		gmk::AccManager::Get().Add(this);
	}
}

void gmk::Acc::Create(gmk::Obj* InObj)
{
	gmk::AccParams CreateParams;

	gmk::IObjList* List = InObj->GetList();

	CreateParams.SetId = List->GetParams().Set->GetId();
	CreateParams.Type = InObj->GetType();

	for (uint32 i = 0; i < List->GetObjCount(); ++i)
	{
		if (List->GetObj(i) == InObj)
		{
			CreateParams.ObjIndex = i;

			break;
		}
	}

	Create(CreateParams);
}

void gmk::Acc::Dispose()
{
	if (gmk::AccManager* AccManager = gmk::AccManager::GetPtr())
	{
		AccManager->Remove(this);
	}

	Obj = nullptr;
	Params = gmk::AccParams();
}

void gmk::Acc::Update()
{
	if (not gmk::AccManager::GetPtr())
	{
		return;
	}

	if (IsValid())
	{
		return;
	}

	if (Params.Type == gmk::Type_COUNT)
	{
		return;
	}

	if (Params.SetId)
	{
		if (Params.ObjId)
		{
			Obj = gmk::Manager::Get().FindObjById(Params.SetId, Params.Type, Params.ObjId);
		}
		else
		{
			Obj = gmk::Manager::Get().FindObjByIndex(Params.SetId, Params.Type, Params.ObjIndex);
		}
	}
	else if (Params.ObjId)
	{
		Obj = gmk::Manager::Get().FindObjById(Params.Type, Params.ObjId);
	}
}

void gmk::Acc::Invalidate()
{
	Obj = nullptr;
}

gmk::Obj* gmk::Acc::GetObj() const
{
	return Obj;
}

bool gmk::Acc::IsValid() const
{
	return Obj and Obj->IsValid();
}

bool gmk::Acc::IsCreate() const
{
	return Params.Type != gmk::Type_COUNT and (Params.SetId or Params.ObjId);
}
