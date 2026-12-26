#include "MstxtResource.h"

#include "DebugManager.h"
#include "ResourceManager.h"

#include "bdat/Sheet.h"

#include "fw/BdatManager.h"
#include "fw/Language.h"

#include "gf/GfMenuObjEventSubtitle.h"

#include "mm/Path.h"

event::MstxtResource::MstxtResource(const char* InName)
{
	Name = InName;
	SheetName = mm::Str32::Concat(mm::Path::FindFileName(InName), "_ms");

	event::ResourceManager::Get().Load(mm::Str64::Format("bdat/%s/%s.bdat", fw::Language::GetTextFolder(), SheetName), this, false);

	Flags.Set(event::MstxtResourceFlag_Loading);
}

event::MstxtResource::~MstxtResource()
{
	UnregisterBdat();
}

void event::MstxtResource::IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams)
{
	if (InParams.bSuccess)
	{
		Flags.Set(event::MstxtResourceFlag_Loaded);
	}
	else
	{
		event::DebugManager::Get().FailureSkip();
	}

	Flags.Clear(event::MstxtResourceFlag_Loading);
}

void event::MstxtResource::RegisterBdat()
{
	if (Flags.Test(event::MstxtResourceFlag_Registered))
	{
		return;
	}

	if (IsLoading() or not IsLoaded())
	{
		return;
	}

	void* Data = event::ResourceManager::Get().Address(SheetName);

	fw::BdatManager::LoadArchive(GF_BDAT_LAYER_EVENT, Data);

	Flags.Set(event::MstxtResourceFlag_Registered);
}

void event::MstxtResource::UnregisterBdat()
{
	if (not Flags.Test(event::MstxtResourceFlag_Registered))
	{
		return;
	}

	GfMenuObjEventSubtitle::ClearText();

	fw::BdatManager::UnloadArchive(GF_BDAT_LAYER_EVENT);

	Flags.Clear(event::MstxtResourceFlag_Registered);
}

bool event::MstxtResource::IsLoading() const
{
	return Flags.Test(event::MstxtResourceFlag_Loading);
}

bool event::MstxtResource::IsLoaded() const
{
	return Flags.Test(event::MstxtResourceFlag_Loaded);
}

const char* event::MstxtResource::GetName() const
{
	return Name;
}

const bdat::Sheet* event::MstxtResource::GetSheet() const
{
	return fw::BdatManager::GetSheet(SheetName);
}

uint32 event::MstxtResource::GetTextId(const char* InLabel) const
{
	if (mm::String::IsNullOrEmpty(InLabel))
	{
		return 0;
	}

	const bdat::Sheet* Sheet = GetSheet();
	const bdat::Property* Property = Sheet->GetProperty("label");

	if (not Property)
	{
		return 0;
	}

	for (uint32 IterTextId : Sheet)
	{
		if (mm::String::Equals(InLabel, Sheet->GetString(Property, IterTextId)))
		{
			return IterTextId;
		}
	}

	return 0;
}

const char* event::MstxtResource::GetText(const char* InLabel) const
{
	uint32 TextId = GetTextId(InLabel);

	if (not TextId)
	{
		return "";
	}

	const bdat::Sheet* Sheet = GetSheet();

	return Sheet->GetString("name", TextId);
}
