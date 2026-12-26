#include "EffectPack.h"

#include "EffectData.h"
#include "EffectManager.h"
#include "Framework.h"

#include "mm/InlineString.h"

#include "ptlib/Binary.h"

fw::EffectPack* fw::EffectPack::Create(void* InBinData, uint32 InBinSize, const char* InPath, bool bInCommon)
{
	mm::Str256 Name = mm::Str256::Format("%s+%p", InPath, InBinData);

	if (fw::EffectPack* Pack = fw::EffectManager::Get().GetPack(Name))
	{
		Pack->AddRef();

		return Pack;
	}

	if (not InBinData)
	{
		return nullptr;
	}

	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	if (BinHeader->FileType != ptlib::bin::FxFileType_EffectPack)
	{
		return nullptr;
	}

	if (BinHeader->Version >> 20 != 0)
	{
		return nullptr;
	}

	mm::MemHandle MemHandle = fw::EffectManager::Get().GetSysMem();

	return mm::New<fw::EffectPack>(MM_TAG_ALLOC(MemHandle), MemHandle, BinHeader, InBinSize, Name, bInCommon);
}

fw::EffectPack::EffectPack(mm::MemHandle InMemHandle, void* InBinData, uint32 InBinSize, const char* InName, bool bInCommon)
	: mm::RefObj(InMemHandle)
{
	BinData = InBinData;
	BinSize = InBinSize;
	Name = InName;
	bCommon = bInCommon;
	Effects.Initialize(InMemHandle);

	if (InBinData)
	{
		ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);
		ptlib::bin::FxHeader* IterBinHeader = BinHeader;
		uint32 DataCount = 0;

		while (IterBinHeader->NextOffset)
		{
			IterBinHeader = mm::Mem::Offset<ptlib::bin::FxHeader>(IterBinHeader, IterBinHeader->NextOffset);

			DataCount++;
		}

		Effects.Expand(DataCount);

		IterBinHeader = BinHeader;

		while (IterBinHeader->NextOffset)
		{
			IterBinHeader = mm::Mem::Offset<ptlib::bin::FxHeader>(IterBinHeader, IterBinHeader->NextOffset);

			if (fw::EffectData* EffectData = fw::EffectData::Create(IterBinHeader, 1, IterBinHeader->Name, true))
			{
				Effects.FindOrAdd(EffectData->GetName()) = EffectData;
			}
		}
	}

	fw::EffectManager::Get().AddPack(this);
}

fw::EffectPack::~EffectPack()
{
	for (const auto& Pair : Effects)
	{
		Pair.Value->Release();
	}

	Effects.Finalize();

	fw::EffectManager::Get().RemovePack(this);
}

fw::EffectData* fw::EffectPack::FindData(const char* InName) const
{
	if (not BinData)
	{
		return nullptr;
	}

	mm::Str128 EffectName = fw::EffectManager::GetAgnosticPath(InName);

	return Effects.FindRef(EffectName);
}

void* fw::EffectPack::FindBinData(const char* InName) const
{
	fw::EffectData* EffectData = FindData(InName);

	if (not EffectData)
	{
		return nullptr;
	}

	return EffectData->GetBinData();
}

void* fw::EffectPack::GetBinData() const
{
	return BinData;
}

uint32 fw::EffectPack::GetBinSize() const
{
	return BinSize;
}

const char* fw::EffectPack::GetName() const
{
	return Name;
}
