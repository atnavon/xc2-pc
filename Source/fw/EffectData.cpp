#include "EffectData.h"

#include "EffectManager.h"

#include "mm/InlineString.h"
#include "mm/Path.h"

#include "ptlib/Binary.h"

fw::EffectData* fw::EffectData::Create(void* InBinData, uint32 InBinSize, const char* InPath, bool bInPack)
{
	mm::Str128 Name = fw::EffectManager::GetAgnosticPath(InPath);

	ptlib::bin::FxHeader* BinHeader = mm::Cast<ptlib::bin::FxHeader>(InBinData);

	if (not InBinData)
	{
		return nullptr;
	}

	if (BinHeader->Version >> 20 != 0)
	{
		return nullptr;
	}

	return mm::New<fw::EffectData>(MM_TAG_ALLOC(fw::Mem_Proc), BinHeader, InBinSize, Name, bInPack);
}

fw::EffectData::EffectData(void* InBinData, uint32 InBinSize, const char* InName, bool bInPack)
	: mm::RefObj(fw::Mem_Proc)
{
	BinData = InBinData;
	BinSize = InBinSize;
	Name = InName;
	bPack = bInPack;

	if (not bInPack)
	{
		fw::EffectManager::Get().AddData(this);
	}
}

fw::EffectData::~EffectData()
{
	if (not bPack)
	{
		fw::EffectManager::Get().RemoveData(this);
	}
}

void* fw::EffectData::GetBinData() const
{
	return BinData;
}

uint32 fw::EffectData::GetBinSize() const
{
	return BinSize;
}

const char* fw::EffectData::GetName() const
{
	return Name;
}
