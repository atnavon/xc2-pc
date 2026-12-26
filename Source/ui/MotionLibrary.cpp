#include "MotionLibrary.h"

#include "MotionData.h"
#include "Util.h"

#include "fw/CommonResource.h"

ui::MotionLibrary::MotionLibrary()
{
	MotionInfos.Initialize(ui::Mem_Proc, 8);
}

ui::MotionLibrary::~MotionLibrary()
{
	Clear();
}

void ui::MotionLibrary::Clear()
{
	for (ui::MotionInfo& MotionInfo : MotionInfos)
	{
		mm::Delete(ui::Mem_Proc, MotionInfo.MotionData);
	}

	MotionInfos.Clear();
}

bool ui::MotionLibrary::Add(const char* InName)
{
	uint32 NameHash = mm::String::Hash(InName);

	for (ui::MotionInfo& MotionInfo : MotionInfos)
	{
		if (MotionInfo.NameHash == NameHash)
		{
			return false;
		}
	}

	ui::MotionInfo& MotionInfo = MotionInfos.Add();

	MotionInfo.NameHash = NameHash;
	MotionInfo.Resource <<= fw::CommonResource::Request(ui::Mem_Resource, ui::Util::MakePathMotion(InName));

	return true;
}

void ui::MotionLibrary::Update()
{
	for (auto Iter = MotionInfos.Iter(); Iter; ++Iter)
	{
		ui::MotionInfo& MotionInfo = *Iter;

		if (MotionInfo.MotionData)
		{
			continue;
		}

		if (MotionInfo.Resource and MotionInfo.Resource->IsLoaded())
		{
			if (MotionInfo.Resource->GetAssetSize())
			{
				MotionInfo.MotionData = mm::New<ui::MotionData>(MM_TAG_ALLOC(ui::Mem_Proc));
				MotionInfo.MotionData->Initialize(MotionInfo.Resource->GetAssetData());
			}
			else
			{
				Iter.RemoveCurrent();
			}
		}
	}
}

ui::MotionData* ui::MotionLibrary::Find(const char* InName) const
{
	uint32 NameHash = mm::String::Hash(InName);

	for (const ui::MotionInfo& MotionInfo : MotionInfos)
	{
		if (MotionInfo.NameHash == NameHash)
		{
			return MotionInfo.MotionData;
		}
	}

	return nullptr;
}
