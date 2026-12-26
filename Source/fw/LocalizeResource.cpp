#include "LocalizeResource.h"

#include "Language.h"

#include "ml/DeviceFile.h"

#include "mm/Path.h"

fw::CommonResource* fw::LocalizeResource::Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority)
{
	if (fw::CommonResource* Resource = mm::BaseCast<fw::LocalizeResource>(fw::CommonResource::Search(InMemHandle, InPath)))
	{
		Resource->AddRef();

		return Resource;
	}

	fw::LocalizeResource* Resource = mm::New<fw::LocalizeResource>(MM_TAG_ALLOC(fw::Mem_Proc), InMemHandle, InPriority);

	Resource->OriginalPath = InPath;
	Resource->Path = InPath;
	Resource->PathHash = mm::String::Hash(InPath);
	Resource->State = fw::LocalizeResourceState_CheckLocalized;

	Resource->Update();

	return Resource;
}

fw::LocalizeResource::LocalizeResource(mm::MemHandle InMemHandle, uint32 InPriority)
	: fw::CommonResource(fw::ResourceType_Common, InMemHandle, InPriority)
{
}

fw::LocalizeResource::~LocalizeResource()
{
}

void fw::LocalizeResource::Update()
{
	if (State == fw::LocalizeResourceState_CheckComplete)
	{
		bool bWasLoaded = IsLoaded();

		fw::CommonResource::Update();

		bool bIsLoaded = IsLoaded();

		if (not OriginalPath.IsEmpty() and (bWasLoaded != bIsLoaded))
		{
			Path = OriginalPath;
		}
	}
	else if (fw::Language::GetTextLanguage() != fw::LanguageType_JP)
	{
		if (State == fw::LocalizeResourceState_CheckLocalized)
		{
			ml::DeviceFile::CheckAsync(MakeLocalizedPath(fw::Language::GetTextFolder()), this);

			State = fw::LocalizeResourceState_CheckingLocalized;
		}
		else if (State == fw::LocalizeResourceState_CheckFallback)
		{
			ml::DeviceFile::CheckAsync(MakeLocalizedPath("us"), this);

			State = fw::LocalizeResourceState_CheckingFallback;
		}
	}
	else
	{
		State = fw::LocalizeResourceState_CheckComplete;
	}
}

const char* fw::LocalizeResource::GetAssetPath() const
{
	if (not OriginalPath.GetLength())
	{
		return nullptr;
	}

	return OriginalPath;
}

void fw::LocalizeResource::IDeviceFileEvent_OnFileEvent(const ml::DeviceFileEventInfo& InInfo)
{
	if (InInfo.Result == ml::DeviceFileResult_CheckSuccess)
	{
		if (State == fw::LocalizeResourceState_CheckingLocalized)
		{
			Path = MakeLocalizedPath(fw::Language::GetTextFolder());
			State = fw::LocalizeResourceState_CheckComplete;
		}
		else if (State == fw::LocalizeResourceState_CheckingFallback)
		{
			Path = MakeLocalizedPath("us");
			State = fw::LocalizeResourceState_CheckComplete;
		}
		else
		{
			Path.Clear();
			State = fw::LocalizeResourceState_CheckComplete;
		}
	}
	else
	{
		fw::LanguageType Language = fw::Language::GetTextLanguage();

		if (State == fw::LocalizeResourceState_CheckingLocalized
			and not mm::OneOf(Language, fw::LanguageType_GB, fw::LanguageType_CN, fw::LanguageType_TW))
		{
			State = fw::LocalizeResourceState_CheckFallback;
		}
		else
		{
			State = fw::LocalizeResourceState_CheckComplete;
		}
	}
}

mm::Str128 fw::LocalizeResource::MakeLocalizedPath(const char* InLanguageFolder)
{
	mm::Str128 PathWithoutExtension = OriginalPath;

	mm::Path::RemoveExtension(PathWithoutExtension);

	const char* Extension = mm::Path::FindExtension(OriginalPath);

	return mm::Str128::Format("%s_%s%s", PathWithoutExtension, InLanguageFolder, Extension);
}
