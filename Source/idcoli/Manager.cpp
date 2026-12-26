#include "Manager.h"

#include "ObjChar.h"
#include "ObjGrand.h"
#include "ObjGrandChar.h"
#include "ObjPhantom.h"
#include "Tree.h"

template <typename TObjType>
static TObjType* ListFindSweepObj(const mm::IntrusiveList<TObjType>& InList)
{
	for (TObjType* Obj : InList)
	{
		if (not Obj->IsRelease() and not Obj->IsState(idcoli::ObjState_Deactivate) and Obj->IsActive())
		{
			return Obj;
		}
	}

	return nullptr;
}

template <typename TObjType>
static void ListAdd(mm::IntrusiveList<TObjType>(InPendingList_Dbl)[2], mm::IntrusiveList<TObjType>& InList)
{
	for (auto Iter = InPendingList_Dbl[idcoli::DblNow].Iter(); Iter; ++Iter)
	{
		TObjType* Obj = *Iter;

		Iter.RemoveCurrent();

		if constexpr (C_Derived<TObjType, idcoli::ObjChar>)
		{
			Obj->SweepPush(ListFindSweepObj(InList));
		}

		InList.Add(Obj);
	}
}

template <typename TObjType>
static void ListDelete(mm::MemHandle InMemHandle, mm::IntrusiveList<TObjType>& InList)
{
	for (auto Iter = InList.Iter(); Iter; ++Iter)
	{
		TObjType* Obj = *Iter;

		if (Obj->IsRelease())
		{
			if constexpr (C_Derived<TObjType, idcoli::ObjChar>)
			{
				Obj->SweepPop();
			}

			if constexpr (C_Derived<TObjType, idcoli::ObjBase>)
			{
				Obj->ReleaseQueryTree();
			}

			Iter.DeleteCurrent(InMemHandle);
		}
		else
		{
			if (Obj->IsState(idcoli::ObjState_Deactivate))
			{
				if (Obj->IsActive())
				{
					if constexpr (C_Derived<TObjType, idcoli::ObjChar>)
					{
						Obj->SweepPop();
					}

					if constexpr (C_Derived<TObjType, idcoli::ObjBase>)
					{
						Obj->ReleaseQueryTree();
					}

					Obj->SetActive(false);
				}
			}
			else
			{
				if (not Obj->IsActive())
				{
					if constexpr (C_Derived<TObjType, idcoli::ObjChar>)
					{
						Obj->SweepPush(ListFindSweepObj(InList));
					}

					Obj->SetActive(true);
				}
			}
		}
	}
}

template <typename TObjType>
static void ListUpdate(const mm::IntrusiveList<TObjType>& InList)
{
	for (TObjType* Obj : InList)
	{
		Obj->Update();
	}
}

static void SweepTreeMax(idcoli::ObjChar* InSweepFirstObj, uint32 InAxis)
{
	idcoli::ObjChar* SweepObj = InSweepFirstObj;

	while (SweepObj->GetSweepPrev(InAxis))
	{
		SweepObj = SweepObj->GetSweepPrev(InAxis);
	}

	while (SweepObj)
	{
		SweepObj->SweepTreeMax(InAxis);
		SweepObj = SweepObj->GetSweepNext(InAxis);
	}
}

template <typename TObjType>
static void ListPostUpdate(const mm::IntrusiveList<TObjType>& InList)
{
	if constexpr (C_Derived<TObjType, idcoli::ObjChar>)
	{
		while (true)
		{
			bool bAnyUpdate = false;

			for (TObjType* Obj : InList)
			{
				bAnyUpdate |= Obj->SweepUpdate();
			}

			if (not bAnyUpdate)
			{
				break;
			}
		}

		if (TObjType* SweepFirstObj = ListFindSweepObj(InList))
		{
			for (uint32 i = 0; i < idcoli::SWEEP_AXIS_COUNT; ++i)
			{
				SweepTreeMax(SweepFirstObj, i);
			}
		}
	}

	if constexpr (C_Derived<TObjType, idcoli::ObjBase>)
	{
		for (TObjType* Obj : InList)
		{
			Obj->UpdateQueryTree();
		}
	}
}

idcoli::Manager::Manager(mm::MemHandle InMemHandle, uint32 InMemSize)
{
	idcoli::Mem_Proc = mm::CreateMemSection(InMemHandle, InMemSize, "Collision", mm::MemSectionFlag_None);

	CharacterTree = mm::New<idcoli::Tree>(MM_TAG_ALLOC(idcoli::Mem_Proc));
	PhantomTree = mm::New<idcoli::Tree>(MM_TAG_ALLOC(idcoli::Mem_Proc));

	HidePartIdBitmap.Initialize(idcoli::Mem_Proc, 8192);
}

idcoli::Manager::~Manager()
{
	PendingAddGrandObjects_Dbl[0].DeleteAll(idcoli::Mem_Proc);
	PendingAddGrandObjects_Dbl[1].DeleteAll(idcoli::Mem_Proc);
	PendingAddCharObjects_Dbl[0].DeleteAll(idcoli::Mem_Proc);
	PendingAddCharObjects_Dbl[1].DeleteAll(idcoli::Mem_Proc);
	PendingAddPhantomObjects_Dbl[0].DeleteAll(idcoli::Mem_Proc);
	PendingAddPhantomObjects_Dbl[1].DeleteAll(idcoli::Mem_Proc);
	PendingAddGrandCharObjects_Dbl[0].DeleteAll(idcoli::Mem_Proc);
	PendingAddGrandCharObjects_Dbl[1].DeleteAll(idcoli::Mem_Proc);

	GrandObjects.DeleteAll(idcoli::Mem_Proc);
	CharObjects.DeleteAll(idcoli::Mem_Proc);
	PhantomObjects.DeleteAll(idcoli::Mem_Proc);
	GrandCharObjects.DeleteAll(idcoli::Mem_Proc);

	HidePartIdBitmap.Finalize();

	mm::Delete(idcoli::Mem_Proc, CharacterTree);
	mm::Delete(idcoli::Mem_Proc, PhantomTree);

	mm::DeleteMemSection(idcoli::Mem_Proc);
}

