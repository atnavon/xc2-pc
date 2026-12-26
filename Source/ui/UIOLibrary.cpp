#include "UIOLibrary.h"

#include "Util.h"

#include "fw/CommonResource.h"

ui::UIOLibrary::UIOLibrary()
{
	UIOInfos.Initialize(ui::Mem_Proc, 8);
}

ui::UIOLibrary::~UIOLibrary()
{
	Clear();
}

void ui::UIOLibrary::Clear()
{
	UIOInfos.Clear();
}

bool ui::UIOLibrary::Add(const char* InName)
{
	uint32 NameHash = mm::String::Hash(InName);

	for (ui::UIOInfo& UIOInfo : UIOInfos)
	{
		if (UIOInfo.NameHash == NameHash)
		{
			return false;
		}
	}

	ui::UIOInfo& UIOInfo = UIOInfos.Add();

	UIOInfo.NameHash = NameHash;
	UIOInfo.Resource <<= fw::CommonResource::Request(ui::Mem_Resource, ui::Util::MakePathBuildInfo(InName));

	return true;
}

void ui::UIOLibrary::Update()
{
	for (auto Iter = UIOInfos.Iter(); Iter; ++Iter)
	{
		ui::UIOInfo& UIOInfo = *Iter;

		if (UIOInfo.Resource and UIOInfo.Resource->IsLoaded())
		{
			if (not UIOInfo.Resource->GetAssetSize())
			{
				Iter.RemoveCurrent();
			}
		}
	}
}
