#include "MstxtManager.h"

#include "MstxtResource.h"

#include "bdat/Sheet.h"

event::MstxtManager::MstxtManager()
{
}

event::MstxtManager::~MstxtManager()
{
}

void event::MstxtManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
	}
}

void event::MstxtManager::Clear()
{
	if (ActiveResource)
	{
		ActiveResource->UnregisterBdat();
		ActiveResource = nullptr;
	}

	for (event::MstxtResource* Resource : Resources)
	{
		mm::Delete(event::Mem_System, Resource);
	}

	Resources.Clear();
}

void event::MstxtManager::Load(const char* InName)
{
	for (event::MstxtResource* Resource : Resources)
	{
		if (mm::String::Equals(Resource->GetName(), InName))
		{
			return;
		}
	}

	event::MstxtResource* Resource = mm::New<event::MstxtResource>(MM_TAG_ALLOC(event::Mem_System), InName);

	Resources.Add(Resource);
}

void event::MstxtManager::Setup(const char* InName)
{
	if (ActiveResource)
	{
		ActiveResource->UnregisterBdat();
		ActiveResource = nullptr;
	}

	for (event::MstxtResource* Resource : Resources)
	{
		if (mm::String::Equals(Resource->GetName(), InName))
		{
			ActiveResource = Resource;
			ActiveResource->RegisterBdat();

			break;
		}
	}
}

bool event::MstxtManager::IsLoading() const
{
	for (event::MstxtResource* Resource : Resources)
	{
		if (Resource->IsLoading())
		{
			return true;
		}
	}

	return false;
}

bool event::MstxtManager::IsLoaded() const
{
	if (not ActiveResource)
	{
		return false;
	}

	return ActiveResource->IsLoaded();
}

const bdat::Sheet* event::MstxtManager::GetSheet() const
{
	if (not ActiveResource)
	{
		return nullptr;
	}

	return ActiveResource->GetSheet();
}

bool event::MstxtManager::IsValidTextId(uint32 InTextId) const
{
	if (not ActiveResource)
	{
		return false;
	}

	return ActiveResource->GetSheet()->IsValidRowId(InTextId);
}

uint32 event::MstxtManager::GetTextId(const char* InLabel) const
{
	if (not ActiveResource)
	{
		return 0;
	}

	return ActiveResource->GetTextId(InLabel);
}

const char* event::MstxtManager::GetText(const char* InLabel) const
{
	if (not ActiveResource)
	{
		return "";
	}

	return ActiveResource->GetText(InLabel);
}
