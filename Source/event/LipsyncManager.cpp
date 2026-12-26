#include "LipsyncManager.h"

#include "LipsyncResource.h"

event::LipsyncManager::LipsyncManager()
{
}

event::LipsyncManager::~LipsyncManager()
{
}

void event::LipsyncManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
	}
}

void event::LipsyncManager::Clear()
{
	for (event::LipsyncResource* Resource : Resources)
	{
		mm::Delete(event::Mem_System, Resource);
	}

	Resources.Clear();
	ActiveResource = nullptr;

	mm::SafeDelete(event::Mem_System, CsvbData);

	TargetPath.Clear();
	Flags.Clear();
}

void event::LipsyncManager::Load(const char* InName)
{
	if (SearchResource(InName))
	{
		return;
	}

	event::LipsyncResource* Resource = mm::New<event::LipsyncResource>(MM_TAG_ALLOC(event::Mem_System), InName);

	Resources.Add(Resource);
}

void event::LipsyncManager::SetEvent(const char* InName)
{
	ActiveResource = SearchResource(InName);

	if (ActiveResource)
	{
		Flags.Set(event::LipsyncManagerFlag_Ready);
	}
	else
	{
		Flags.Clear(event::LipsyncManagerFlag_Ready);
	}
}

bool event::LipsyncManager::SetTarget(const char* InPath)
{
	if (not Flags.Test(event::LipsyncManagerFlag_Ready))
	{
		return false;
	}

	uint32 CsvbSize;
	const void* BinCsvbData = ActiveResource->SearchCsv(InPath, CsvbSize);

	if (BinCsvbData)
	{
		if (not CsvbData)
		{
			CsvbData = mm::New<csvb::Data>(MM_TAG_ALLOC(event::Mem_System));
		}

		CsvbData->Initialize(event::Mem_System, BinCsvbData, CsvbSize);

		TargetPath = InPath;
		Flags.Set(event::LipsyncManagerFlag_Active);

		return true;
	}
	else
	{
		TargetPath.Clear();
		Flags.Clear(event::LipsyncManagerFlag_Active);

		return false;
	}
}

float event::LipsyncManager::GetVolume(float InFrame) const
{
	if (not Flags.Test(event::LipsyncManagerFlag_Active))
	{
		return 0.0f;
	}

	uint32 RowIndex = mm::Math::Min<uint32>(InFrame, CsvbData->GetRowCount() - 1);

	return CsvbData->GetFloat(RowIndex, 1);
}

event::LipsyncResource* event::LipsyncManager::SearchResource(const char* InName)
{
	for (event::LipsyncResource* Resource : Resources)
	{
		if (mm::String::Equals(Resource->GetName(), InName))
		{
			return Resource;
		}
	}

	return nullptr;
}

bool event::LipsyncManager::IsActive() const
{
	return Flags.Test(event::LipsyncManagerFlag_Active);
}

bool event::LipsyncManager::IsLoading() const
{
	for (event::LipsyncResource* Resource : Resources)
	{
		if (Resource->IsLoading())
		{
			return true;
		}
	}

	return false;
}