void idcoli::Manager::Update()
{
	ListAdd(PendingAddGrandObjects_Dbl, GrandObjects);
	ListAdd(PendingAddCharObjects_Dbl, CharObjects);
	ListAdd(PendingAddPhantomObjects_Dbl, PhantomObjects);
	ListAdd(PendingAddGrandCharObjects_Dbl, GrandCharObjects);

	ListDelete(idcoli::Mem_Proc, GrandObjects);
	ListDelete(idcoli::Mem_Proc, CharObjects);
	ListDelete(idcoli::Mem_Proc, PhantomObjects);
	ListDelete(idcoli::Mem_Proc, GrandCharObjects);

	ListUpdate(GrandObjects);
	ListUpdate(CharObjects);
	ListUpdate(PhantomObjects);
	ListUpdate(GrandCharObjects);
}

void idcoli::Manager::Tail()
{
	idcoli::DblNext = idcoli::DblNow;
	idcoli::DblNow = 1 - idcoli::DblNow;
}

void idcoli::Manager::PostUpdate()
{
	CharacterTree->Begin();
	PhantomTree->Begin();

	ListPostUpdate(CharObjects);
	ListPostUpdate(PhantomObjects);

	CharacterTree->End();
	PhantomTree->End();
}

idcoli::ObjChar* idcoli::Manager::CreateCharacter()
{
	MM_SCOPED_LOCK(Lock);

	idcoli::ObjChar* CharObj = mm::New<idcoli::ObjChar>(MM_TAG_ALLOC(idcoli::Mem_Proc), CharacterTree);

	PendingAddCharObjects_Dbl[idcoli::DblNext].Add(CharObj);

	return CharObj;
}

idcoli::ObjPhantom* idcoli::Manager::CreatePhantom()
{
	MM_SCOPED_LOCK(Lock);

	idcoli::ObjPhantom* PhantomObj = mm::New<idcoli::ObjPhantom>(MM_TAG_ALLOC(idcoli::Mem_Proc), PhantomTree);

	PendingAddPhantomObjects_Dbl[idcoli::DblNext].Add(PhantomObj);

	return PhantomObj;
}

idcoli::ObjGrand* idcoli::Manager::CreateGrand(const void* InBinData)
{
	MM_SCOPED_LOCK(Lock);

	idcoli::ObjGrand* GrandObj = mm::New<idcoli::ObjGrand>(MM_TAG_ALLOC(idcoli::Mem_Proc));

	GrandObj->Initialize(InBinData);

	PendingAddGrandObjects_Dbl[idcoli::DblNext].Add(GrandObj);

	return GrandObj;
}

idcoli::ObjGrandChar* idcoli::Manager::CreateGrandChar(const void* InBinData, idcoli::ObjData* InParentObj)
{
	MM_SCOPED_LOCK(Lock);

	idcoli::ObjGrandChar* GrandCharObj = mm::New<idcoli::ObjGrandChar>(MM_TAG_ALLOC(idcoli::Mem_Proc));

	GrandCharObj->Initialize(InBinData, InParentObj);

	PendingAddGrandCharObjects_Dbl[idcoli::DblNext].Add(GrandCharObj);

	return GrandCharObj;
}

idcoli::Tree* idcoli::Manager::GetCharacterTree()
{
	return CharacterTree;
}

idcoli::Tree* idcoli::Manager::GetPhantomTree()
{
	return PhantomTree;
}

bool idcoli::Manager::GetGrandAABB(idcoli::AABB& OutAABB)
{
	if (GrandObjects.IsEmpty())
	{
		idcoli::AABB::CreateSphere(OutAABB, mm::Vec3::Zero, 100.0f);

		return false;
	}

	idcoli::AABB::Invalidate(OutAABB);

	for (idcoli::ObjGrand* GrandObj : GrandObjects)
	{
		idcoli::AABB::AddAABB(OutAABB, GrandObj->GetAABB());
	}

	return true;
}

void idcoli::Manager::SetPartIdHide(uint16 InId, bool bInEnable)
{
	HidePartIdBitmap.Set(InId, bInEnable);
}

void idcoli::Manager::SetSubTreeConditionId(uint32 InId)
{
	SubTreeConditionId = InId;
}

const mm::IntrusiveList<idcoli::ObjGrand>& idcoli::Manager::GetGrandObjects() const
{
	return GrandObjects;
}

const mm::IntrusiveList<idcoli::ObjGrandChar>& idcoli::Manager::GetGrandCharObjects() const
{
	return GrandCharObjects;
}

bool idcoli::Manager::IsHidePartId(uint32 InId)
{
	if (not InId)
	{
		return false;
	}

	return HidePartIdBitmap.Test(InId);
}

bool idcoli::Manager::IsSubTreeConditionId(uint32 InId)
{
	return SubTreeConditionId == InId;
}
