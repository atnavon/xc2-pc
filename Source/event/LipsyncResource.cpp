#include "LipsyncResource.h"

#include "Extend.h"
#include "ResourceManager.h"

#include "fw/Language.h"

#include "mm/Path.h"

event::LipsyncResource::LipsyncResource(const char* InName)
{
	Name = InName;

	static constexpr const char* CategoryPrefixes[] =
	{
		"bf",
		"qst",
		"fev",
		"deb",
	};

	bool bValidPrefix = false;

	for (uint32 i = 0; i < mm::CountOf(CategoryPrefixes); ++i)
	{
		if (mm::String::StartsWith(InName, CategoryPrefixes[i]))
		{
			bValidPrefix = true;

			break;
		}
	}

	if (bValidPrefix)
	{
		const char* Path = event::Extend::Lip(mm::Str256::Format("event/lip/%s/%s", fw::Language::GetVoiceFolder(), InName));

		event::ResourceManager::Get().Load(Path, this, false);

		Flags.Set(event::LipsyncResourceFlag_Loading);
	}
}

event::LipsyncResource::~LipsyncResource()
{
}

void event::LipsyncResource::IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams)
{
	if (InParams.bSuccess)
	{
		ArcData = arc::ArcData(InParams.Data);

		Flags.Set(event::LipsyncResourceFlag_Loaded);
	}
	else
	{
		Flags.Clear(event::LipsyncResourceFlag_Loaded);
	}

	Flags.Clear(event::LipsyncResourceFlag_Loading);
}

const void* event::LipsyncResource::SearchCsv(const char* InPath, uint32& OutSize)
{
	mm::Str64 FileName = event::Extend::Xxlip(mm::Path::FindFileName(InPath));

	uint32 ArcFileIndex = NO_INDEX;

	for (uint32 i = 0; i < ArcData.GetFileCount(); ++i)
	{
		if (FileName.Equals(ArcData.GetFileName(i)))
		{
			ArcFileIndex = i;

			break;
		}
	}

	if (ArcFileIndex == NO_INDEX)
	{
		return nullptr;
	}

	OutSize = ArcData.GetFileSize(ArcFileIndex);

	return ArcData.GetFileAddress(ArcFileIndex);
}

const char* event::LipsyncResource::GetName() const
{
	return Name;
}

bool event::LipsyncResource::IsLoading()
{
	return Flags.Test(event::LipsyncResourceFlag_Loading);
}
