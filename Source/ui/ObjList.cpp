#include "ObjList.h"

#include "Obj.h"
#include "ObjLayout.h"
#include "Util.h"

ui::ObjList::ObjList()
{
}

ui::ObjList::~ObjList()
{
	Clear();
}

void ui::ObjList::Initialize()
{
	bTerminateAll = false;
}

void ui::ObjList::Update()
{
	bool bAnySizeDirty = false;
	uint32 TerminateCount = 0;

	for (auto Iter = Objects.Iter(); Iter; ++Iter)
	{
		ui::Obj* Obj = *Iter;

		bool bTerminate = false;

		if (Obj->IsTerm())
		{
			if (Obj->GetType() == ui::ObjType_Layout)
			{
				ui::ObjLayout* LayoutObj = mm::RTTI::Cast<ui::ObjLayout>(Obj);

				bTerminate = LayoutObj->IsTerminateAll();
			}
			else
			{
				bTerminate = true;
			}
		}

		if (bTerminate)
		{
			if (Obj->IsDuplicate())
			{
				Iter.RemoveCurrent();

				ui::Util::UnregisterObj(Obj->GetHandle());

				Obj->Release();

				bAnySizeDirty = true;
			}
			else
			{
				TerminateCount++;
			}
		}
		else
		{
			Obj->Update();
			Obj->UpdatePlugins();

			if (Obj->IsSizeDirty())
			{
				bAnySizeDirty = true;
			}
		}
	}

	if (Objects.GetSize() == TerminateCount)
	{
		bTerminateAll = true;
	}

	bSizeDirty |= bAnySizeDirty;
}

void ui::ObjList::Apply()
{
	for (ui::Obj* Obj : Objects)
	{
		Obj->Apply();
		Obj->ClearSizeDirty();
	}
}

void ui::ObjList::Clear()
{
	for (auto Iter = Objects.Iter(); Iter; ++Iter)
	{
		ui::Obj* Obj = *Iter;

		Iter.RemoveCurrent();

		Obj->SetParent(ui::ObjHandle());

		ui::Util::UnregisterObj(Obj->GetHandle());

		Obj->Release();
	}
}

ui::ObjHandle ui::ObjList::RegisterObj(ui::Obj* InObj)
{
	if (not InObj)
	{
		return ui::ObjHandle();
	}

	if (Objects.Contains(InObj))
	{
		return ui::ObjHandle();
	}

	InObj->AddRef();

	Objects.Add(InObj);

	return InObj->GetHandle();
}

void ui::ObjList::ReleaseObj(ui::Obj* InObj)
{
	for (auto Iter = Objects.Iter(); Iter; ++Iter)
	{
		ui::Obj* Obj = *Iter;

		if (Obj == InObj)
		{
			Iter.RemoveCurrent();

			ui::Util::UnregisterObj(Obj->GetHandle());

			Obj->Release();
		}
	}
}

void ui::ObjList::ReleaseObj(const char* InName)
{
	if (not InName)
	{
		return;
	}

	uint32 NameHash = mm::String::Hash(InName);

	for (auto Iter = Objects.Iter(); Iter; ++Iter)
	{
		ui::Obj* Obj = *Iter;

		if (Obj->GetNameHash() == NameHash)
		{
			Iter.RemoveCurrent();

			ui::Util::UnregisterObj(Obj->GetHandle());

			Obj->Release();
		}
	}
}

ui::Obj* ui::ObjList::SearchObj(const ui::Name& InName)
{
	if (InName)
	{
		for (ui::Obj* Obj : Objects)
		{
			if (Obj->GetNameHash() == InName.NameHash)
			{
				return Obj;
			}
		}
	}

	return nullptr;
}

ui::ObjHandle ui::ObjList::Search(const ui::Name& InName)
{
	if (InName)
	{
		for (ui::Obj* Obj : Objects)
		{
			if (Obj->GetNameHash() == InName.NameHash)
			{
				return Obj->GetHandle();
			}
		}
	}

	return ui::ObjHandle();
}

ui::Obj* ui::ObjList::SearchDuplicateObj(const ui::Name& InName, uint32 InDuplicateIndex)
{
	if (InName)
	{
		for (ui::Obj* Obj : Objects)
		{
			if (Obj->IsDuplicate() and Obj->GetDuplicateIndex() == InDuplicateIndex and Obj->GetNameHash() == InName.NameHash)
			{
				return Obj;
			}
		}
	}

	return nullptr;
}

ui::ObjHandle ui::ObjList::SearchDuplicate(const ui::Name& InName, uint32 InDuplicateIndex)
{
	if (InName)
	{
		for (ui::Obj* Obj : Objects)
		{
			if (Obj->IsDuplicate() and Obj->GetDuplicateIndex() == InDuplicateIndex and Obj->GetNameHash() == InName.NameHash)
			{
				return Obj->GetHandle();
			}
		}
	}

	return ui::ObjHandle();
}

void ui::ObjList::ClearSizeDirty()
{
	bSizeDirty = false;
}

mm::IntrusiveList<ui::Obj>& ui::ObjList::GetObjects()
{
	return Objects;
}

const mm::IntrusiveList<ui::Obj>& ui::ObjList::GetObjects() const
{
	return Objects;
}

bool ui::ObjList::IsSizeDirty() const
{
	return bSizeDirty;
}

bool ui::ObjList::IsTerminateAll() const
{
	return bTerminateAll;
}
